#include "config.h"

#include <QFile>
#include <QJsonObject>
#include <QJsonDocument>

Config &Config::getConfig() {
    static Config instance;
    return instance;
}

Config::Config() {
    QFile configFile(configFilePath);

    if (!configFile.open(QIODevice::ReadOnly)) {
        return;
    }

    QByteArray configData = configFile.readAll();

    QJsonObject json = QJsonDocument::fromJson(configData).object();

    if (const QJsonValue v = json["username"]; v.isString())
        mUsername = v.toString();
}

Config::~Config() {
    QFile configFile(configFilePath);

    if (!configFile.open(QIODevice::WriteOnly)) {
        return;
    }

    QJsonObject json;
    json["username"] = mUsername;

    configFile.write(QJsonDocument(json).toJson());
}
