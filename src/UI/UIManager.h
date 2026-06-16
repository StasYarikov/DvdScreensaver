#pragma once

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

#include <vector>
#include <string>
#include <array>

class LogoObject;
class TextObject;

struct UIState {
    int logoIndex = 0;
    float speed = 200.f;
    float scale = 1.f;
    std::array<float, 3> color = {1.f, 1.f, 1.f};
    char pauseText[256] = "Pause";
};

class UIManager {
public:
    UIManager(
        const std::vector<std::string>& logoNames,
        UIState& state,
        LogoObject& logo,
        TextObject& pauseText
        );

    void init(sf::RenderWindow& window);

    void processEvent(sf::RenderWindow& window, const sf::Event& event);

    void update(sf::RenderWindow& window, sf::Time dt);

    void draw(sf::RenderWindow& window);

    void shutdown();

private:
    void buildUI();

    std::vector<std::string> m_logoNames;
    UIState& m_state;
    LogoObject& m_logo;
    TextObject& m_pauseText;
};
