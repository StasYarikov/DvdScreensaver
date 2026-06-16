#include "TextObject.h"

TextObject::TextObject(
    const sf::Font& font,
    const std::string& text,
    unsigned int characterSize,
    sf::Vector2u windowSize
    ):
m_windowSize(windowSize)
{
    m_text.setFont(font);
    m_text.setCharacterSize(characterSize);
    m_text.setFillColor(sf::Color::White);
    m_text.setOutlineColor(sf::Color::Black);
    m_text.setOutlineThickness(3.f);
    setText(text);
    m_visible = false; // изначально скрыт
}

void TextObject::update(float /*dt*/) {
}

void TextObject::draw(sf::RenderWindow& window) {
    if (!m_visible) return;
    window.draw(m_text);
}

void TextObject::setText(const std::string& text) {
    m_text.setString(sf::String::fromUtf8(text.begin(), text.end()));
    centerText();
}

void TextObject::setWindowSize(sf::Vector2u size) {
    m_windowSize = size;
    centerText();
}

void TextObject::centerText() {
    sf::FloatRect bounds = m_text.getLocalBounds();
    m_text.setOrigin(bounds.left + bounds.width  * 0.5f,
                     bounds.top  + bounds.height * 0.5f);
    m_text.setPosition(
        static_cast<float>(m_windowSize.x) * 0.5f,
        static_cast<float>(m_windowSize.y) * 0.5f
    );
}
