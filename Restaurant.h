#ifndef BESTPARK_RESTAURANT_H
#define BESTPARK_RESTAURANT_H

#include "CommercialFacility.h"

class Restaurant : public virtual CommercialFacility {
private:
    char** menuItems;
    int* menuPrices;
    int menuSize;

protected:
    bool purchaseFood(Visitor& visitor, int foodIndex);

public:
    Restaurant(const Park& park, const char* name);
    ~Restaurant() override;

    // Copies the item name and validates the price.
    void addMenuItem(const char* name, int price);

    bool hasCompleteCatalog() const override;

    inline const char* getFacilityType() const override {
        return "Restaurant";
    }

    int getItemCount() const override {
        return menuSize;
    }

    const char* getItemName(int index) const override {
        if (index < 0 || index >= menuSize) {
            throw std::out_of_range("Restaurant menu index out of range");
        }
        return menuItems[index];
    }

    int getItemPrice(int index) const override {
        if (index < 0 || index >= menuSize) {
            throw std::out_of_range("Restaurant menu index out of range");
        }
        return menuPrices[index];
    }

    // All valid food items are available.
    bool isAvailable(int index) const override;

    bool purchase(Visitor& visitor, int index) override;
};

#endif
