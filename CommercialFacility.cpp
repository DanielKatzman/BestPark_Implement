#include "CommercialFacility.h"

CommercialFacility::CommercialFacility(const Park& park, const char* name) : park(park){
	this->name = new char[strlen(name) + 1];
	strcpy(this->name, name);
}

const char* CommercialFacility::getName() const
{
	return name;
}

const Park& CommercialFacility::getPark() const
{
	return park;
}
