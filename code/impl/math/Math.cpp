#include "math/Math.hpp"
#include "data/Object.hpp"
#include <random>

bool LIA::Math::isColliding(Object* target, Object* source) {
    // TODO needs to do reverse check, single does not work if target is smaller than source
    return isColliding(target, source->_position, source->_scale) || isColliding(source, target->_position, target->_scale);
}

bool LIA::Math::isColliding(CollidingObject* target, CollidingObject* source) {
    // TODO needs to do reverse check, single does not work if target is smaller than source
    return isColliding(target, source->position, source->scale) || isColliding(source, target->position, target->scale);
}

bool LIA::Math::isColliding(CollidingObject* target, Object* source) {
    // TODO needs to do reverse check, single does not work if target is smaller than source
    return isColliding(target, source->_position, source->_scale) || isColliding(source, target->position, target->scale);
}

float LIA::Math::toRadians(float euql) {
    return euql * PiOver180;
}

bool LIA::Math::isColliding(Position targetPos, Scale targetScale, Position newPosition, Scale scale) {
    bool xLeft = isInBounds(newPosition.x - scale.x, targetPos.x, targetScale.x);
    bool xRight = isInBounds(newPosition.x + scale.x, targetPos.x, targetScale.x);
    bool yUp = isInBounds(newPosition.y - scale.y, targetPos.y, targetScale.y);
    bool yDown = isInBounds(newPosition.y + scale.y, targetPos.y, targetScale.y);

    if (!xLeft && !xRight && !yUp && !yDown) {
        return false;
    }
    if (yUp || yDown) {
        if (!xLeft && !xRight) {
            return false;
        }
        return true;
    }
    if (xLeft || xRight) {
        if (!yUp && !yDown) {
            return false;
        }
        return true;
    }
    return false;
}

bool LIA::Math::isColliding(CollidingObject* target, Position newPosition, Scale scale) {
    const Position targetPos = target->position;
    const Scale targetScale = target->scale;

    return isColliding(targetPos, targetScale, newPosition, scale);
}

bool LIA::Math::isColliding(Object* target, Position newPosition, Scale scale) {
    const Position targetPos = target->_position;
    const Scale targetScale = target->_scale;
        
    return isColliding(targetPos, targetScale, newPosition, scale);
}

bool LIA::Math::isInBounds(float source, float target, float bound) {
    return source >= target - bound && source <= target + bound;
}

int LIA::Math::getRandomInt(int min, int max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(min, max);
    return distrib(gen);
}

#include <math.h>
float LIA::Math::cosOf(float angle) {
    return std::cos(angle);
}

float LIA::Math::sinOf(float angle) {
    return std::sin(angle);
}

float LIA::Math::lengthOfSq(LIAV2 vector) {
    return (vector.x * vector.x) + (vector.y * vector.y);
}

float LIA::Math::lengthOf(LIAV3 vector) {
    return (vector.x * vector.x) + (vector.y * vector.y) + (vector.z * vector.z);
}

float LIA::Math::lengthOf(LIAV2 vector) {
    return (vector.x * vector.x) + (vector.y * vector.y);
}

float LIA::Math::sq(float x) {
    return x * x;
}

void LIA::Math::constrainPositionXY(Position& position, Position anker, float radius) {
    if (radius <= 0) {
        return;
    }
    LIAV2 vec;
    vec.x = position.x - anker.x;
    vec.y = position.y - anker.y;

    float lengthSq = lengthOfSq(vec);

    if (lengthSq <= radius * radius) {
        return;
    }

    float length = std::sqrt(lengthSq);
    float scale = radius / length;

    position.x = anker.x + (scale * vec.x);
    position.y = anker.y + (scale * vec.y);
}

float LIA::Math::normilizer2D(LIA::LIAV3 vec) {
    LIA::LIAV2 v2 = LIA::LIAV2();
    v2.x = vec.x;
    v2.y = vec.y;
    return std::sqrt(LIA::Math::lengthOfSq(v2));
}

float LIA::Math::normilizer(LIA::LIAV3 vec) {
    return std::sqrt(LIA::Math::lengthOf(vec));
}

float LIA::Math::normilizer(LIA::LIAV2 vec) {
    return std::sqrt(LIA::Math::lengthOf(vec));
}

void LIA::Math::mult(LIA::LIAV3& vec, float a) {
    vec.x = vec.x * a;
    vec.y = vec.y * a;
    vec.z = vec.z * a;
}

void LIA::Math::mult(LIA::LIAV2& vec, float a) {
    vec.x = vec.x * a;
    vec.y = vec.y * a;
}

float LIA::Math::absMax(float a, float b) {
    if (a < 0) {
        a = a * -1.0f;
    }
    if (b < 0) {
        b = b * -1.0f;
    }
    return a > b ? a : b;
} 

void LIA::Math::normilize(LIA::LIAV3& vec) {
    float norm = normilizer(vec);
    if (norm == 0.0) {
        return;
    }
    vec.x = vec.x / norm;
    vec.y = vec.y / norm;
    vec.z = vec.z / norm;
}


void LIA::Math::normilize(LIA::LIAV2& vec) {
    float norm = normilizer(vec);
    if (norm == 0.0) {
        return;
    }
    vec.x = vec.x / norm;
    vec.y = vec.y / norm;
}

// TODO: ported from old project, possibly write nicer
void LIA::Math::rotate(LIA::LIAV3& origin, LIA::LIAV3 angle) {
    float rx = angle.x;
    float ry = angle.y;
    float rz = angle.z;

    glm::vec4 point = glm::vec4(origin.x, origin.y, origin.z, 1);

    glm::mat4 Rx = glm::mat4
    (
        1, 0, 0, 0,
        0, +cos(rx), -sin(rx), 0,
        0, +sin(rx), +cos(rx), 0,
        0, 0, 0, 1
    );
    glm::mat4 Ry = glm::mat4
    (
        +cos(ry), 0, -sin(ry), 0,
        0, 1, 0, 0,
        +sin(ry), 0, +cos(ry), 0,
        0, 0, 0, 1
    );
    glm::mat4 Rz = glm::mat4
    (
        +cos(rz), -sin(rz), 0, 0,
        +sin(rz), +cos(rz), 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    );

    glm::vec4 new_point = Rz * Rx * Ry * point;

    origin.x = new_point.x;
    origin.y = new_point.y;
    origin.z = new_point.z;
}