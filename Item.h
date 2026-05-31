#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
protected:
    std::string name;
    std::string description;
    int weight;
    int value;
    
public:
    Item(const std::string& n, const std::string& desc, int w, int v)
        : name(n), description(desc), weight(w), value(v) {}
    
    virtual ~Item() = default;
    
    virtual void use(class Character* user) = 0;  // Чисто виртуальный метод
    
    std::string getName() const { return name; }
    std::string getDescription() const { return description; }
    int getWeight() const { return weight; }
    int getValue() const { return value; }
};

#endif