#include <iostream>
using namespace std;

#include <string.h>

#include "Ride.h"

Ride::Ride(const char * name , int capacity , int queCap) : capacity(capacity ), waitingVisitors(nullptr),
waitingCount(0) , queueCapacity(queCap){
    strcpy(this->name , name);
}

void Ride :: setCapacity(int capacity){
    if (capacity >= 0)
        this->capacity = capacity;

}

void Ride :: queueSetCapacity(int cap){
    if (cap >= 0)
        this -> queueCapacity = cap;
}

Ride& Ride :: operator+=(Visitor& visitor){
    if(waitingCount == queueCapacity){}
    else{
    waitingVisitors[waitingCount++] = &visitor;
    visitor.setWaiting(true);
    return *this;
    }
        
}

const char* Ride::getName() const {
    return name;
}

int Ride::getCapacity() const {
    return capacity;
}

int Ride::getWaitingCount() const {
    return waitingCount;
}