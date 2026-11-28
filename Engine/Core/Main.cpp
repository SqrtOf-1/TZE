#include <iostream>
#include "../Math/Vector3.hpp"
#include "../Math/Quaternion.hpp"

int main()
{
    Quaternion q1;
    Quaternion q2(2.0f, 3.0f, 4.0f, 5.0f);
    constexpr float PI = 3.14159265358979323846f;

    Quaternion q4 = Quaternion::fromAxisAngle(
        Vector3(0, 1, 0), 0.0f
    );
    std::cout << "rotation 0 : "
        << q4.w << ", " << q4.x << ", "
        << q4.y << ", " << q4.z << "\n";

    Quaternion q5 = Quaternion::fromAxisAngle(
        Vector3(0, 1, 0), PI / 2.0f
    );
    std::cout << "rotation Y PI/2: "
        << q5.w << ", " << q5.x << ", "
        << q5.y << ", " << q5.z << "\n";

    Quaternion q6 = Quaternion::fromAxisAngle(
        Vector3(1, 0, 0), PI
    );
    std::cout << "rotation X PI: "
        << q6.w << ", " << q6.x << ", "
        << q6.y << ", " << q6.z << "\n";

    std::cout << "Length q2 : " << q2.length() << "\n";

    Quaternion q7 = q2.normalized();
    std::cout << "normalized q2: "
        << q7.w << ", " << q7.x << ", "
        << q7.y << ", " << q7.z << "\n";

    return 0;
}