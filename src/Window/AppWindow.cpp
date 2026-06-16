#include "AppWindow.h"

#include "Config/Config.h"
#include "Objects/Drawable/LogoObject.h"
#include "Objects/Drawable/TextObject.h"
#include "UI/UIManager.h"

#include <imgui-SFML.h>
#include <stdexcept>

AppWindow::AppWindow(
    const AppConfig& cfg
    )
: m_window(sf::VideoMode(cfg.windowWidth, cfg.windowHeight),
               cfg.windowTitle,
               sf::Style::Default)
    , m_cfg(cfg)
{
    m_window.setFramerateLimit(60);

    if (!m_font.loadFromFile(cfg.fontPath))
        throw std::runtime_error("Cannot load font: " + cfg.fontPath);

    auto logo = std::make_unique<LogoObject>(
        cfg.logoPaths,
        cfg.defaultLogoIndex,
        m_window.getSize(),
        cfg.speed,
        cfg.scale,
        cfg.color
    );
    m_logo = logo.get();
    m_objects.push_back(std::move(logo));

    auto pauseText = std::make_unique<TextObject>(
        m_font,
        cfg.pauseText,
        80u,
        m_window.getSize()
    );
    m_pauseText = pauseText.get();
    m_objects.push_back(std::move(pauseText));

    m_uiState = new UIState();
    m_uiState->logoIndex = cfg.defaultLogoIndex;
    m_uiState->speed = cfg.speed;
    m_uiState->scale = cfg.scale;
    m_uiState->color = cfg.color;
    std::strncpy(m_uiState->pauseText, cfg.pauseText.c_str(), sizeof(m_uiState->pauseText) - 1);

    std::vector<std::string> logoNames = {"DVD", "BluRay", "CD"};
    for (std::size_t i = logoNames.size(); i < cfg.logoPaths.size(); ++i)
        logoNames.push_back("Logo " + std::to_string(i));

    m_ui = std::make_unique<UIManager>(logoNames, *m_uiState, *m_logo, *m_pauseText);
    m_ui->init(m_window);
}

AppWindow::~AppWindow() {
    m_ui->shutdown();
    delete m_uiState;
}

void AppWindow::run() {
    while (m_window.isOpen()) {
        float dt = m_clock.restart().asSeconds();
        handleEvents();
        update(dt);
        render();
    }
}

void AppWindow::handleEvents() {
    sf::Event event{};
    while (m_window.pollEvent(event)) {
        m_ui->processEvent(m_window, event);

        if (event.type == sf::Event::Closed) {
            m_window.close();
        }

        if (event.type == sf::Event::Resized) {
            sf::FloatRect visibleArea(0.f, 0.f,
                static_cast<float>(event.size.width),
                static_cast<float>(event.size.height));
            m_window.setView(sf::View(visibleArea));

            sf::Vector2u newSize{event.size.width, event.size.height};
            m_logo->setWindowSize(newSize);
            m_pauseText->setWindowSize(newSize);
        }

        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Space) {
            if (!ImGui::GetIO().WantCaptureKeyboard) {
                m_paused = !m_paused;
                m_logo->setVisible(!m_paused);
                m_pauseText->setVisible(m_paused);
            }
        }
    }
}

void AppWindow::update(float dt) {
    m_ui->update(m_window, sf::seconds(dt));

    for (auto& obj : m_objects)
        obj->update(dt);
}

void AppWindow::render() {
    m_window.clear(sf::Color(30, 30, 30));

    for (auto& obj : m_objects)
        obj->draw(m_window);

    m_ui->draw(m_window);

    m_window.display();
}
