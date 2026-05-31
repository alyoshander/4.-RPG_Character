#include "Character.h"
#include "Consumable.h"
#include "Equipment.h"
#include "Debuff.h"
#include <iostream>
#include <memory>
#include <thread>
#include <chrono>

int main() {
    std::cout << "=== РПГ-ПЕРСОНАЖ С ИНВЕНТАРЁМ И ЭФФЕКТАМИ ===\n\n";
    
    // Создаём героя
    Character hero("Альтаир", 100.0f, 20.0f, 10.0f, 30.0f);
    hero.printStats();
    
    // Создаём предметы
    auto healthPotion = std::make_unique<Consumable>(
        "Малое зелье здоровья", "Восстанавливает 30 HP", 1, 50,
        30.0f, 0.0f, 0.0f, 0.0f
    );
    
    auto strengthPotion = std::make_unique<Consumable>(
        "Зелье силы", "Увеличивает силу на 10 на 8 секунд", 1, 80,
        0.0f, 10.0f, 0.0f, 8.0f
    );
    
    auto ironSword = std::make_unique<Equipment>(
        "Железный меч", "Обычный железный меч", 5, 150,
        Slot::WEAPON, 8.0f, 0.0f, 0.0f
    );
    
    auto leatherArmor = std::make_unique<Equipment>(
        "Кожаный доспех", "Лёгкая броня", 8, 200,
        Slot::CHEST, 0.0f, 5.0f, 2.0f
    );
    
    // Добавляем в инвентарь
    hero.getInventory().addItem(std::move(healthPotion));
    hero.getInventory().addItem(std::move(strengthPotion));
    hero.getInventory().addItem(std::move(ironSword));
    hero.getInventory().addItem(std::move(leatherArmor));
    
    hero.getInventory().print();
    
    // Создаём врага (отдельный объект для демонстрации)
    Character enemy("Гоблин", 50.0f, 15.0f, 5.0f, 25.0f);
    enemy.printStats();
    
    std::cout << "\n=== БОЙ ===\n";
    
    // Симуляция боя (8 секунд)
    auto startTime = std::chrono::steady_clock::now();
    float lastTime = 0;
    bool fightActive = true;
    bool swordEquipped = false;
    bool armorEquipped = false;
    
    while (fightActive) {
        auto now = std::chrono::steady_clock::now();
        float currentTime = std::chrono::duration<float>(now - startTime).count();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        
        if (currentTime >= 8.0f) break;
        
        // Обновляем эффекты
        hero.updateEffects(deltaTime);
        enemy.updateEffects(deltaTime);
        
        // Демонстрация по таймеру
        if (currentTime > 1.0f && !swordEquipped) {
            std::cout << "\n--- Герой экипирует меч! ---\n";
            hero.getInventory().useItem(2, &hero);
            swordEquipped = true;
            hero.printStats();
        }
        
        if (currentTime > 2.5f && !armorEquipped) {
            std::cout << "\n--- Герой надевает доспех! ---\n";
            hero.getInventory().useItem(3, &hero);
            armorEquipped = true;
            hero.printStats();
        }
        
        if (currentTime > 4.0f && currentTime < 4.5f) {
            std::cout << "\n--- Герой пьёт зелье силы! ---\n";
            hero.getInventory().useItem(1, &hero);
            hero.printStats();
        }
        
        if (currentTime > 6.0f && currentTime < 6.5f) {
            std::cout << "\n--- Герой атакует! ---\n";
            float damage = hero.getStrength() + 5;
            enemy.takeDamage(damage);
            enemy.printStats();
        }
        
        if (currentTime > 7.0f && !enemy.isAlive()) {
            std::cout << "\n🏆 ПОБЕДА! 🏆\n";
            fightActive = false;
        }
        
        // Отображаем эффекты
        if (static_cast<int>(currentTime * 2) != static_cast<int>(lastTime * 2)) {
            hero.printEffects();
            enemy.printEffects();
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    std::cout << "\n=== ИТОГОВОЕ СОСТОЯНИЕ ===\n";
    hero.printStats();
    hero.printEffects();
    
    std::cout << "\nИнвентарь после боя:\n";
    hero.getInventory().print();
    
    return 0;
}