#include "WaterRestriction.h"

#include "Visitor.h"

bool WaterRestriction::isSatisfiedBy(const Visitor& visitor) const {
    return visitor.getCanSwim();
}
