#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QDir>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    app.setOrganizationName("QmlXmpp");
    app.setApplicationName("QmlXmpp Example");

    QQmlApplicationEngine engine;

    // Add import path for the QmlXmpp plugin
    engine.addImportPath(QDir::currentPath() + "/../..");

    using namespace Qt::StringLiterals;
    const QUrl url(u"qrc:/QmlXmppExample/main.qml"_s);
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
