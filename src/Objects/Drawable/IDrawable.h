#pragma once

#include <SFML/Graphics.hpp>

class IDrawable {
public:
    virtual ~IDrawable() = default;

    virtual void update(float dt) = 0;

    virtual void draw(sf::RenderWindow& window) = 0;

    virtual void setVisible(bool visible) { m_visible = visible; }
    virtual bool isVisible() const        { return m_visible; }

protected:
    bool m_visible = true;
};
