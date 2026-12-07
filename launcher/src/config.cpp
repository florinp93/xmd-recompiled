#include "config.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <windows.h>

static std::string Trim(std::string s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](int c) { return !std::isspace(c); }));
    s.erase(std::find_if(s.rbegin(), s.rend(), [](int c) { return !std::isspace(c); }).base(), s.end());
    return s;
}

static std::string ParseString(const std::string& val) {
    std::string s = Trim(val);
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
        s = s.substr(1, s.size() - 2);
    return s;
}

static bool ParseBool(const std::string& val) {
    std::string s = Trim(val);
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s == "true" || s == "1" || s == "yes";
}

static int ParseInt(const std::string& val) {
    try { return std::stoi(Trim(val)); }
    catch (...) { return 0; }
}

static double ParseDouble(const std::string& val) {
    try { return std::stod(Trim(val)); }
    catch (...) { return 0.0; }
}

void LaunchConfig::Load(const std::filesystem::path& path) {
    std::ifstream f(path);
    if (!f) return;
    std::string line;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#' || line[0] == '[') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = Trim(line.substr(0, eq));
        std::string val = line.substr(eq + 1);
        if (key == "resolution_scale") resolution_scale = std::clamp(ParseInt(val), 1, 4);
        else if (key == "video_mode_refresh_rate") frame_rate = ParseInt(val) / 2;
        else if (key == "fullscreen") fullscreen = ParseBool(val);
        else if (key == "anisotropic_override") {
            int v = ParseInt(val);
            if (v == 8) v = 4;
            else if (v == 16) v = 5;
            anisotropic_level = std::clamp(v, 0, 5);
        }
        else if (key == "present_dither") present_dither = ParseBool(val);
        else if (key == "mnk_mode") mnk_mode = ParseBool(val);
        else if (key == "mnk_mouse") mnk_mouse = ParseBool(val);
        else if (key == "mnk_sensitivity") mnk_sensitivity = std::clamp(ParseDouble(val), 0.1, 5.0);
        else if (key == "log_level") log_level = ParseString(val);
        else if (key == "log_file") log_file = ParseString(val);
    }
    if (frame_rate != 30 && frame_rate != 60 && frame_rate != 120) frame_rate = 120;
}

void LaunchConfig::Save(const std::filesystem::path& path) const {
    std::ofstream f(path);
    if (!f) return;
    f << "# X-Men Destiny PC Port - Configuration\n\n";
    f << "resolution_scale = " << resolution_scale << "\n";
    f << "native_2x_msaa = true\n";
    f << "vsync = true\n";
    f << "video_mode_refresh_rate = " << frame_rate * 2 << "\n";
    f << "fullscreen = " << (fullscreen ? "true" : "false") << "\n";
    f << "clock_no_scaling = true\n";
    f << "anisotropic_override = " << anisotropic_level << "\n";
    f << "present_dither = " << (present_dither ? "true" : "false") << "\n";
    f << "mnk_mode = " << (mnk_mode ? "true" : "false") << "\n";
    f << "mnk_mouse = " << (mnk_mouse ? "true" : "false") << "\n";
    f << "mnk_sensitivity = " << mnk_sensitivity << "\n";
    f << "log_level = \"" << log_level << "\"\n";
    f << "log_file = \"" << log_file << "\"\n";
}

std::string LaunchConfig::ToCommandLineArgs() const {
    std::ostringstream ss;
    ss << "--gpu_plugin xenos";
    ss << " --log_level " << log_level;
    if (!game_data_root.empty()) ss << " --game_data_root \"" << game_data_root << "\"";
    if (!user_data_root.empty()) ss << " --user_data_root \"" << user_data_root << "\"";
    return ss.str();
}

std::string GetMonitorResolution() {
    DEVMODEW dm = {};
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm)) {
        return std::to_string(dm.dmPelsWidth) + "x" + std::to_string(dm.dmPelsHeight);
    }
    return "1920x1080";
}
