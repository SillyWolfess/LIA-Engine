#ifndef LIA_POSITION
#define LIA_POSITION

#include "data/liaV.hpp"

namespace LIA {
    struct Speed : LIAV3 {
    };
    struct Position : LIAV3 {
    };
    struct Direction : LIAV3 {
    };
    struct Rotation : LIAV3 {
    };
    struct Scale : LIAV3 {
    };

    bool isInRange2D(const LIAV3& pos, const LIAV3& target, const LIAV3& scale);
    bool isInRangeCentered2D(const LIAV3& pos, const LIAV3& target, const LIAV3& scale);

    void applyForceByAngleXZ(LIAV3& vec, float angle, float force);
    void applyForceByAngleXY(LIAV3& vec, float angle, float force);
    LIA::LIAV2 forceByAngle(float angle, float force);

    Position emptyPosition();
    Rotation emptyRotation();
    Rotation convertRotation(Rotation&);
    Scale emptyScale();
    Speed emptySpeed();
}
#endif