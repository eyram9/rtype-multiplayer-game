#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <unordered_map>

struct AnimationFrame {
    sf::IntRect rect;
    float duration; 
};

struct Animation {
    std::string name;
    std::vector<AnimationFrame> frames;
    bool loop = true;
};

class Animator {
public:
    void addAnimation(const Animation& anim);
    void play(const std::string& name);
    void stop();
    void setSpeed(float mult);
    void update(float dt);
    bool isPlaying() const;
    sf::IntRect currentFrameRect() const;
    std::string currentAnimationName() const;
    int currentFrameIndex() const;
private:
    std::unordered_map<std::string, Animation> _anims;
    Animation* _current = nullptr;
    int _frame = 0;
    float _timer = 0.f;
    float _speed = 1.f;
    bool _playing = false;
};