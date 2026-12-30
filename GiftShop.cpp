#include "GiftShop.h"

#include <stdexcept>
#include <string.h>

#include "Visitor.h"

const int MAX_INT_VALUE = 2147483647;

GiftShop::GiftShop(const Park& park, const char* name)
    : CommercialFacility(park, name) {
    products = nullptr;
    productPrices = nullptr;
    stock = nullptr;
    productCount = 0;
}

GiftShop::~GiftShop() {
    for (int i = 0; i < productCount; ++i) {
        delete[] products[i];
    }
    delete[] products;
    delete[] productPrices;
    delete[] stock;
}

void GiftShop::addProduct(const char* name, int price, int quantity) {
    if (!name || name[0] == '\0' || price < 0 || quantity < 0) {
        throw std::invalid_argument("Invalid product name, price, or quantity");
    }
    if (productCount == MAX_INT_VALUE) {
        throw std::overflow_error("Too many products");
    }

    char** newProducts = new char*[productCount + 1];
    int* newPrices = nullptr;
    int* newStock = nullptr;
    try {
        newPrices = new int[productCount + 1];
        newStock = new int[productCount + 1];
        newProducts[productCount] = new char[strlen(name) + 1];
        strcpy(newProducts[productCount], name);
    } catch (...) {
        delete[] newProducts;
        delete[] newPrices;
        delete[] newStock;
        throw;
    }

    for (int i = 0; i < productCount; ++i) {
        newProducts[i] = products[i];
        newPrices[i] = productPrices[i];
        newStock[i] = stock[i];
    }
    newPrices[productCount] = price;
    newStock[productCount] = quantity;

    delete[] products;
    delete[] productPrices;
    delete[] stock;

    products = newProducts;
    productPrices = newPrices;
    stock = newStock;
    ++productCount;
}

bool GiftShop::hasCompleteCatalog() const {
    if (productCount <= 0 || !products || !productPrices || !stock) {
        return false;
    }

    for (int i = 0; i < productCount; ++i) {
        if (!products[i] || products[i][0] == '\0' || productPrices[i] < 0 || stock[i] < 0) {
            return false;
        }
    }
    return true;
}

bool GiftShop::isAvailable(int index) const {
    if (index < 0 || index >= productCount) {
        throw std::out_of_range("GiftShop product index out of range");
    }
    return products[index] != nullptr && productPrices[index] >= 0 && stock[index] > 0;
}

bool GiftShop::purchaseProduct(Visitor& visitor, int productIndex) {
    // The index is local to GiftShop, even when the object is a CafeShop.
    if (!GiftShop::isAvailable(productIndex) || !isRegisteredCustomer(visitor)) {
        return false;
    }

    const int price = productPrices[productIndex];
    if (!(visitor >= price)) {
        return false;
    }

    visitor -= price;
    --stock[productIndex];
    return true;
}

bool GiftShop::purchase(Visitor& visitor, int index) {
    return purchaseProduct(visitor, index);
}
