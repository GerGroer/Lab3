#pragma once
#include "Summator.h"

class CubeSummator : public Summator {
public:
    long long transform(int i) const override;
};
