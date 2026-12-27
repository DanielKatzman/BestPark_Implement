#include "Restaurant.h"
#include "Visitor.h"
#include <stdexcept>

Restaurant::Restaurant(const Park& park, const char* name) : CommercialFacility(park,name){
	menuItems = nullptr;
	menuPrices = nullptr;
	menuSize = 0;
}

Restaurant::~Restaurant(){
	for (int i = 0; i < menuSize; i++)
	{
		delete menuItems[i];
	}

	delete[] menuItems;
	delete[] menuPrices;
}

void Restaurant::addMenuItem(const char* name, int price){
    if (!name || price < 0) {
        throw std::invalid_argument("Invalid menu item name or price");
    }
    
    char** newItems = new char* [menuSize + 1];
    int* newPrices = new int[menuSize + 1];

    for (int i = 0; i < menuSize; ++i)
    {
        newItems[i] = menuItems[i];
        newPrices[i] = menuPrices[i];
    }

    newItems[menuSize] = new char[std::strlen(name) + 1];
    std::strcpy(newItems[menuSize], name);
    newPrices[menuSize] = price;

    delete[] menuItems;
    delete[] menuPrices;

    menuItems = newItems;
    menuPrices = newPrices;
    ++menuSize;
}

bool Restaurant::hasCompleteCatalog() const
{
    if (menuSize <= 0 || !menuItems || !menuPrices)
    {
        return false;
    }

    for (int i = 0; i < menuSize; ++i)
    {
        if (!menuItems[i] || menuItems[i][0] == '\0' || menuPrices[i] < 0)
        {
            return false;
        }
    }
    return true;
}

// ------------------------ getters ------------------------
const char* Restaurant::getFacilityType() const
{
    return "Restaurant";
}

int Restaurant::getItemCount() const
{
    return menuSize;
}

const char* Restaurant::getItemName(int index) const
{
    if (index < 0 || index >= menuSize)
    {
        throw std::out_of_range("Restaurant menu index out of range");
    }
    return menuItems[index];
}

int Restaurant::getItemPrice(int index) const
{
    if (index < 0 || index >= menuSize)
    {
        throw std::out_of_range("Restaurant menu index out of range");
    }
    return menuPrices[index];
}

// ------------------------ public functions ------------------------
bool Restaurant::isAvailable(int index) const
{
    if (index < 0 || index >= menuSize)
    {
        throw std::out_of_range("Restaurant menu index out of range");
    }
    return menuItems[index] != nullptr;
}

bool Restaurant::purchaseFood(Visitor& visitor, int foodIndex)
{
    if (!isAvailable(foodIndex))
    {
        return false;
    }

    int price = menuPrices[foodIndex];
    if (visitor.getBalance() < price)
    {
        return false;
    }

    visitor -= price;
    return true;
}

bool Restaurant::purchase(Visitor& visitor, int index)
{
    return purchaseFood(visitor, index);
}