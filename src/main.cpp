#include "Config/Config.h"
#include "Window/AppWindow.h"

#include <iostream>
#include <stdexcept>

int main() {
    try {
        AppConfig cfg = Config::load("config.ini");
        AppWindow window(cfg);
        window.run();
    }
    catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
