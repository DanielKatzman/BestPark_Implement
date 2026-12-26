#pragma once
#include "RideRestriction.h"

class AdultRestriction : public RideRestriction
{
private:
    int minHeightCm;

public:
    AdultRestriction(int minHeightCm);

    int getMinHeightCm() const;

    bool isSatisfiedBy(const Visitor& visitor) const override;
    Type getRestrictionType() const override;
};