#include "Summator.h"

long long Summator::transform(int i) const {
    return i; // Тождественное преобразование
}

long long Summator::sum(int N) const {
    long long total = 0;
    for (int i = 1; i <= N; ++i) {
        total += transform(i);
    }
    return total;
}