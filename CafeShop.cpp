#include "CafeShop.h"

#include <stdexcept>

const int MAX_INT_VALUE = 2147483647;

CafeShop::CafeShop(const Park& park, const char* name)
    : CommercialFacility(park, name), Restaurant(park, name), GiftShop(park, name) {
}

bool CafeShop::hasCompleteCatalog() const {
    return Restaurant::hasCompleteCatalog() && GiftShop::hasCompleteCatalog();
}

int CafeShop::getItemCount() const {
    const int foodCount = Restaurant::getItemCount();
    const int productCount = GiftShop::getItemCount();
    if (foodCount > MAX_INT_VALUE - productCount) {
        throw std::overflow_error("Too many cafe items");
    }
    return foodCount + productCount;
}

bool CafeShop::isAvailable(int index) const {
    int localIndex = 0;
    return resolveItem(index, localIndex)
        ? Restaurant::isAvailable(localIndex)
        : GiftShop::isAvailable(localIndex);
}

bool CafeShop::purchase(Visitor& visitor, int index) {
    int localIndex = 0;
    return resolveItem(index, localIndex)
        ? Restaurant::purchaseFood(visitor, localIndex)
        : GiftShop::purchaseProduct(visitor, localIndex);
}

bool CafeShop::resolveItem(int index, int& localIndex) const {
    const int foodCount = Restaurant::getItemCount();
    if (index < 0) {
        throw std::out_of_range("CafeShop item index out of range");
    }

    if (index < foodCount) {
        localIndex = index;
        return true;
    }

    localIndex = index - foodCount;
    if (localIndex >= GiftShop::getItemCount()) {
        throw std::out_of_range("CafeShop item index out of range");
    }

    return false;
}
