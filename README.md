# UQDgwqVE-6aMBLYLbQv6i5N5y7bC5SajqSjHPzt8UJUqbZ8a-Rig

A C++20 virtual cinematography lighting and camera rig utility inspired by **CineLight**, focused on automated three-point lighting rigs with optional standalone math helpers for custom renderers.

## Features

- **Automated Three-Point Rig:** Computes relative transforms, contrast ratios, and emitter sizes for Key, Fill, and Rim lights around a target subject.
- **Physical Exposure ($\text{EV}_{100}$):** Maps aperture ($f$-stop), shutter speed, ISO, and exposure compensation to HDR luminance scaling.
- **Kelvin to Linear RGB:** Converts color temperatures (`1000K`–`40000K`) for PBR lighting workflows.
- **Preset-Friendly Parameters:** Supports repeatable shot setups (e.g., `3:1` natural, `8:1` high-contrast).

## Repository Layout

```text
.
├── Source/                  # Unreal Engine 5 C++ module / actor files
├── include/cine/            # Standalone C++20 camera & lighting headers (if used)
├── src/                     # Standalone math implementations (if used)
├── presets/                 # JSON shot presets
└── README.md
