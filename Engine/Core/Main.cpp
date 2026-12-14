#include <iostream>
#include "../Math/Vector3.hpp"
#include "../Math/Quaternion.hpp"
#include "../Scene/Transform.hpp"
#include "Engine.hpp"

int main()
{  
    Engine engine;
    if (!engine.initialize())
    {
        return 1;
    }
    engine.initialize();
    engine.run();
    engine.shutdown();

    return 0;
}