#include <stdexcept>

#include "CommercialFacility.h"
#include "GiftShop.h"
#include "Visitor.h"

bool GiftShop::purchaseProduct(Visitor& visitor, int productIndex)
{
    if (!isAvailable(productIndex))
    {
        return false;
    }

    int price = productPrices[productIndex];
    if (visitor.getBalance() < price)
    {
        return false;
    }

    visitor += -price; // or visitor -= price; if you also added -=
    --stock[productIndex];
    return true;
}

GiftShop::GiftShop(const Park& park, const char* name) : CommercialFacility(park, name) {
    products = nullptr;
    productPrices = nullptr;
    int* stock = nullptr;
    int productCount = 0;
}

GiftShop::~GiftShop(){
    for (int i = 0; i < productCount; ++i)
    {
        delete[] products[i];
    }
    delete[] products;
    delete[] productPrices;
    delete[] stock;
}

void GiftShop::addProduct(const char* name, int price, int quantity){
    if (!name || price < 0 || quantity < 0)
    {
        throw std::invalid_argument("Invalid product name, price, or quantity");
    }

    char** newProducts = new char* [productCount + 1];
    int* newPrices = new int[productCount + 1];
    int* newStock = new int[productCount + 1];

    for (int i = 0; i < productCount; ++i)
    {
        newProducts[i] = products[i];
        newPrices[i] = productPrices[i];
        newStock[i] = stock[i];
    }

    newProducts[productCount] = new char[std::strlen(name) + 1];
    std::strcpy(newProducts[productCount], name);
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

bool GiftShop::hasCompleteCatalog() const
{
    if (productCount <= 0 || !products || !productPrices || !stock)
    {
        return false;
    }

    for (int i = 0; i < productCount; ++i)
    {
        if (!products[i] || products[i][0] == '\0' || productPrices[i] < 0 || stock[i] < 0)
        {
            return false;
        }
    }
    return true;
}

bool GiftShop::isAvailable(int index) const
{
    if (index < 0 || index >= productCount)
    {
        throw std::out_of_range("GiftShop product index out of range");
    }
    return products[index] != nullptr && productPrices[index] >= 0 && stock[index] > 0;
}

bool GiftShop::purchase(Visitor& visitor, int index)
{
    return purchaseProduct(visitor, index);
}
