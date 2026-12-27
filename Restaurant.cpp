#include "Restaurant.h"

#include <climits>
#include <cstring>
#include <stdexcept>

#include "Visitor.h"

Restaurant::Restaurant(const Park& park, const char* name)
    : CommercialFacility(park, name), menuItems(nullptr), menuPrices(nullptr), menuSize(0) {
}

Restaurant::~Restaurant() {
    for (int i = 0; i < menuSize; ++i) {
        delete[] menuItems[i];
    }
    delete[] menuItems;
    delete[] menuPrices;
}

void Restaurant::addMenuItem(const char* name, int price) {
    if (!name || name[0] == '\0' || price < 0) {
        throw std::invalid_argument("Invalid menu item name or price");
    }
    if (menuSize == INT_MAX) {
        throw std::overflow_error("Too many menu items");
    }

    char** newItems = new char*[menuSize + 1];
    int* newPrices = nullptr;
    try {
        newPrices = new int[menuSize + 1];
        const std::size_t length = std::strlen(name) + 1;
        newItems[menuSize] = new char[length];
        std::memcpy(newItems[menuSize], name, length);
    } catch (...) {
        delete[] newItems;
        delete[] newPrices;
        throw;
    }

    for (int i = 0; i < menuSize; ++i) {
        newItems[i] = menuItems[i];
        newPrices[i] = menuPrices[i];
    }
    newPrices[menuSize] = price;

    delete[] menuItems;
    delete[] menuPrices;

    menuItems = newItems;
    menuPrices = newPrices;
    ++menuSize;
}

bool Restaurant::hasCompleteCatalog() const {
    if (menuSize <= 0 || !menuItems || !menuPrices) {
        return false;
    }

    for (int i = 0; i < menuSize; ++i) {
        if (!menuItems[i] || menuItems[i][0] == '\0' || menuPrices[i] < 0) {
            return false;
        }
    }
    return true;
}

const char* Restaurant::getFacilityType() const {
    return "Restaurant";
}

int Restaurant::getItemCount() const {
    return menuSize;
}

const char* Restaurant::getItemName(int index) const {
    if (index < 0 || index >= menuSize) {
        throw std::out_of_range("Restaurant menu index out of range");
    }
    return menuItems[index];
}

int Restaurant::getItemPrice(int index) const {
    if (index < 0 || index >= menuSize) {
        throw std::out_of_range("Restaurant menu index out of range");
    }
    return menuPrices[index];
}

bool Restaurant::isAvailable(int index) const {
    if (index < 0 || index >= menuSize) {
        throw std::out_of_range("Restaurant menu index out of range");
    }
    return menuItems[index] != nullptr;
}

bool Restaurant::purchaseFood(Visitor& visitor, int foodIndex) {
    if (!Restaurant::isAvailable(foodIndex) || !isRegisteredCustomer(visitor)) {
        return false;
    }

    const int price = menuPrices[foodIndex];
    if (!(visitor >= price)) {
        return false;
    }

    visitor -= price;
    return true;
}

bool Restaurant::purchase(Visitor& visitor, int index) {
    return purchaseFood(visitor, index);
}
