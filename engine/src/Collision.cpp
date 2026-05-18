#include "Collision.hpp"
#include <cmath>

namespace ecs {

bool CollisionUtils::checkAABB(const Transform& a, const Transform& b) {
    return (a.x < b.x + b.width &&
            a.x + a.width > b.x &&
            a.y < b.y + b.height &&
            a.y + a.height > b.y);
}

bool CollisionUtils::checkAABB(const sf::FloatRect& a, const sf::FloatRect& b) {
    return a.intersects(b);
}

bool CollisionUtils::checkCircle(const Transform& a, const Transform& b, float radiusA, float radiusB) {
    sf::Vector2f centerA = a.getCenter();
    sf::Vector2f centerB = b.getCenter();
    
    float dx = centerA.x - centerB.x;
    float dy = centerA.y - centerB.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    
    return distance < (radiusA + radiusB);
}

bool CollisionUtils::checkPointInRect(float x, float y, const Transform& rect) {
    return (x >= rect.x && x <= rect.x + rect.width &&
            y >= rect.y && y <= rect.y + rect.height);
}

bool CollisionUtils::checkPointInRect(const sf::Vector2f& point, const sf::FloatRect& rect) {
    return rect.contains(point);
}

sf::Vector2f CollisionUtils::getCollisionNormal(const Transform& a, const Transform& b) {
    sf::Vector2f centerA = a.getCenter();
    sf::Vector2f centerB = b.getCenter();
    
    sf::Vector2f direction = centerA - centerB;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    
    if (length > 0) {
        return sf::Vector2f(direction.x / length, direction.y / length);
    }
    
    return sf::Vector2f(0, 0);
}

float CollisionUtils::getDistance(const Transform& a, const Transform& b) {
    sf::Vector2f centerA = a.getCenter();
    sf::Vector2f centerB = b.getCenter();
    
    float dx = centerA.x - centerB.x;
    float dy = centerA.y - centerB.y;
    
    return std::sqrt(dx * dx + dy * dy);
}

sf::Vector2f CollisionUtils::getDirection(const Transform& from, const Transform& to) {
    sf::Vector2f centerFrom = from.getCenter();
    sf::Vector2f centerTo = to.getCenter();
    
    sf::Vector2f direction = centerTo - centerFrom;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    
    if (length > 0) {
        return sf::Vector2f(direction.x / length, direction.y / length);
    }
    
    return sf::Vector2f(0, 0);
}

} 