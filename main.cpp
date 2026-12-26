#include <iostream>
#include <climits>
#include <stdexcept>
#include "Park.h"
#include "Visitor.h"
#include "Ride.h"
#include "RideRestriction.h"
#include "AdultRestriction.h"
#include "ChildRestriction.h"
#include "WaterRestriction.h"
#include "CommercialFacility.h"
#include "Restaurant.h"
#include "GiftShop.h"
#include "CafeShop.h"

using namespace std;

const int LINE_SIZE = 128;

void finishNumber();
void addVisitor(Park& park);
void attachRule(Ride& ride, RideRestriction* rule);
void selectRestrictions(Ride& ride);
void addRide(Park& park);
void fillMenu(Restaurant& restaurant);
void fillProducts(GiftShop& shop);
void addFacility(Park& park);
Visitor* selectVisitor(Park& park);
Ride* selectRide(Park& park);
void operateRide(Park& park);
void joinQueue(Park& park);
void compareRides(const Park& park);
void purchase(Park& park);
void showQueue(const Ride& ride);
void displayPark(const Park& park);

int main()
{
    try
    {
        cin.exceptions(ios::failbit | ios::badbit);
        Park park("Best Park");
        while (true)
        {
            try
            {
                cout << "\nBest Park options:\n"
                    "[1] Add a visitor\n[2] Add a ride\n[3] Add a commercial facility\n"
                    "[4] Operate a ride\n[5] Join a ride's queue\n[6] Compare two queues\n"
                    "[7] Make a purchase\n[8] Display park information\n[0] Exit\n";
                int choice;
                cout << "Choice: ";
                cin >> choice;
                finishNumber();
                switch (choice)
                {
                case 0: return 0;
                case 1: addVisitor(park); break;
                case 2: addRide(park); break;
                case 3: addFacility(park); break;
                case 4: operateRide(park); break;
                case 5: joinQueue(park); break;
                case 6: compareRides(park); break;
                case 7: purchase(park); break;
                case 8: displayPark(park); break;
                default: cout << "Choose an option from 0 to 8.\n";
                }
            }
            catch (const ios_base::failure&)
            {
                if (cin.bad())
                    throw;
                if (cin.eof())
                    return 0;
                cin.clear();
                cin.ignore(INT_MAX, '\n');
                cout << "Invalid input. Use one number per line and names under 128 characters.\n";
            }
            catch (const exception& error)
            {
                cerr << "Error: " << error.what() << '\n';
            }
            catch (...)
            {
                cerr << "Unable to complete this action.\n";
            }
        }
    }
    catch (const exception& error)
    {
        cerr << error.what() << '\n';
    }
    catch (...)
    {
        cerr << "Unexpected park error.\n";
    }
    return 1;
}

// Consume the newline before getline and reject extra text such as 12abc.
void finishNumber()
{
    while (!cin.eof())
    {
        int ch = cin.peek();
        if (cin.eof())
            return;
        cin.get();
        if (ch == '\n')
            return;
        if (ch != ' ' && ch != '\t' && ch != '\r')
            throw ios_base::failure("Extra characters after a number");
    }
}

void addVisitor(Park& park)
{
    int age, balance;
    char name[LINE_SIZE];
    int height;
    bool swims;

    cout << "Name: ";
    cin.getline(name, LINE_SIZE);
    cout << "Age: ";
    cin >> age;
    finishNumber();
    cout << "Height (cm): ";
    cin >> height;
    finishNumber();
    cout << "Can swim? (1 yes, 0 no): ";
    cin >> swims;
    finishNumber();
    cout << "Starting balance (agorot): ";
    cin >> balance;
    finishNumber();

    Visitor* visitor = new Visitor(name, age, height, swims, balance);
    bool added;
    try
    {
        added = park.addVisitor(*visitor);
    }
    catch (...)
    {
        delete visitor;
        throw;
    }
    if (added)
        cout << "Visitor registered. Visitor ID: " << visitor->getId() << '\n';
    else
    {
        delete visitor;
        cout << "Visitor registration rejected.\n";
    }
}

// Only a successful insertion transfers ownership to the ride.
void attachRule(Ride& ride, RideRestriction* rule)
{
    try
    {
        if (!ride.addRestriction(*rule))
            throw invalid_argument("Could not add this restriction.");
    }
    catch (...)
    {
        delete rule;
        throw;
    }
}

