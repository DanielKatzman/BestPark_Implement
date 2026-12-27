#pragma once
#include "RideRestriction.h"

class WaterRestriction : public RideRestriction
{
public:
    bool isSatisfiedBy(const Visitor& visitor) const override;

    inline Type getRestrictionType() const override {
        return Type::Water;
    }
};
