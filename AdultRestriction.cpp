#include "AdultRestriction.h"
#include "Visitor.h"
#include <stdexcept>

AdultRestriction::AdultRestriction(int minHeightCm){
    if (minHeightCm <= 0)
    {
        throw std::invalid_argument("Minimum height must be positive");
    }

    this->minHeightCm = minHeightCm;
}