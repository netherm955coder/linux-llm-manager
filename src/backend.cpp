#include "backend.h"
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProcess>
#include <QRegularExpression>
#include <QUrl>
Backend::Backend(QObject *parent) : QObject(parent) {
  QFile file("/proc/meminfo");
  QString ram = tr("RAM unavailable");
  if (file.open(QIODevice::ReadOnly)) {
    const QString line = QString::fromUtf8(file.readLine());
    const auto match = QRegularExpression("MemTotal:\\s*(\\d+)").match(line);
    if (match.hasMatch())
      ram = QString::number(match.captured(1).toLongLong() / 1048576) +
            " GiB RAM";
  }
  m_hardware = ram;
  QStringList gpus;
  QDir drm("/sys/class/drm");
  for (const QString &card :
       drm.entryList({"card[0-9]*"}, QDir::Dirs | QDir::System)) {
    QFile vendor(drm.filePath(card + "/device/vendor"));
    if (!vendor.open(QIODevice::ReadOnly))
      continue;
    const QByteArray id = vendor.readAll().trimmed();
    const QString brand = id == "0x10de"   ? "NVIDIA"
                          : id == "0x1002" ? "AMD"
                          : id == "0x8086" ? "Intel"
                                           : QString::fromUtf8(id);
    gpus << brand + " " + card;
  }
  if (!gpus.isEmpty())
    m_hardware = gpus.join(", ") + " · " + ram;
  auto *gpu = new QProcess(this);
  connect(gpu, &QProcess::finished, this,
          [this, gpu, ram](int, QProcess::ExitStatus) {
            const QString details =
                QString::fromUtf8(gpu->readAllStandardOutput()).trimmed();
            if (!details.isEmpty())
              m_hardware = details + " · " + ram;
            emit changed();
            gpu->deleteLater();
          });
  gpu->start("nvidia-smi",
             {"--query-gpu=name,memory.total", "--format=csv,noheader"});
  refresh();
}
void Backend::refresh() {
  QNetworkRequest req(QUrl("http://127.0.0.1:11434/api/tags"));
  req.setTransferTimeout(5000);
  auto *reply = m_net.get(req);
  connect(reply, &QNetworkReply::finished, this, [this, reply] {
    if (reply->error() == QNetworkReply::NoError) {
      m_models = QJsonDocument::fromJson(reply->readAll())
                     .object()
                     .value("models")
                     .toArray()
                     .toVariantList();
      m_status = tr("Connected to local Ollama.");
    } else
      m_status = tr("Ollama unavailable: %1").arg(reply->errorString());
    emit changed();
    reply->deleteLater();
  });
}
void Backend::post(const QString &path, const QVariantMap &body,
                   const QString &operation) {
  if (m_busy)
    return;
  m_busy = true;
  m_status = tr("Working…");
  emit changed();
  QNetworkRequest req(QUrl("http://127.0.0.1:11434/api/" + path));
  req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
  req.setTransferTimeout(600000);
  auto *reply =
      path == "delete"
          ? m_net.sendCustomRequest(
                req, "DELETE",
                QJsonDocument::fromVariant(body).toJson(QJsonDocument::Compact))
          : m_net.post(req, QJsonDocument::fromVariant(body).toJson(
                                QJsonDocument::Compact));
  connect(reply, &QNetworkReply::finished, this, [this, reply, operation] {
    const QByteArray data = reply->readAll();
    if (reply->error() != QNetworkReply::NoError)
      m_status =
          reply->errorString() + ": " + QString::fromUtf8(data.left(500));
    else if (operation == "test")
      m_status =
          QJsonDocument::fromJson(data).object().value("response").toString();
    else {
      m_status = tr("%1 completed.").arg(operation);
      refresh();
    }
    m_busy = false;
    emit changed();
    reply->deleteLater();
  });
}
void Backend::pull(const QString &name) {
  if (!name.trimmed().isEmpty())
    post("pull", {{"name", name.trimmed()}, {"stream", false}}, "Pull");
}
void Backend::remove(const QString &name) {
  if (!name.isEmpty())
    post("delete", {{"name", name}}, "Delete");
}
void Backend::test(const QString &name, const QString &prompt, int context,
                   int gpuLayers, double temperature) {
  if (name.isEmpty() || context < 512 || context > 131072 || gpuLayers < 0 ||
      gpuLayers > 999 || temperature < 0 || temperature > 2) {
    m_status = tr("Choose a model and valid inference settings.");
    emit changed();
    return;
  }
  post("generate",
       {{"model", name},
        {"prompt", prompt},
        {"stream", false},
        {"options", QVariantMap{{"num_ctx", context},
                                {"num_gpu", gpuLayers},
                                {"temperature", temperature}}}},
       "test");
}
