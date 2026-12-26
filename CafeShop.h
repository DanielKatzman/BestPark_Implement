#pragma once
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

    const char* getFacilityType() const override;
    int getItemCount() const override;
    const char* getItemName(int index) const override;
    int getItemPrice(int index) const override;
    bool isAvailable(int index) const override;

    bool purchase(Visitor& visitor, int index) override;
};