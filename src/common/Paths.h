#ifndef PATHS_H
#define PATHS_H

#include <QString>
#include <QCoreApplication>

namespace Paths{

inline QString resourceBase() { return QCoreApplication::applicationDirPath() + "/../../resources/"; }
inline QString avatars() { return resourceBase() + "avatars/avatar%0.png"; }
inline QString crown() { return resourceBase() + "avatars/crown.png"; }
inline QString cardBack() { return resourceBase() + "cards/CardBack.png"; }
inline QString cards() { return resourceBase() + "cards/"; }
inline QString gameBackground() { return resourceBase() + "misc/background.png"; }
inline QString title() { return resourceBase() + "misc/title.png"; }
inline QString gameBackgroundMusic() {return resourceBase() + "misc/backgroundmusic.mp3";}
inline QString unoButton() {return resourceBase() + "misc/unobutton.png";}
const QString config = "config.json";

}

#endif // PATHS_H
