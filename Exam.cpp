/**
 * @file Exam.cpp
 * @brief Exam sınıfının gerçeklemesi.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#include "Exam.h"
#include "Exceptions.h"

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw InvalidScoreException("Sinav asgari gecme notu (minScore) 0 ile 100 arasinda olmalidir.");
    }
}

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100.0;
}

double Exam::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}

bool Exam::isPassing(double score) const {
    return score >= minScore;
}

Assessment* Exam::clone() const {
    return new Exam(*this);
}

std::string Exam::getTypeName() const {
    return "Exam";
}
