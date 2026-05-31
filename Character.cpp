#include "Character.h"
#include <iostream>
#include <algorithm>

Character::Character(const std::string& n, float health, float strength, float defense, float speed)
    : name(n), baseHealth(health), currentHealth(health),
      baseStrength(strength), baseDefense(defense), baseSpeed(speed),
      cacheValid(false) {
    recalcStats();
}

void Character::recalcStats() {
    cachedStrength = baseStrength;
    cachedDefense = baseDefense;
    cachedSpeed = baseSpeed;
    
    for (const auto& effect : activeEffects) {
        cachedStrength += effect->getStrengthMod();
        cachedDefense += effect->getDefenseMod();
        cachedSpeed += effect->getSpeedMod();
        
        // Ограничиваем минимальные значения
        if (cachedStrength < 1) cachedStrength = 1;
        if (cachedDefense < 0) cachedDefense = 0;
        if (cachedSpeed < 10) cachedSpeed = 10;
    }
    
    cacheValid = true;
}

float Character::getStrength() const {
    if (!cacheValid) const_cast<Character*>(this)->recalcStats();
    return cachedStrength;
}

float Character::getDefense() const {
    if (!cacheValid) const_cast<Character*>(this)->recalcStats();
    return cachedDefense;
}

float Character::getSpeed() const {
    if (!cacheValid) const_cast<Character*>(this)->recalcStats();
    return cachedSpeed;
}

void Character::takeDamage(float damage) {
    float actualDamage = damage - getDefense();
    if (actualDamage < 1) actualDamage = 1;
    
    currentHealth -= actualDamage;
    std::cout << name << " получает " << actualDamage << " урона! Осталось HP: " << currentHealth << "\n";
    
    if (currentHealth <= 0) {
        std::cout << name << " повержен!\n";
    }
}

void Character::heal(float amount) {
    currentHealth += amount;
    if (currentHealth > baseHealth) currentHealth = baseHealth;
    std::cout << name << " восстанавливает " << amount << " HP. Теперь HP: " << currentHealth << "\n";
}

void Character::addEffect(std::unique_ptr<Effect> effect) {
    std::cout << name << " получает эффект: " << effect->getName() << "\n";
    activeEffects.push_back(std::move(effect));
    cacheValid = false;
}

void Character::updateEffects(float deltaTime) {
    bool needRecalc = false;
    
    for (auto& effect : activeEffects) {
        effect->update(deltaTime);
        if (effect->isExpired()) {
            std::cout << name << ": эффект \"" << effect->getName() << "\" закончился\n";
            needRecalc = true;
        }
    }
    
    // Удаляем истёкшие эффекты
    activeEffects.erase(
        std::remove_if(activeEffects.begin(), activeEffects.end(),
            [](const std::unique_ptr<Effect>& e) { return e->isExpired(); }),
        activeEffects.end()
    );
    
    if (needRecalc) {
        cacheValid = false;
    }
}

void Character::printStats() const {
    std::cout << "\n=== " << name << " ===\n";
    std::cout << "❤️ HP: " << currentHealth << "/" << baseHealth << "\n";
    std::cout << "⚔️ Сила: " << getStrength() << "\n";
    std::cout << "🛡️ Защита: " << getDefense() << "\n";
    std::cout << "💨 Скорость: " << getSpeed() << "\n";
}

void Character::printEffects() const {
    std::cout << "Активные эффекты: ";
    if (activeEffects.empty()) {
        std::cout << "нет\n";
    } else {
        for (const auto& e : activeEffects) {
            std::cout << e->getName() << " (" << e->getRemainingTime() << " сек) ";
        }
        std::cout << "\n";
    }
}