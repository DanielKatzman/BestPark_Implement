#pragma once
#include "RideRestriction.h"

class AdultRestriction : public RideRestriction
{
private:
    int minHeightCm;

public:
    AdultRestriction(int minHeightCm);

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