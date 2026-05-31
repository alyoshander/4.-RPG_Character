#include "Equipment.h"
#include "Character.h"
#include "Buff.h"
#include <memory>

Equipment::Equipment(const std::string& n, const std::string& desc, int w, int v,
                     Slot s, float strBonus, float defBonus, float spdBonus)
    : Item(n, desc, w, v), slot(s), strengthBonus(strBonus), 
      defenseBonus(defBonus), speedBonus(spdBonus) {}

void Equipment::use(Character* user) {
    // Экипировка даёт постоянный эффект
    auto buff = std::make_unique<Buff>(
        name,
        999.0f,  // очень долго (практически навсегда)
        strengthBonus,
        defenseBonus,
        speedBonus
    );
    user->addEffect(std::move(buff));
}