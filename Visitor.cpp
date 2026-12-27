#include <string.h>
#include <ostream>

#include "Visitor.h"

int Visitor::nextId = 0; // Important to understand before the presentation!

Visitor::Visitor(const char* name, int age, int heightCm, bool canSwim, int balance) : age(age), heightCm(heightCm), canSwim(canSwim), balance(balance), id(++nextId){
	this->name = new char[strlen(name) + 1];
	strcpy(this->name, name);
}

Visitor::~Visitor(){
	delete[] name;
	
	age = 0;
	heightCm = 0;
	balance = 0;
	canSwim = false;
	inQueue = false;
}

Visitor& Visitor::operator+=(int amount)
{
	this->balance += amount;
	return *this;
}

Visitor& Visitor::operator-=(int amount)
{
	this->balance -= amount;
	return *this;
}

bool Visitor::operator>=(int amount) const
{
	return this->balance >= amount;
}

std::ostream& operator<<(std::ostream& os, const Visitor& visitor)
{
	os << "Visitor #" << visitor.getId()
		<< " (" << (visitor.getName() ? visitor.getName() : "") << ")"
		<< ", age: " << visitor.getAge()
		<< ", height: " << visitor.getHeightCm() << " cm"
		<< ", balance: " << visitor.getBalance()
		<< ", canSwim: " << (visitor.getCanSwim() ? "yes" : "no")
		<< ", inQueue: " << (visitor.isInQueue() ? "yes" : "no");
	return os;
}
