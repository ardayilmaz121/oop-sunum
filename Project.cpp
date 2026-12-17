/**
 * @file Project.cpp
 * @brief Project sınıfının gerçeklemesi.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#include "Project.h"
#include "Exceptions.h"

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw InvalidScoreException("Proje ek puan siniri (bonusLimit) negatif olamaz.");
    }
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}

Assessment* Project::clone() const {
    return new Project(*this);
}

std::string Project::getTypeName() const {
    return "Project";
}
