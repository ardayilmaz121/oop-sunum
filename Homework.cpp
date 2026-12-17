/**
 * @file Homework.cpp
 * @brief Homework sınıfının gerçeklemesi.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#include "Homework.h"
#include "Exceptions.h"

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0.0) {
        throw InvalidScoreException("Odev en yuksek notu (maxScore) 0'dan buyuk olmalidir.");
    }
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / maxScore;
}

Assessment* Homework::clone() const {
    return new Homework(*this);
}

std::string Homework::getTypeName() const {
    return "Homework";
}
