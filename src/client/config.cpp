#include <config.h>
#include <Paths.h>

#include <QFile>
#include <QJsonObject>
#include <QJsonDocument>

Config &Config::getConfig() {
    static Config instance;
    return instance;
}

Config::Config() {
    QFile configFile(Paths::config);

    if (!configFile.open(QIODevice::ReadOnly)) {
        return;
    }

    QByteArray configData = configFile.readAll();

    QJsonObject json = QJsonDocument::fromJson(configData).object();

    if (const QJsonValue v = json["username"]; v.isString())
        mUsername = v.toString();
    if (const QJsonValue v = json["avatar"]; !v.isUndefined())
        mAvatar = v.toInt();
}

Config::~Config() {
    QFile configFile(Paths::config);

    if (!configFile.open(QIODevice::WriteOnly)) {
        return;
    }

    QJsonObject json;
    json["username"] = mUsername;
    json["avatar"] = mAvatar;

    configFile.write(QJsonDocument(json).toJson());
}
