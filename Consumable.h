#ifndef CONSUMABLE_H
#define CONSUMABLE_H

#include "Item.h"

class Consumable : public Item {
private:
    float healAmount;
    float strengthBuff;
    float defenseBuff;
    float duration;
    
public:
    Consumable(const std::string& n, const std::string& desc, int w, int v,
               float heal, float strBuff, float defBuff, float dur);
    
    void use(Character* user) override;
};

#endif