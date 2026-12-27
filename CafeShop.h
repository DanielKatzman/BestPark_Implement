#ifndef __CAFE_SHOP_H
#define __CAFE_SHOP_H


#include "Restaurant.h"
#include "GiftShop.h"

class CafeShop : public Restaurant, public GiftShop
{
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


    inline int getItemCount() const override {
        return Restaurant::getItemCount() + GiftShop::getItemCount();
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

#endif // !__CAFE_SHOP_H