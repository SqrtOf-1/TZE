#include <iostream>
#include "../Math/Vector3.hpp"
#include "../Math/Quaternion.hpp"
#include "../Scene/Transform.hpp"

int main()
{
    constexpr float PI = 3.14159265f;
    constexpr float EPSILON = 1e-5f;

    Quaternion q = Quaternion::fromAxisAngle(
        Vector3(0, 1, 0), PI / 2
    );

    Vector3 rotated = q.rotate(Vector3(1, 0, 0));

    std::cout << "quaternions : "
              << q.w << ", " << q.x << ", "
              << q.y << ", " << q.z << '\n';

    std::cout << "rotated vector3 :"
              << rotated.x << ", "
              << rotated.y << ", "
              << rotated.z << '\n';


    bool success =
        std::abs(rotated.x) < EPSILON &&
        std::abs(rotated.y) < EPSILON &&
        std::abs(rotated.z + 1.0f) < EPSILON;

    std::cout << (success ? "yipeeee" : "womp womp") << '\n';

    Transform transform;
    transform.position = Vector3(3, 2, 1);
    transform.rotation = Quaternion::fromAxisAngle(Vector3(0, 1, 0), PI / 2);
    transform.scale = Vector3(2, 1, 1);

    Vector4 point(1, 0, 0, 1);
    Vector4 result = transform.getModelMatrix() * point;

    std::cout << result.x << ", " << result.y
            << ", " << result.z << ", " << result.w << '\n';

    return success ? 0 : 1;
}