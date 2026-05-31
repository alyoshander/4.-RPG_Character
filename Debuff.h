#ifndef DEBUFF_H
#define DEBUFF_H

#include "Effect.h"

class Debuff : public Effect {
public:
    Debuff(const std::string& n, float dur, float strMod, float defMod, float spdMod)
        : Effect(n, dur, strMod, defMod, spdMod) {}
    
    ~Debuff() override = default;
};

#endif