#pragma once

#include <string>
#include <filesystem>

struct LaunchConfig {
    int resolution_scale = 1;
    int frame_rate = 120;
    bool fullscreen = true;
    int anisotropic_level = 5;
    bool present_dither = true;
    bool mnk_mode = true;
    bool mnk_mouse = false;
    double mnk_sensitivity = 1.0;
    std::string log_level = "warn";
    std::string game_data_root;
    std::string user_data_root;
    std::string log_file = "xmd_runtime.log";

    void Load(const std::filesystem::path& path);
    void Save(const std::filesystem::path& path) const;
    std::string ToCommandLineArgs() const;
};

std::string GetMonitorResolution();
