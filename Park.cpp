#include <iostream>
using namespace std;

#include <string.h>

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

//ToDo
bool Park::addVisitor(Visitor& visitor)
{
	return false;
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

//ToDo
bool Park::addFacility(CommercialFacility& facility)
{
	return false;
}

//ToDo
bool Park::isRegistered(const Visitor& visitor) const
{
	return false;
}

//ToDo
Visitor* Park::findVisitorById(int id)
{
	return nullptr;
}

//ToDo
const Visitor* Park::findVisitorById(int id) const
{
	return nullptr;
}

//ToDo
Ride* Park::findRideByName(const char* name)
{
	return nullptr;
}

//ToDo
const Ride* Park::findRideByName(const char* name) const
{
	return nullptr;
}

//ToDo
CommercialFacility* Park::findFacilityByName(const char* name)
{
	return nullptr;
}

//ToDo
const CommercialFacility* Park::findFacilityByName(const char* name) const
{
	return nullptr;
}

const Visitor& Park::getVisitor(int index) const
{
	// TODO: insert return statement here
}

const Ride& Park::getRide(int index) const
{
	// TODO: insert return statement here
}

const CommercialFacility& Park::getFacility(int index) const
{
	// TODO: insert return statement here
}
