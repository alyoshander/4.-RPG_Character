#ifndef BUFF_H
#define BUFF_H

#include "Effect.h"

class Buff : public Effect {
public:
    Buff(const std::string& n, float dur, float strMod, float defMod, float spdMod)
        : Effect(n, dur, strMod, defMod, spdMod) {}
    
    ~Buff() override = default;
};

#endif