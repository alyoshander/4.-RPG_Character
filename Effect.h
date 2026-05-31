#ifndef EFFECT_H
#define EFFECT_H

#include <string>

class Effect {
protected:
    std::string name;
    float duration;
    float remaining;
    
    float strengthMod;
    float defenseMod;
    float speedMod;
    
public:
    Effect(const std::string& n, float dur, float strMod, float defMod, float spdMod)
        : name(n), duration(dur), remaining(dur), 
          strengthMod(strMod), defenseMod(defMod), speedMod(spdMod) {}
    
    virtual ~Effect() = default;
    
    void update(float deltaTime) {
        if (remaining > 0) {
            remaining -= deltaTime;
            if (remaining < 0) remaining = 0;
        }
    }
    
    bool isExpired() const { return remaining <= 0; }
    float getRemainingTime() const { return remaining; }
    
    std::string getName() const { return name; }
    float getStrengthMod() const { return strengthMod; }
    float getDefenseMod() const { return defenseMod; }
    float getSpeedMod() const { return speedMod; }
};

#endif