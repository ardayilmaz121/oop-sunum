/**
 * @file PassFailGrading.cpp
 * @brief PassFailGrading sınıfının gerçeklemesi.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#include "PassFailGrading.h"

#include <cmath>

std::string PassFailGrading::letterFor(double average, bool passed) const {
    if (!passed) {
        return "YZ";
    }

    double rounded = std::round(average * 100.0) / 100.0;
    return (rounded >= 60.0) ? "YT" : "YZ";
}

std::string PassFailGrading::getName() const {
    return "PassFailGrading";
}
