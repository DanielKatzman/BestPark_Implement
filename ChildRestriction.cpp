#include "ChildRestriction.h"
#include "Visitor.h"
#include <stdexcept>

ChildRestriction::ChildRestriction(int maxAge){
    if (maxAge <= 0)
    {
        throw std::invalid_argument("Max age must be positive");
    }

    this->maxAge = maxAge;
}

//toDo
bool ChildRestriction::isSatisfiedBy(const Visitor& visitor) const
{
    return true;
}