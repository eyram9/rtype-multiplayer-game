#include "Enemy.hpp"
#include <cmath>

Enemy::Enemy(std::size_t id, float x, float y)
    : Entity(id), _speed(100.0f), _movementPattern(0.0f), _alive(true) {
    _transform.x = x;
    _transform.y = y;
    _transform.width = 32.0f;
    _transform.height = 32.0f;
}

void Enemy::update(float deltaTime) {
    if (!_alive) return;
    _movementPattern += deltaTime;
    _transform.x += std::sin(_movementPattern) * _speed * deltaTime;
    if (_transform.x < -50.0f) {
        _alive = false;
    }
}

void Enemy::setSpeed(float speed) {
    _speed = speed;
}
