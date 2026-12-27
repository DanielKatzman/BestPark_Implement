#include <iostream>
using namespace std;

#include <string.h>
#include "Visitor.h"
#include "CommercialFacility.h"
#include "Ride.h"
#include "Park.h"

Park::Park(const char* name){
	// Assign name
	parkName = new char[strlen(name) + 1];
	strcpy(parkName, name);

	// Reset Params Start of program

	//Visitors
	visitors = nullptr;
	visitorCount = 0;
	visitorCapacity = 0;

	//Rides
	rides = nullptr;
	rideCount = 0;
	rideCapacity = 0;

	//Facilities
	facilities = nullptr;
	facilityCount = 0;
	facilityCapacity = 0;
}

Park::~Park(){
	delete[] parkName;

	for (int i = 0; i < visitorCount; i++)
	{
		delete visitors[i];
	}
	visitorCount = 0;
	visitorCapacity = 0;

	delete[] visitors;

	for (int i = 0; i < rideCount; i++) {
		delete rides[i];
	}
	rideCount = 0;
	rideCapacity = 0;

	delete[] rides;

	for (int i = 0; i < facilityCount; i++) {
		delete facilities[i];
	}
	facilityCount = 0;
	facilityCapacity = 0;

	delete[] facilities;
}

bool Park::addVisitor(Visitor& visitor)
{
	if (visitorCount == visitorCapacity)
	{
		int newCapacity = (visitorCapacity == 0) ? 4 : visitorCapacity * 2;
		Visitor** newVisitors = new Visitor * [newCapacity];

		for (int i = 0; i < visitorCount; ++i)
		{
			newVisitors[i] = visitors[i];
		}

		delete[] visitors;
		visitors = newVisitors;
		visitorCapacity = newCapacity;
	}

	visitors[visitorCount++] = &visitor;
	return true;
}

//ToDo
bool Park::addRide(Ride& ride)
{
	return false;
}

//ToDo
bool Park::joinQueue(int visitorId, const char* rideName)
{
	return false;
}

bool Park::addFacility(CommercialFacility& facility)
{
	if (facilityCount == facilityCapacity)
	{
		int newCapacity = (facilityCapacity == 0) ? 4 : facilityCapacity * 2;
		CommercialFacility** newFacilities = new CommercialFacility * [newCapacity];

		for (int i = 0; i < facilityCount; ++i)
		{
			newFacilities[i] = facilities[i];
		}

		delete[] facilities;
		facilities = newFacilities;
		facilityCapacity = newCapacity;
	}

	facilities[facilityCount++] = &facility;
	return true;
}

bool Park::isRegistered(const Visitor& visitor) const
{
	for (int i = 0; i < visitorCount; ++i)
	{
		if (visitors[i] == &visitor)
		{
			return true;
		}
	}
	return false;
}

Visitor* Park::findVisitorById(int id)
{
	for (int i = 0; i < visitorCount; ++i)
	{
		if (visitors[i] != nullptr && visitors[i]->getId() == id)
		{
			return visitors[i];
		}
	}
	return nullptr;
}

const Visitor* Park::findVisitorById(int id) const
{
	for (int i = 0; i < visitorCount; ++i)
	{
		if (visitors[i] != nullptr && visitors[i]->getId() == id)
		{
			return visitors[i];
		}
	}
	return nullptr;
}

Ride* Park::findRideByName(const char* name)
{
	return nullptr;
}

const Ride* Park::findRideByName(const char* name) const
{
	return nullptr;
}

CommercialFacility* Park::findFacilityByName(const char* name)
{
	if (name == nullptr)
	{
		return nullptr;
	}

	for (int i = 0; i < facilityCount; ++i)
	{
		if (facilities[i] != nullptr && facilities[i]->getName() != nullptr &&
			std::strcmp(facilities[i]->getName(), name) == 0)
		{
			return facilities[i];
		}
	}
	return nullptr;
}

const CommercialFacility* Park::findFacilityByName(const char* name) const
{
	if (name == nullptr)
	{
		return nullptr;
	}

	for (int i = 0; i < facilityCount; ++i)
	{
		if (facilities[i] != nullptr && facilities[i]->getName() != nullptr &&
			std::strcmp(facilities[i]->getName(), name) == 0)
		{
			return facilities[i];
		}
	}
	return nullptr;
}

const Visitor& Park::getVisitor(int index) const
{
	return *visitors[index];
}

const Ride& Park::getRide(int index) const
{
	return *rides[index];
}

const CommercialFacility& Park::getFacility(int index) const
{
	return *facilities[index];
}
