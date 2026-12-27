#ifndef __RESAURANT_H
#define __RESAURANT_H

#include "CommercialFacility.h"

class Restaurant : public virtual CommercialFacility
{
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

    const char* getFacilityType() const override;
    int getItemCount() const override;
    const char* getItemName(int index) const override;
    int getItemPrice(int index) const override;

    // All valid food items are available.
    bool isAvailable(int index) const override;

    bool purchase(Visitor& visitor, int index) override;
};

#endif // !__RESAURANT_H