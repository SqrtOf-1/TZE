#include "Quaternion.hpp"
#include "Vector3.hpp"
#include <cmath>

Quaternion::Quaternion()
{
    w = 1;
    x = 0;
    y = 0;
    z = 0;
}

Quaternion::Quaternion(float w, float x, float y, float z)
{
    this->w = w;
    this->x = x;
    this->y = y;
    this->z = z;
}

Quaternion Quaternion::identity()
{
    return Quaternion(1,0,0,0);
}

Quaternion Quaternion::fromAxisAngle(const Vector3& axis, float angle)
{
    if (axis.length() == 0.0f){return Quaternion::identity();}

    Vector3 vec = axis.normalized();
    angle /= 2;
    return Quaternion(
        std::cos(angle),
        std::sin(angle) * vec.x,
        std::sin(angle) * vec.y,
        std::sin(angle) * vec.z);
}

float Quaternion::length() const
{
    return std::sqrt(
        w * w +
        x * x +
        y * y +
        z * z
    );
}

Quaternion Quaternion::normalized() const
{
    float len = length();

    if (len == 0.0f)
    {
        return Quaternion();
    }

    return Quaternion(
        w / len,
        x / len,
        y / len,
        z / len
    );
}
