#ifndef QMLXMPP_PLUGIN_H
#define QMLXMPP_PLUGIN_H

#include <QQmlExtensionPlugin>

class QmlXmppPlugin : public QQmlExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)

public:
    void registerTypes(const char *uri) override;
};

#endif // QMLXMPP_PLUGIN_H
