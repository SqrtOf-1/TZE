#include "Quaternion.hpp"
#include "Vector3.hpp"
#include <cmath>
#include <iostream>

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

Quaternion Quaternion::operator*(const Quaternion& other) const
{
    return Quaternion(
        w * other.w - x * other.x - y * other.y - z * other.z,
        w * other.x + x * other.w + y * other.z - z * other.y,
        w * other.y - x * other.z + y * other.w + z * other.x,
        w * other.z + x * other.y - y * other.x + z * other.w
    );
}

Quaternion Quaternion::operator+(const Quaternion& other) const
{
    return Quaternion(
        w + other.w,
        x + other.x,
        y + other.y,
        z + other.z
    );
}

Quaternion Quaternion::operator-(const Quaternion& other) const
{
    return Quaternion(
        w - other.w,
        x - other.x,
        y - other.y,
        z - other.z
    );
}

Quaternion& Quaternion::operator+=(const Quaternion& other)
{
    w += other.w;
    x += other.x;
    y += other.y;
    z += other.z;

    return *this;
}


Quaternion& Quaternion::operator-=(const Quaternion& other)
{
    w -= other.w;
    x -= other.x;
    y -= other.y;
    z -= other.z;

    return *this;

//why is this a Quaternion& method and not just Quaternion ?
//well this way I prevent the creation of a 16 bytes temporary copy
//of the object when chaining operations
//That's optimisation babyyyyyyyy
}

Quaternion Quaternion::conjugated() const
{
    return Quaternion(w, -x, -y, -z);
}

Quaternion Quaternion::operator*(float scalar) const
{
    return Quaternion(w*scalar, x*scalar, y*scalar, z*scalar);
}

Quaternion Quaternion::operator/(float scalar) const
{
    if (scalar == 0.0f)
    {
        std::cerr << "Cannot downscale Quaternion by 0";
        return *this;
    }
    return Quaternion(w/scalar, x/scalar, y/scalar, z/scalar);
}

Quaternion Quaternion::reciprocal() const
{
    float len = this->length();

    if (len == 0.0f)
    {
        std::cerr << "Cannot reciprocate null Quaternion";
        return Quaternion::identity();
    }
    Quaternion conj = this->conjugated();
    return conj / (len*len);
}

Vector3 Quaternion::rotate(const Vector3& vector) const
{
    Quaternion vec = Quaternion(0, vector.x, vector.y, vector.z);
    vec = *this * vec * this->reciprocal();
    return Vector3(vec.x, vec.y, vec.z);
}

Matrix4 Quaternion::toMatrix4() const
{
    Matrix4 res = Matrix4::identity();
    res.elements[0] = 1 - 2 * (y*y + z*z);
    res.elements[1] = 2 * (x*y - w*z);
    res.elements[2] = 2 * (x*z + w*y);
    res.elements[4] = 2 * (x*y + w*z);
    res.elements[5] = 1 - 2 * (x*x + z*z);
    res.elements[6] = 2 * (y*z - w*x);
    res.elements[8] = 2 * (x*z - w*y);
    res.elements[9] = 2 * (y*z + w*x);
    res.elements[10] = 1 - 2 * (x*x + y*y);
    return res;
}
float Quaternion::dot(const Quaternion& other) const
{
    return w * other.w + x * other.x  + y * other.y + z * other.z;
}



Quaternion Quaternion::slerp(const Quaternion& a, const Quaternion& b, float t)
{
    float angle = std::acos(a.dot(b)); //if quaternions are normalized, this should always be between -1 and 1, I hope
    return(
        a * std::sin((1 - t) * angle) / std::sin(angle) +
        b * std::sin(t * angle) / std::sin(angle)
    );
    //if angle is too small, we might end up with division by 0 but idk if it's goign to be an issue so future me Im sorry for beeing lazy
}