#pragma once
#include "Summator.h"

class SquareSummator : public Summator {
public:
    long long transform(int i) const override;
};