void selectRestrictions(Ride& ride)
{
    bool heightRule, ageRule, waterRule;
    cout << "Require a minimum height? (1 yes, 0 no): ";
    cin >> heightRule;
    finishNumber();
    if (heightRule)
    {
        int height;
        cout << "Minimum height (cm): ";
        cin >> height;
        finishNumber();
        attachRule(ride, new AdultRestriction(height));
    }

    cout << "Set a maximum age? (1 yes, 0 no): ";
    cin >> ageRule;
    finishNumber();
    if (ageRule)
    {
        int age;
        cout << "Maximum age: ";
        cin >> age;
        finishNumber();
        attachRule(ride, new ChildRestriction(age));
    }

    cout << "Require swimming? (1 yes, 0 no): ";
    cin >> waterRule;
    finishNumber();
    if (waterRule)
        attachRule(ride, new WaterRestriction());
}

void addRide(Park& park)
{
    char name[LINE_SIZE];
    int capacity;
    cout << "New ride name: ";
    cin.getline(name, LINE_SIZE);
    cout << "Seats per cycle: ";
    cin >> capacity;
    finishNumber();

    Ride* ride = new Ride(name, capacity);
    bool added;
    try
    {
        selectRestrictions(*ride);
        added = park.addRide(*ride);
    }
    catch (...)
    {
        delete ride;
        throw;
    }
    if (!added)
        delete ride;
    cout << (added ? "Ride added.\n" : "Ride rejected.\n");
}

void fillMenu(Restaurant& restaurant)
{
    int count, price;
    char name[LINE_SIZE];
    cout << "Number of food items: ";
    cin >> count;
    finishNumber();
    if (count < 1)
        throw invalid_argument("Enter at least one food item.");

    for (int i = 0; i < count; ++i)
    {
        cout << "Food name: ";
        cin.getline(name, LINE_SIZE);
        cout << "Price (agorot): ";
        cin >> price;
        finishNumber();
        restaurant.addMenuItem(name, price);
    }
}

void fillProducts(GiftShop& shop)
{
    int count, price, stock;
    char name[LINE_SIZE];
    cout << "Number of products: ";
    cin >> count;
    finishNumber();
    if (count < 1)
        throw invalid_argument("Enter at least one product.");

    for (int i = 0; i < count; ++i)
    {
        cout << "Product name: ";
        cin.getline(name, LINE_SIZE);
        cout << "Price (agorot): ";
        cin >> price;
        finishNumber();
        cout << "Stock: ";
        cin >> stock;
        finishNumber();
        shop.addProduct(name, price, stock);
    }
}

void addFacility(Park& park)
{
    char name[LINE_SIZE];
    int type;
    cout << "New facility name: ";
    cin.getline(name, LINE_SIZE);
    cout << "1 Restaurant, 2 GiftShop, 3 CafeShop: ";
    cin >> type;
    finishNumber();

    CommercialFacility* facility = nullptr;
    bool added;
    try
    {
        if (type == 1)
        {
            Restaurant* restaurant = new Restaurant(park, name);
            facility = restaurant;
            fillMenu(*restaurant);
        }
        else if (type == 2)
        {
            GiftShop* shop = new GiftShop(park, name);
            facility = shop;
            fillProducts(*shop);
        }
        else if (type == 3)
        {
            CafeShop* cafe = new CafeShop(park, name);
            facility = cafe;
            fillMenu(*cafe);
            fillProducts(*cafe);
        }
        else
            throw invalid_argument("Invalid facility type.");
        added = park.addFacility(*facility);
    }
    catch (...)
    {
        delete facility;
        throw;
    }
    if (!added)
        delete facility;
    cout << (added ? "Facility added.\n" : "Facility rejected.\n");
}

Visitor* selectVisitor(Park& park)
{
    int id;
    cout << "Visitor ID: ";
    cin >> id;
    finishNumber();
    Visitor* visitor = park.findVisitorById(id);
    if (!visitor)
        cout << "Unknown visitor.\n";
    return visitor;
}

Ride* selectRide(Park& park)
{
    char name[LINE_SIZE];
    cout << "Ride name: ";
    cin.getline(name, LINE_SIZE);
    Ride* ride = park.findRideByName(name);
    if (!ride)
        cout << "Unknown ride.\n";
    return ride;
}

