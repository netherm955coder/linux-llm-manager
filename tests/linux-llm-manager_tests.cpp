#include "backend.h"
#include "theme.h"
#include "translator.h"
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QtTest>
class LinuxLlmManagerTests : public QObject {
  Q_OBJECT
private slots:
  void initTestCase() { QQuickStyle::setStyle("Material"); }
  void themeFallsBack() {
    QTemporaryDir dir;
    Theme theme(dir.path());
    QCOMPARE(theme.accent(), QColor("#FFD60A"));
  }
  void rejectsInvalidInferenceSettings() {
    Backend backend;
    backend.test("", "hello", 0, -1, 5);
    QCOMPARE(backend.status(),
             QString("Choose a model and valid inference settings."));
  }
  void windowLoads() {
    QTemporaryDir dir;
    Theme theme(dir.path());
    Translator translator(dir.path() + "/language");
    Backend backend;
    QQmlApplicationEngine engine;
    QStringList warnings;
    connect(&engine, &QQmlEngine::warnings, this,
            [&](const QList<QQmlError> &errors) {
              for (const auto &e : errors)
                warnings << e.toString();
            });
    engine.rootContext()->setContextProperty("theme", &theme);
    engine.rootContext()->setContextProperty("translator", &translator);
    engine.rootContext()->setContextProperty("backend", &backend);
    engine.load(QUrl("qrc:/Main.qml"));
    QVERIFY2(!engine.rootObjects().isEmpty(), qPrintable(warnings.join('\n')));
    QVERIFY(qobject_cast<QQuickWindow *>(engine.rootObjects().first()));
    QVERIFY2(warnings.isEmpty(), qPrintable(warnings.join('\n')));
  }
};
QTEST_MAIN(LinuxLlmManagerTests)
#include "linux-llm-manager_tests.moc"
