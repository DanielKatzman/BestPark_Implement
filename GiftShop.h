#ifndef __GIFT_SHOP_H
#define __GIFT_SHOP_H


#include "CommercialFacility.h"

class GiftShop : public virtual CommercialFacility
{
private:
    char** products;
    int* productPrices;
    int* stock;
    int productCount;

protected:
    bool purchaseProduct(Visitor& visitor, int productIndex);

public:
    GiftShop(const Park& park, const char* name);
    ~GiftShop() override;

    // Copies the product name and validates price and quantity.
    void addProduct(const char* name, int price, int quantity);

    bool hasCompleteCatalog() const override;

    inline const char* getFacilityType() const override {
        return "GiftShop";
    }
        
    inline int getItemCount() const override {
        return productCount;
    }
    inline const char* getItemName(int index) const override {
        if (index < 0 || index >= productCount)
        {
            throw std::out_of_range("GiftShop product index out of range");
        }
        return products[index];
    }
    inline int getItemPrice(int index) const override {
        if (index < 0 || index >= productCount)
        {
            throw std::out_of_range("GiftShop product index out of range");
        }
        return productPrices[index];
    }

    // Requires positive stock.
    bool isAvailable(int index) const override;

    bool purchase(Visitor& visitor, int index) override; // need to go over it and check!
};

#endif // !__GIFT_SHOP_H