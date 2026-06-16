#pragma once

#include "IDrawable.h"

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <array>

class LogoObject : public IDrawable {
public:
    LogoObject(const std::vector<std::string>& texturePaths,
               int                              initialIndex,
               sf::Vector2u                     windowSize,
               float                            speed,
               float                            scale,
               const std::array<float, 3>&      color);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

    void setLogoIndex(int index);
    void setSpeed(float speed);
    void setScale(float scale);
    void setColor(const std::array<float, 3>& color);
    void resetPosition();          // сброс в стартовую позицию
    void setWindowSize(sf::Vector2u size);

    int getLogoIndex() const { return m_currentIndex; }
    float getSpeed() const { return m_speed; }
    float getScale() const { return m_scale; }
    const std::array<float,3>& getColor() const { return m_color; }

private:
    void applyColor();
    void clampPosition();          // не дать выйти за экран после смены размера

    std::vector<sf::Texture> m_textures;
    sf::Sprite m_sprite;

    int m_currentIndex = 0;
    float m_speed = 200.f;
    float m_scale = 1.f;
    float m_realScale = 1.f;
    std::array<float, 3> m_color = {1.f, 1.f, 1.f};

    sf::Vector2f m_velocity;      // направление × скорость (пикселей/сек)
    sf::Vector2u m_windowSize;

    sf::Vector2f m_startPosition;
    sf::Vector2f m_startVelocity;
};
