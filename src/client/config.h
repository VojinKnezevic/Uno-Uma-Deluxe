#ifndef CONFIG_H
#define CONFIG_H

#include <QString>

class Config {
public:
    static Config& getConfig();

    QString mUsername = "Guest";
    int mAvatar = 0;

private:
    Config();
    Config(const Config&) = delete;
    void operator=(const Config&) = delete;
    ~Config();

    inline static const char* configFilePath = "config.json";

};

#endif // CONFIG_H
