#pragma once
#include "ecs/components/Transform.hpp"
#include <SFML/Graphics.hpp>

namespace ecs {

class CollisionUtils {
public:
    static bool checkAABB(const Transform& a, const Transform& b);
    static bool checkAABB(const sf::FloatRect& a, const sf::FloatRect& b);
    static bool checkCircle(const Transform& a, const Transform& b, float radiusA, float radiusB);
    static bool checkPointInRect(float x, float y, const Transform& rect);
    static bool checkPointInRect(const sf::Vector2f& point, const sf::FloatRect& rect);
    
    static sf::Vector2f getCollisionNormal(const Transform& a, const Transform& b);
    static float getDistance(const Transform& a, const Transform& b);
    static sf::Vector2f getDirection(const Transform& from, const Transform& to);
};

} 