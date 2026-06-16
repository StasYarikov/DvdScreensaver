#pragma once

#include "IDrawable.h"

#include <SFML/Graphics.hpp>
#include <string>

class TextObject : public IDrawable {
public:
    TextObject(
        const sf::Font& font,
        const std::string& text,
        unsigned int characterSize,
        sf::Vector2u windowSize
        );

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

    void setText(const std::string& text);
    void setWindowSize(sf::Vector2u size);

private:
    void centerText();

    sf::Text     m_text;
    sf::Vector2u m_windowSize;
};
