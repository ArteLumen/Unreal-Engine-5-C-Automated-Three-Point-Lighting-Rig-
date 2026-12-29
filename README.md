# Unreal-Engine-5-C-Automated-Three-Point-Lighting-Rig-
# CineLight — Virtual Cinematography Lighting & Camera Rig (C++20)

A lightweight, graphics-API-agnostic C++20 library for physically based virtual cinematography. **CineLight** bridges real-world camera exposure ($\text{EV}_{100}$), blackbody color temperature (Kelvin to linear RGB), and dynamic three-point lighting rigs so you can drive cutscenes, virtual production stages, and custom renderers (Vulkan, DirectX 12, OpenGL, or Unreal Engine) with cinematographic precision.

---

## Features

* **Physical Camera Exposure ($\text{EV}_{100}$):** Computes HDR luminance scaling directly from aperture ($f$-stop), shutter speed, ISO, and exposure compensation stops.
* **Blackbody Kelvin Color Conversion:** Converts color temperatures (`1000K`–`40000K`) into linear RGB values ready for PBR shader uniform buffers.
* **Dynamic Three-Point Lighting Solver:** Automatically computes world-space transforms, key-to-fill contrast ratios, and penumbra/source dimensions for **Key**, **Fill**, and **Rim** lights relative to a target subject.
* **Data-Driven Shot Presets:** Define repeatable lighting setups (e.g., *Noir 8:1*, *Daylight Natural 3:1*, *Golden Hour Rim*) in clean JSON configs.
* **Zero-Dependency Core:** Pure C++20 standard library math in the core module; optional thin adapters for Vulkan/OpenGL uniform packing and Unreal Engine `UCineCameraComponent` / `URectLightComponent`.

---

## Project Structure

```text
cine-lighting/
├── CMakeLists.txt
├── README.md
├── include/cine/
│   ├── CameraRig.hpp        # Aperture, shutter speed, ISO, focal distance
│   ├── Exposure.hpp         # EV100 & HDR luminance scale math
│   ├── KelvinColor.hpp      # Blackbody Kelvin -> Linear RGB conversion
│   └── LightRig.hpp         # Key, Fill, Rim solver & light-shaping descriptors
├── src/
│   ├── Exposure.cpp
│   ├── KelvinColor.cpp
│   └── LightRig.cpp
├── backends/
│   ├── vulkan/              # Std140/Std430 GPU uniform buffer packing
│   └── ue5/                 # ACinematicLightRig actor bindings
├── presets/
│   └── three_point_default.json
└── examples/
    └── basic_rig_demo.cpp
```

---

## Requirements & Build

* **Compiler:** C++20 compatible (`GCC 11+`, `Clang 14+`, `MSVC 2022+`)
* **Build System:** CMake `3.20+`

```bash
git clone [https://github.com/your-username/cine-lighting.git](https://github.com/your-username/cine-lighting.git)
cd cine-lighting
cmake -B build -
