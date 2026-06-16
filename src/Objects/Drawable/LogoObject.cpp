#include "LogoObject.h"

#include <stdexcept>
#include <cmath>

LogoObject::LogoObject(
    const std::vector<std::string>& texturePaths,
    int initialIndex,
    sf::Vector2u windowSize,
    float speed,
    float scale,
    const std::array<float, 3>& color
    ):
m_currentIndex(initialIndex),
m_speed(speed),
m_scale(scale),
m_color(color),
m_windowSize(windowSize)
{
    m_textures.resize(texturePaths.size());
    for (std::size_t i = 0; i < texturePaths.size(); ++i) {
        if (!m_textures[i].loadFromFile(texturePaths[i]))
            throw std::runtime_error("Cannot load texture: " + texturePaths[i]);
        m_textures[i].setSmooth(true);
    }

    m_sprite.setTexture(m_textures[m_currentIndex]);

    m_startPosition = {
        static_cast<float>(windowSize.x) * 0.5f,
        static_cast<float>(windowSize.y) * 0.5f
    };
    m_sprite.setPosition(m_startPosition);
    m_sprite.setOrigin(
        m_textures[m_currentIndex].getSize().x * 0.5f,
        m_textures[m_currentIndex].getSize().y * 0.5f
    );

    const float inv = 1.f / std::sqrt(2.f);
    m_startVelocity = { m_speed * inv, m_speed * inv };
    m_velocity      = m_startVelocity;

    setScale(scale);
    applyColor();
}

void LogoObject::update(float dt) {
    if (!m_visible) return;

    sf::Vector2f pos = m_sprite.getPosition();
    pos += m_velocity * dt;

    auto texSize = m_textures[m_currentIndex].getSize();
    float halfW = texSize.x * m_realScale * 0.5f;
    float halfH = texSize.y * m_realScale * 0.5f;

    float maxX = static_cast<float>(m_windowSize.x);
    float maxY = static_cast<float>(m_windowSize.y);

    if (pos.x - halfW < 0.f) {
        pos.x = halfW;
        m_velocity.x = std::abs(m_velocity.x);
    } else if (pos.x + halfW > maxX) {
        pos.x = maxX - halfW;
        m_velocity.x = -std::abs(m_velocity.x);
    }

    if (pos.y - halfH < 0.f) {
        pos.y = halfH;
        m_velocity.y = std::abs(m_velocity.y);
    } else if (pos.y + halfH > maxY) {
        pos.y = maxY - halfH;
        m_velocity.y = -std::abs(m_velocity.y);
    }

    m_sprite.setPosition(pos);
}

void LogoObject::draw(sf::RenderWindow& window) {
    if (!m_visible) return;
    window.draw(m_sprite);
}

void LogoObject::setLogoIndex(int index) {
    if (index < 0 || index >= static_cast<int>(m_textures.size())) return;
    m_currentIndex = index;
    m_sprite.setTexture(m_textures[m_currentIndex], true); // true = сбросить rect текстуры

    auto texSize = m_textures[m_currentIndex].getSize();
    m_sprite.setOrigin(
        texSize.x * 0.5f,
        texSize.y * 0.5f
    );

    m_realScale = m_scale;
    m_sprite.setScale(m_realScale, m_realScale);

    clampPosition();
}

void LogoObject::setSpeed(float speed) {
    m_speed = speed;
    float len = std::sqrt(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    if (len > 0.f) {
        m_velocity = (m_velocity / len) * m_speed;
    } else {
        const float inv = 1.f / std::sqrt(2.f);
        m_velocity = { m_speed * inv, m_speed * inv };
    }
}

void LogoObject::setScale(float scale) {
    m_scale = scale;
    m_realScale = scale; // запоминаем реальный scale
    m_sprite.setScale(m_realScale, m_realScale);
    clampPosition();
}

void LogoObject::setColor(const std::array<float, 3>& color) {
    m_color = color;
    applyColor();
}

void LogoObject::resetPosition() {
    m_sprite.setPosition(m_startPosition);
    const float inv = 1.f / std::sqrt(2.f);
    m_velocity = { m_speed * inv, m_speed * inv };
}

void LogoObject::setWindowSize(sf::Vector2u size) {
    m_windowSize = size;
    clampPosition();
}

// ── Private ───────────────────────────────────────────────────────────────────

void LogoObject::applyColor() {
    sf::Uint8 r = static_cast<sf::Uint8>(m_color[0] * 255.f);
    sf::Uint8 g = static_cast<sf::Uint8>(m_color[1] * 255.f);
    sf::Uint8 b = static_cast<sf::Uint8>(m_color[2] * 255.f);
    m_sprite.setColor(sf::Color(r, g, b));
}

void LogoObject::clampPosition() {
    auto texSize = m_textures[m_currentIndex].getSize();
    float halfW = texSize.x * m_realScale * 0.5f;
    float halfH = texSize.y * m_realScale * 0.5f;

    float maxX = static_cast<float>(m_windowSize.x);
    float maxY = static_cast<float>(m_windowSize.y);

    sf::Vector2f pos = m_sprite.getPosition();
    pos.x = std::max(halfW, std::min(pos.x, maxX - halfW));
    pos.y = std::max(halfH, std::min(pos.y, maxY - halfH));
    m_sprite.setPosition(pos);
}




