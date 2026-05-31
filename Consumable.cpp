#include "Consumable.h"
#include "Character.h"
#include "Buff.h"
#include <memory>

Consumable::Consumable(const std::string& n, const std::string& desc, int w, int v,
                       float heal, float strBuff, float defBuff, float dur)
    : Item(n, desc, w, v), healAmount(heal), strengthBuff(strBuff), 
      defenseBuff(defBuff), duration(dur) {}

void Consumable::use(Character* user) {
    if (healAmount > 0) {
        user->heal(healAmount);
    }
    
    if (strengthBuff != 0 || defenseBuff != 0) {
        auto buff = std::make_unique<Buff>(
            "Эффект от " + name,
            duration,
            strengthBuff,
            defenseBuff,
            0  // не меняет скорость
        );
        user->addEffect(std::move(buff));
    }
}