void operateRide(Park& park)
{
    Ride* ride = selectRide(park);
    if (ride)
    {
        int boarded = ride->operateRide();
        cout << "Boarded: " << boarded << ", still waiting: " << ride->getWaitingCount() << '\n';
    }
}

void joinQueue(Park& park)
{
    Visitor* visitor = selectVisitor(park);
    if (!visitor)
        return;
    Ride* ride = selectRide(park);
    if (!ride)
        return;
    if (park.joinQueue(visitor->getId(), ride->getName()))
        cout << "Joined " << ride->getName() << ".\n";
    else if (visitor->isInQueue())
        cout << "Already waiting for a ride.\n";
    else
        cout << "Visitor does not meet the ride restrictions.\n";
}

void compareRides(const Park& park)
{
    char name[LINE_SIZE];
    cout << "First ride: ";
    cin.getline(name, LINE_SIZE);
    const Ride* first = park.findRideByName(name);
    cout << "Second ride: ";
    cin.getline(name, LINE_SIZE);
    const Ride* second = park.findRideByName(name);
    if (!first || !second)
        cout << "Unknown ride.\n";
    else if (first == second)
        cout << "Choose two different rides.\n";
    else if (*first < *second)
        cout << first->getName() << " has the shorter queue.\n";
    else if (*second < *first)
        cout << second->getName() << " has the shorter queue.\n";
    else
        cout << "Both queues have " << first->getWaitingCount() << " waiting.\n";
}

void purchase(Park& park)
{
    Visitor* visitor = selectVisitor(park);
    if (!visitor)
        return;
    char name[LINE_SIZE];
    cout << "Facility name: ";
    cin.getline(name, LINE_SIZE);
    CommercialFacility* facility = park.findFacilityByName(name);
    if (!facility)
    {
        cout << "Unknown facility.\n";
        return;
    }
    cout << *facility;
    int item;
    cout << "Item number (0 cancels): ";
    cin >> item;
    finishNumber();
    if (item == 0)
        return;
    if (item < 1 || item > facility->getItemCount())
        throw invalid_argument("Invalid item number.");
    --item;
    if (!facility->isAvailable(item))
    {
        cout << "Sold out.\n";
        return;
    }
    int price = facility->getItemPrice(item);
    while (!(*visitor >= price))
    {
        cout << "Short by " << price - visitor->getBalance() << " agorot.\n";
        int amount;
        cout << "Top up in agorot (0 cancels): ";
        cin >> amount;
        finishNumber();
        if (!amount)
        {
            cout << "Cancelled. Balance: " << visitor->getBalance() << " agorot.\n";
            return;
        }
        *visitor += amount;
    }
    bool paid = facility->purchase(*visitor, item);
    cout << (paid ? "Purchased. " : "Purchase failed. ")
        << "Balance: " << visitor->getBalance() << " agorot.\n";
}

void showQueue(const Ride& ride)
{
    cout << ride.getName() << " - waiting: " << ride.getWaitingCount() << '\n';
    for (int i = 0; i < ride.getWaitingCount(); ++i)
    {
        const Visitor& visitor = ride.getWaitingVisitor(i);
        cout << i + 1 << ". " << visitor.getName() << " (ID " << visitor.getId() << ")\n";
    }
}

void displayPark(const Park& park)
{
    while (true)
    {
        cout << '\n' << park.getName() << " | 1 Visitors (" << park.getVisitorCount()
            << "), 2 Rides (" << park.getRideCount() << "), 3 Queues, 4 Facilities ("
            << park.getFacilityCount() << "), 0 Back\n";
        int choice;
        cout << "View: ";
        cin >> choice;
        finishNumber();
        if (choice < 0 || choice > 4)
            throw invalid_argument("Invalid view.");
        if (!choice)
            return;
        if (choice == 1)
            for (int i = 0; i < park.getVisitorCount(); ++i)
                cout << park.getVisitor(i) << '\n';
        else if (choice == 4)
            for (int i = 0; i < park.getFacilityCount(); ++i)
                cout << park.getFacility(i);
        else
            for (int i = 0; i < park.getRideCount(); ++i)
            {
                if (choice == 2)
                    cout << park.getRide(i) << '\n';
                else
                    showQueue(park.getRide(i));
            }
    }
}
