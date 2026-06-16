#include "Config.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

static std::string trim(const std::string& s) {
    auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return {};
    auto e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

Config::IniMap Config::parseFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open())
        throw std::runtime_error("Cannot open config file: " + filepath);

    IniMap     ini;
    std::string currentSection;
    std::string line;

    while (std::getline(file, line)) {
        // Убираем inline-комментарии (символ ';')
        auto commentPos = line.find(';');
        if (commentPos != std::string::npos)
            line = line.substr(0, commentPos);

        line = trim(line);
        if (line.empty()) continue;

        if (line.front() == '[' && line.back() == ']') {
            currentSection = trim(line.substr(1, line.size() - 2));
        } else {
            auto eq = line.find('=');
            if (eq != std::string::npos) {
                std::string key = trim(line.substr(0, eq));
                std::string val = trim(line.substr(eq + 1));
                ini[currentSection][key] = val;
            }
        }
    }
    return ini;
}

std::string Config::get(
    const IniMap& ini,
    const std::string& section,
    const std::string& key,
    const std::string& fallback
    ) {
    auto secIt = ini.find(section);
    if (secIt == ini.end()) return fallback;
    auto keyIt = secIt->second.find(key);
    if (keyIt == secIt->second.end()) return fallback;
    return keyIt->second;
}

AppConfig Config::load(const std::string& filepath) {
    IniMap ini = parseFile(filepath);
    AppConfig cfg;

    cfg.windowWidth  = static_cast<unsigned>(std::stoi(get(ini, "Window", "width",  "1280")));
    cfg.windowHeight = static_cast<unsigned>(std::stoi(get(ini, "Window", "height", "720")));
    cfg.windowTitle  = get(ini, "Window", "title", "DVD Screensaver");

    cfg.defaultLogoIndex = std::stoi(get(ini, "Logo", "default_index", "0"));
    cfg.speed            = std::stof(get(ini, "Logo", "speed",         "200.0"));
    cfg.scale            = std::stof(get(ini, "Logo", "scale",         "1.0"));
    cfg.color[0]         = std::stof(get(ini, "Logo", "color_r",       "1.0"));
    cfg.color[1]         = std::stof(get(ini, "Logo", "color_g",       "1.0"));
    cfg.color[2]         = std::stof(get(ini, "Logo", "color_b",       "1.0"));

    cfg.fontPath = get(ini, "Paths", "font", "assets/fonts/arial.ttf");

    for (int i = 0; ; ++i) {
        std::string key = "logo_" + std::to_string(i);
        std::string val = get(ini, "Paths", key);
        if (val.empty()) break;
        cfg.logoPaths.push_back(val);
    }
    if (cfg.logoPaths.size() < 3)
        throw std::runtime_error("Config must define at least 3 logo paths (logo_0..logo_2)");

    cfg.pauseText = get(ini, "Pause", "text", "Pause");

    return cfg;
}
