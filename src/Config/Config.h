#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <array>

struct AppConfig {
    unsigned int windowWidth  = 1280;
    unsigned int windowHeight = 720;
    std::string  windowTitle  = "DVD Screensaver";

    int   defaultLogoIndex = 0;
    float speed            = 200.f;
    float scale            = 1.f;
    std::array<float, 3> color = {1.f, 1.f, 1.f};

    std::string fontPath;
    std::vector<std::string> logoPaths;

    std::string pauseText = "Pause";
};

class Config {
public:
    static AppConfig load(const std::string& filepath);

private:
    using Section = std::unordered_map<std::string, std::string>;
    using IniMap  = std::unordered_map<std::string, Section>;

    static IniMap  parseFile(const std::string& filepath);
    static std::string get(const IniMap& ini,
                           const std::string& section,
                           const std::string& key,
                           const std::string& fallback = "");
};
