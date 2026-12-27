#include "Visitor.h"

#include <climits>
#include <cstring>
#include <ostream>
#include <stdexcept>

int Visitor::nextId = 0;

Visitor::Visitor(const char* name, int age, int heightCm, bool canSwim, int balance)
    : id(nextId == INT_MAX ? throw std::overflow_error("No visitor IDs remaining") : nextId + 1),
      age(age), heightCm(heightCm), balance(balance), canSwim(canSwim) {
    if (!name || name[0] == '\0' || age < 0 || heightCm <= 0 || balance < 0) {
        throw std::invalid_argument("Invalid visitor name, age, height, or balance");
    }

    const std::size_t length = std::strlen(name) + 1;
    this->name = new char[length];
    std::memcpy(this->name, name, length);
    nextId = id;
}

Visitor::~Visitor() {
    delete[] name;
}

Visitor& Visitor::operator+=(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Deposit must be nonnegative");
    }
    if (amount > INT_MAX - balance) {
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
