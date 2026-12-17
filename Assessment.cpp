/**
 * @file Assessment.cpp
 * @brief Assessment soyut temel sınıfının gerçeklemesi.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#include "Assessment.h"
#include "Exceptions.h"

#include <iomanip>
#include <sstream>

Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    if (name.empty()) {
        throw CourseSystemException("Degerlendirme adi bos olamaz.");
    }
    if (weight <= 0.0 || weight > 100.0) {
        throw InvalidWeightException("Degerlendirme agirligi 0 ile 100 arasinda (0 haric) olmalidir.");
    }
}

Assessment::~Assessment() = default;

std::string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

void Assessment::validateScore(double score) const {
    double maxVal = getMaxScore();
    if (score < 0.0 || score > maxVal) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "Gecersiz not (" << score << "): '" << name
            << "' icin not 0.00 ile " << maxVal << " arasinda olmalidir.";
        throw InvalidScoreException(oss.str());
    }
}

bool Assessment::isPassing(double /*score*/) const {
    // Varsayılan olarak alt sınıf ek bir geçme barajı tanımlamadıkça geçerli sayılır.
    return true;
}
