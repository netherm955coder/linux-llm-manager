#pragma once
#include <QNetworkAccessManager>
#include <QObject>
#include <QVariantList>
class Backend : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantList models READ models NOTIFY changed)
  Q_PROPERTY(QString status READ status NOTIFY changed)
  Q_PROPERTY(QString hardware READ hardware NOTIFY changed)
  Q_PROPERTY(bool busy READ busy NOTIFY changed)
public:
  explicit Backend(QObject *parent = nullptr);
  QVariantList models() const { return m_models; }
  QString status() const { return m_status; }
  QString hardware() const { return m_hardware; }
  bool busy() const { return m_busy; }
  Q_INVOKABLE void refresh();
  Q_INVOKABLE void pull(const QString &name);
  Q_INVOKABLE void remove(const QString &name);
  Q_INVOKABLE void test(const QString &name, const QString &prompt, int context,
                        int gpuLayers, double temperature);
signals:
  void changed();

private:
  void post(const QString &path, const QVariantMap &body,
            const QString &operation);
  QNetworkAccessManager m_net;
  QVariantList m_models;
  QString m_status, m_hardware;
  bool m_busy = false;
};
