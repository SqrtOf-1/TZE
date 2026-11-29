#pragma once

#include "../Math/Vector3.hpp"
#include "../Math/Quaternion.hpp"
#include "../Math/Matrix4.hpp"

class Transform
{
public:
    Vector3 position;
    Quaternion rotation;
    Vector3 scale;

    Transform();

    Matrix4 getModelMatrix() const;
};