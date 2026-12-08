/**
 * @author Dax Hanel [Dax.Hanel@uleth.ca], Aleem Mir [Aleem.Mir@uleth.ca],
 * Joshua Tsui [Joshua.Tsui@uleth.ca]
 * @date Fall 2026
 */
#include "Inventory.hpp"

#include <iostream>
#include <utility>

void Inventory::addItem(std::unique_ptr<ItemBase> item) {
    if (item != nullptr) {
        items.push_back(std::move(item));
    }
}

void Inventory::removeItem(const ItemBase& item) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->get() == &item) {
            items.erase(it);
            std::cout << "Item removed from inventory" << std::endl;
            return;
        }
    }
    std::cout << "Item not found" << std::endl;
}

void Inventory::displayInventory() {
    if (items.empty()) {
        std::cout << "\nInventory is empty" << std::endl;
        return;
    }

    std::cout << "\n----------Inventory----------" << std::endl;
    for (const auto& item : items) {
        item->display();
    }
    std::cout << "\n" << std::endl;
}

const std::vector<std::unique_ptr<ItemBase>>& Inventory::getItems()
const {
    return items;
}
