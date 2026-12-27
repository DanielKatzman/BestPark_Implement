#ifndef BESTPARK_ADULT_RESTRICTION_H
#define BESTPARK_ADULT_RESTRICTION_H

#include "RideRestriction.h"
#include "Visitor.h"

class AdultRestriction : public RideRestriction {
private:
    int minHeightCm;

public:
    AdultRestriction(int minHeightCm);

    // Available to callers that need to display the height limit.
    inline int getMinHeightCm() const {
        return minHeightCm;
    }

    bool isSatisfiedBy(const Visitor& visitor) const override {
        return visitor.getHeightCm() >= minHeightCm;
    }

    Type getRestrictionType() const override {
        return Type::Adult;
    }
};

#endif
