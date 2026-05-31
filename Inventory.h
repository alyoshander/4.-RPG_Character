#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>
#include <memory>

class Inventory {
private:
    std::vector<std::unique_ptr<Item>> items;
    int maxWeight;
    int currentWeight;
    
public:
    Inventory(int maxW = 100);
    
    bool addItem(std::unique_ptr<Item> item);
    bool removeItem(int index);
    void useItem(int index, class Character* user);
    
    int getSize() const { return items.size(); }
    int getCurrentWeight() const { return currentWeight; }
    int getMaxWeight() const { return maxWeight; }
    
    Item* getItem(int index) const;
    void print() const;
};

#endif