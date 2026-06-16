#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

#include "Objects/Drawable/IDrawable.h"
#include "Config/Config.h"

class UIManager;

class AppWindow {
public:
    explicit AppWindow(const AppConfig& cfg);
    ~AppWindow();

    void run();

private:
    void handleEvents();
    void update(float dt);
    void render();

    sf::RenderWindow m_window;
    sf::Clock m_clock;
    sf::Font m_font;

    std::vector<std::unique_ptr<IDrawable>> m_objects;

    class LogoObject* m_logo = nullptr;
    class TextObject* m_pauseText = nullptr;

    std::unique_ptr<UIManager> m_ui;
    struct UIState* m_uiState = nullptr;

    bool m_paused = false;

    const AppConfig& m_cfg;
};
