#pragma once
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

    const char* getFacilityType() const override;
    int getItemCount() const override;
    const char* getItemName(int index) const override;
    int getItemPrice(int index) const override;

    // Requires positive stock.
    bool isAvailable(int index) const override;

    bool purchase(Visitor& visitor, int index) override;
};