#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include "Item.h"

enum class Slot {
    HEAD,
    CHEST,
    WEAPON,
    OFFHAND,
    LEGS,
    FEET
};

class Equipment : public Item {
private:
    Slot slot;
    float strengthBonus;
    float defenseBonus;
    float speedBonus;
    
public:
    Equipment(const std::string& n, const std::string& desc, int w, int v,
              Slot s, float strBonus, float defBonus, float spdBonus);
    
    void use(Character* user) override;
    
    Slot getSlot() const { return slot; }
    float getStrengthBonus() const { return strengthBonus; }
    float getDefenseBonus() const { return defenseBonus; }
    float getSpeedBonus() const { return speedBonus; }
};

#endif