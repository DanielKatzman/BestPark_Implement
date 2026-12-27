#ifndef BESTPARK_CHILD_RESTRICTION_H
#define BESTPARK_CHILD_RESTRICTION_H

#include "RideRestriction.h"

class ChildRestriction : public RideRestriction {
private:
    int maxAge;

public:
    ChildRestriction(int maxAge);

    // Available to callers that need to display the age limit.
    inline int getMaxAge() const {
        return maxAge;
    }

    bool isSatisfiedBy(const Visitor& visitor) const override;

    inline Type getRestrictionType() const override {
        return Type::Child;
    }
};

#endif
