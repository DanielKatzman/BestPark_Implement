#ifndef BESTPARK_CAFE_SHOP_H
#define BESTPARK_CAFE_SHOP_H

#include "GiftShop.h"
#include "Restaurant.h"

class CafeShop : public Restaurant, public GiftShop {
private:
    // Converts a combined catalog index to a parent-local index.
    // Returns true for food and false for merchandise.
    bool resolveItem(int index, int& localIndex) const;

public:
    CafeShop(const Park& park, const char* name);

    // Requires both food and merchandise.
    bool hasCompleteCatalog() const override;

    inline const char* getFacilityType() const override {
        return "CafeShop";
    }

    int getItemCount() const override {
        const int foodCount = Restaurant::getItemCount();
        const int productCount = GiftShop::getItemCount();

        if (foodCount > MAX_INT_VALUE - productCount) {
            throw std::overflow_error("Too many cafe items");
        }

        return foodCount + productCount;
    }

    inline const char* getItemName(int index) const override {
        int localIndex = 0;
        return resolveItem(index, localIndex)
            ? Restaurant::getItemName(localIndex)
            : GiftShop::getItemName(localIndex);
    }

    inline int getItemPrice(int index) const override {
        int localIndex = 0;
        return resolveItem(index, localIndex)
            ? Restaurant::getItemPrice(localIndex)
            : GiftShop::getItemPrice(localIndex);
    }

    bool isAvailable(int index) const override;

    bool purchase(Visitor& visitor, int index) override;
};

#endif
