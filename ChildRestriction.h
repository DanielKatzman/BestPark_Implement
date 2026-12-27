#pragma once
#include "RideRestriction.h"

class ChildRestriction : public RideRestriction
{
private:
    int maxAge;

public:
    ChildRestriction(int maxAge);

    inline int getMaxAge() const {
        return maxAge;
    }

    bool isSatisfiedBy(const Visitor& visitor) const override;
    
    inline Type getRestrictionType() const override{
        return Type::Child;
    }
};
