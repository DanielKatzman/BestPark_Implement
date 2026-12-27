#ifndef BESTPARK_WATER_RESTRICTION_H
#define BESTPARK_WATER_RESTRICTION_H

#include "RideRestriction.h"

class WaterRestriction : public RideRestriction {
public:
    bool isSatisfiedBy(const Visitor& visitor) const override;

    inline Type getRestrictionType() const override {
        return Type::Water;
    }
};

#endif
