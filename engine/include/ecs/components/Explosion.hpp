#pragma once

namespace ecs {
    
    struct Explosion {
        
        float lifetime {0.0f};          
        float maxLifetime {0.6f};       
        bool shouldDestroy {false};     
        
        float frameDuration {0.1f};     
        int totalFrames {6};            
        
        bool playedSound {false};       
        bool isActive {true};           
        
        Explosion() = default;
        
        Explosion(float duration, int frames) 
            : frameDuration(duration), totalFrames(frames) {
            maxLifetime = duration * frames;
        }
        
        void update(float deltaTime) {
            if (!isActive) return;
            
            lifetime += deltaTime;
            
            if (lifetime >= maxLifetime) {
                shouldDestroy = true;
                isActive = false;
            }
        }
        
        bool shouldBeDestroyed() const {
            return shouldDestroy;
        }
        
        float getProgress() const {
            if (maxLifetime <= 0.0f) return 1.0f;
            return std::min(1.0f, lifetime / maxLifetime);
        }
        
        int getCurrentFrame() const {
            if (frameDuration <= 0.0f || !isActive) return 0;
            
            int frame = static_cast<int>(lifetime / frameDuration);
            return std::min(frame, totalFrames - 1);
        }
        
        bool isFinished() const {
            return lifetime >= maxLifetime;
        }
        
        void reset() {
            lifetime = 0.0f;
            shouldDestroy = false;
            playedSound = false;
            isActive = true;
        }
        
        void setTiming(float duration, int frames) {
            frameDuration = duration;
            totalFrames = frames;
            maxLifetime = duration * frames;
        }
        
        void markSoundPlayed() {
            playedSound = true;
        }
        
        bool hasSoundPlayed() const {
            return playedSound;
        }
    };
}