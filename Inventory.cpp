#include "Inventory.h"
#include <iostream>

Inventory::Inventory(int maxW) : maxWeight(maxW), currentWeight(0) {}

bool Inventory::addItem(std::unique_ptr<Item> item) {
    int newWeight = currentWeight + item->getWeight();
    if (newWeight > maxWeight) {
        std::cout << "Недостаточно места в инвентаре!\n";
        return false;
    }
    
    std::cout << "Добавлено: " << item->getName() << "\n";
    currentWeight = newWeight;
    items.push_back(std::move(item));
    return true;
}

bool Inventory::removeItem(int index) {
    if (index < 0 || index >= static_cast<int>(items.size())) {
        return false;
    }
    
    currentWeight -= items[index]->getWeight();
    items.erase(items.begin() + index);
    return true;
}

void Inventory::useItem(int index, Character* user) {
    if (index < 0 || index >= static_cast<int>(items.size())) {
        std::cout << "Неверный индекс предмета\n";
        return;
    }
    
    items[index]->use(user);
    removeItem(index);
}

Item* Inventory::getItem(int index) const {
    if (index < 0 || index >= static_cast<int>(items.size())) {
        return nullptr;
    }
    return items[index].get();
}

void Inventory::print() const {
    std::cout << "Инвентарь (вес: " << currentWeight << "/" << maxWeight << "):\n";
    if (items.empty()) {
        std::cout << "  Пусто\n";
        return;
    }
    
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << "  " << i << ". " << items[i]->getName() 
                  << " (вес: " << items[i]->getWeight() << ")\n"
                  << "     " << items[i]->getDescription() << "\n";
    }
}