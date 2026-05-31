#ifndef CHARACTER_H
#define CHARACTER_H

#include "Inventory.h"
#include "Effect.h"
#include <string>
#include <vector>
#include <memory>

class Character {
private:
    std::string name;
    float baseHealth;
    float currentHealth;
    float baseStrength;
    float baseDefense;
    float baseSpeed;
    
    Inventory inventory;
    std::vector<std::unique_ptr<Effect>> activeEffects;
    
    // Кешированные значения с учётом эффектов
    float cachedStrength;
    float cachedDefense;
    float cachedSpeed;
    bool cacheValid;
    
    void recalcStats();
    
public:
    Character(const std::string& name, float health, float strength, float defense, float speed);
    
    // Основные действия
    void takeDamage(float damage);
    void heal(float amount);
    void addEffect(std::unique_ptr<Effect> effect);
    void updateEffects(float deltaTime);
    
    // Инвентарь
    Inventory& getInventory() { return inventory; }
    
    // Геттеры (с учётом эффектов)
    float getStrength() const;
    float getDefense() const;
    float getSpeed() const;
    float getCurrentHealth() const { return currentHealth; }
    float getMaxHealth() const { return baseHealth; }
    std::string getName() const { return name; }
    
    bool isAlive() const { return currentHealth > 0; }
    
    // Отладка
    void printStats() const;
    void printEffects() const;
};

#endif