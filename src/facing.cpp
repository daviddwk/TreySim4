#include "facing.hpp"

Direction operator-(Direction dir, unsigned int i) {
    for (unsigned int idx = 0; idx < i; ++idx) {
        switch (dir) {
        case Direction::up:
            dir = Direction::upLeft;
            break;
        case Direction::upRight:
            dir = Direction::up;
            break;
        case Direction::right:
            dir = Direction::upRight;
            break;
        case Direction::downRight:
            dir = Direction::right;
            break;
        case Direction::down:
            dir = Direction::downRight;
            break;
        case Direction::downLeft:
            dir = Direction::down;
            break;
        case Direction::left:
            dir = Direction::downLeft;
            break;
        case Direction::upLeft:
            dir = Direction::left;
            break;
        }
    }
    return dir;
}

Direction operator+(Direction dir, unsigned int i) {
    for (unsigned int idx = 0; idx < i; ++idx) {
        switch (dir) {
        case Direction::up:
            dir = Direction::upRight;
            break;
        case Direction::upRight:
            dir = Direction::right;
            break;
        case Direction::right:
            dir = Direction::downRight;
            break;
        case Direction::downRight:
            dir = Direction::down;
            break;
        case Direction::down:
            dir = Direction::downLeft;
            break;
        case Direction::downLeft:
            dir = Direction::left;
            break;
        case Direction::left:
            dir = Direction::upLeft;
            break;
        case Direction::upLeft:
            dir = Direction::up;
            break;
        }
    }
    return dir;
}

Direction operator-(Direction direction) {
    switch (direction) {
    case Direction::up:
        return Direction::down;
    case Direction::upRight:
        return Direction::downLeft;
    case Direction::right:
        return Direction::left;
    case Direction::downRight:
        return Direction::upLeft;
    case Direction::down:
        return Direction::up;
    case Direction::downLeft:
        return Direction::upRight;
    case Direction::left:
        return Direction::right;
    case Direction::upLeft:
        return Direction::downRight;
    }
    return direction;
}

Facing::Facing() : m_direction(Direction::down), m_lastUp(true), m_lastRight(true) {}

void Facing::setDirection(Direction direction) {
    m_direction = direction;
    switch (m_direction) {
    case Direction::up:
        m_lastUp = true;
        break;
    case Direction::upRight:
        m_lastUp = true;
        m_lastRight = true;
        break;
    case Direction::right:
        m_lastRight = true;
        break;
    case Direction::downRight:
        m_lastUp = false;
        m_lastRight = true;
        break;
    case Direction::down:
        m_lastUp = false;
        break;
    case Direction::downLeft:
        m_lastUp = false;
        m_lastRight = false;
        break;
    case Direction::left:
        m_lastRight = false;
        break;
    case Direction::upLeft:
        m_lastUp = true;
        m_lastRight = false;
        break;
    }
}

Direction Facing::getDirection() { return m_direction; }

Direction Facing::getOpposite() { return -m_direction; }

Direction Facing::getUpOrDown() { return m_lastUp ? Direction::up : Direction::down; }
Direction Facing::getLeftOrRight() { return m_lastRight ? Direction::right : Direction::left; }

Eend::Angle Facing::getAngle() {
    Eend::Angle angle = Eend::Angle(0.0f);
    switch (m_direction) {
    case Direction::up:
        angle = Eend::Angle(45.0f) * 0.0f;
    case Direction::upRight:
        angle = Eend::Angle(45.0f) * 1.0f;
    case Direction::right:
        angle = Eend::Angle(45.0f) * 2.0f;
    case Direction::downRight:
        angle = Eend::Angle(45.0f) * 3.0f;
    case Direction::down:
        angle = Eend::Angle(45.0f) * 4.0f;
    case Direction::downLeft:
        angle = Eend::Angle(45.0f) * 5.0f;
    case Direction::left:
        angle = Eend::Angle(45.0f) * 6.0f;
    case Direction::upLeft:
        angle = Eend::Angle(45.0f) * 7.0f;
    }
    return angle;
}

Eend::Vector2D vectorFromDirection(Direction direction) {
    Eend::Vector2D vector = Eend::Vector2D(0.0f);
    // clang-format off
    switch (direction) {
    case Direction::up:
        vector = Eend::Vector2D(                0.0f,                1.0f);
    case Direction::upRight:
        vector = Eend::Vector2D(  Eend::INV_SQRT_TWO,  Eend::INV_SQRT_TWO);
    case Direction::right:
        vector = Eend::Vector2D(                1.0f,                0.0f);
    case Direction::downRight:
        vector = Eend::Vector2D(  Eend::INV_SQRT_TWO, -Eend::INV_SQRT_TWO);
    case Direction::down:
        vector = Eend::Vector2D(                0.0f,               -1.0f);
    case Direction::downLeft:
        vector = Eend::Vector2D( -Eend::INV_SQRT_TWO, -Eend::INV_SQRT_TWO);
    case Direction::left:
        vector = Eend::Vector2D(               -1.0f,                0.0f);
    case Direction::upLeft:
        vector = Eend::Vector2D( -Eend::INV_SQRT_TWO,  Eend::INV_SQRT_TWO);
    }
    // clang-format on
    return vector;
}
