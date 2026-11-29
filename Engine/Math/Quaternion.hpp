#pragma once
#include "Vector3.hpp"
#include "Matrix4.hpp"

//who thought all this time spent learning math would actually be useful one day
//Quaternions are for encoding rotations, the same way that Unity does it actually iirc
//and the transform class cannot do it consistently because rotation matrix can "accidently" allign rotation axis
//Quaternions represent an orientation in space, not 3 consecutive rotations
//In this case, we always want our quaternions to have a norm of 1

class Quaternion {
public:
    float w;
    float x;
    float y;
    float z;

    Quaternion();
    Quaternion(float w, float x, float y, float z);

    static Quaternion identity();
    static Quaternion fromAxisAngle(const Vector3& axis, float angle);

    float length() const;
    Quaternion normalized() const;

    Quaternion operator*(const Quaternion& other) const;
    Quaternion operator+(const Quaternion& other) const;
    Quaternion operator-(const Quaternion& other) const;

    Quaternion& operator+=(const Quaternion& other);
    Quaternion& operator-=(const Quaternion& other);

    Quaternion conjugated() const;
    Quaternion reciprocal() const;

    Quaternion operator*(float scalar) const;
    Quaternion operator/(float scalar) const;

    Vector3 rotate(const Vector3& vector) const;
    //this is getting interesting
    Matrix4 toMatrix4() const;
    float dot(const Quaternion& other) const;
    static Quaternion slerp(const Quaternion& a, const Quaternion& b, float t);
};