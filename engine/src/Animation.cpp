#include "Animation.hpp"

void Animator::addAnimation(const Animation& anim) {
    _anims[anim.name] = anim;
}

void Animator::play(const std::string& name) {
    auto it = _anims.find(name);
    if (it != _anims.end()) {
        _current = &it->second;
        _frame = 0;
        _timer = 0.f;
        _playing = true;
    }
}

void Animator::stop() {
    _playing = false;
}

void Animator::setSpeed(float mult) {
    _speed = mult;
}

void Animator::update(float dt) {
    if (!_playing || !_current || _current->frames.empty()) return;
    _timer += dt * _speed;
    while (_timer >= _current->frames[_frame].duration) {
        _timer -= _current->frames[_frame].duration;
        _frame++;
        if (_frame >= (int)_current->frames.size()) {
            if (_current->loop)
                _frame = 0;
            else {
                _frame = (int)_current->frames.size() - 1;
                _playing = false;
                break;
            }
        }
    }
}

bool Animator::isPlaying() const {
    return _playing;
}

sf::IntRect Animator::currentFrameRect() const {
    if (!_current || _current->frames.empty()) return sf::IntRect();
    return _current->frames[_frame].rect;
}

std::string Animator::currentAnimationName() const {
    return _current ? _current->name : "";
}

int Animator::currentFrameIndex() const {
    return _frame;
}