#include "Visitor.h"

#include <ostream>
#include <stdexcept>
#include <string.h>

const int MAX_INT_VALUE = 2147483647;

int Visitor::nextId = 1;

Visitor::Visitor(const char* name, int age, int heightCm, bool canSwim, int balance)
    : id(nextId) {

    if (!name || name[0] == '\0' || age < 0 || heightCm <= 0 || balance < 0) {
        throw std::invalid_argument("Invalid visitor name, age, height, or balance");
    }
    if (nextId == 0) {
        throw std::overflow_error("No visitor IDs remaining");
    }

    this->name = new char[strlen(name) + 1];
    strcpy(this->name, name);

    this->age = age;
    this->heightCm = heightCm;
    this->balance = balance;
    this->canSwim = canSwim;
    inQueue = false;

    // Zero marks that all positive IDs have been used.
    nextId = (id == MAX_INT_VALUE) ? 0 : id + 1;
}

Visitor::~Visitor() {
    delete[] name;
}

Visitor& Visitor::operator+=(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Deposit must be nonnegative");
    }
    if (amount > MAX_INT_VALUE - balance) {
        throw std::overflow_error("Visitor balance would overflow");
    }
    balance += amount;
    return *this;
}

Visitor& Visitor::operator-=(int amount) {
    if (amount < 0 || amount > balance) {
        throw std::invalid_argument("Withdrawal must be between zero and the current balance");
    }
    balance -= amount;
    return *this;
}

bool Visitor::operator>=(int amount) const {
    if (amount < 0) {
        throw std::invalid_argument("Amount must be nonnegative");
    }
    return balance >= amount;
}

bool Visitor::operator==(const Visitor& other) const {
    return id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Visitor& visitor) {
    os << "Visitor #" << visitor.getId()
        << " (" << visitor.getName() << ")"
        << ", age: " << visitor.getAge()
        << ", height: " << visitor.getHeightCm() << " cm"
        << ", balance: " << visitor.getBalance()
        << ", canSwim: " << (visitor.getCanSwim() ? "yes" : "no")
        << ", inQueue: " << (visitor.isInQueue() ? "yes" : "no");
    return os;
}
