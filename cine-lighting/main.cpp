#include "cine_lighting.hpp"
#include <iomanip>
#include <iostream>

void PrintLight(const char* name, const cine::LightNode& l) {
    std::cout << name << ":\n"
              << "  Position   : (" << l.position.x << ", " << l.position.y << ", " << l.position.z << ")\n"
              << "  Direction  : (" << l.direction.x << ", " << l.direction.y << ", " << l.direction.z << ")\n"
              << "  Linear RGB : (" << l.linearColor.x << ", " << l.linearColor.y << ", " << l.linearColor.z << ")\n"
              << "  Intensity  : " << l.intensityLumens << " lm (" << l.kelvin << " K)\n\n";
}

int main() {
    std::cout << std::fixed << std::setprecision(3);

    cine::CameraParams cam{
        .aperture = 2.8f,
        .shutterSpeed = 1.0f / 48.0f,
        .iso = 100.0f
    };

    std::cout << "EV100          : " << cine::ComputeEV100(cam) << "\n";
    std::cout << "Exposure Scale : " << cine::ComputeExposureScale(cam) << "\n\n";

    // Subject at (0, 1.7, 0) rotated 30 degrees around Y
    const cine::ThreePointRig rig = cine::SolveThreePointRig({0.0f, 1.7f, 0.0f}, 30.0f);

    PrintLight("KEY LIGHT", rig.key);
    PrintLight("FILL LIGHT", rig.fill);
    PrintLight("RIM LIGHT", rig.rim);

    return 0;
}
