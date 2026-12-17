/**
 * @file Enrollment.cpp
 * @brief Enrollment sınıfının gerçeklemesi.
 * @author Taha Berk AKCAN
 * @date 17.12.2026
 */

#include "Enrollment.h"
#include "Exceptions.h"

#include <algorithm>

Enrollment::Enrollment(Student* student, std::size_t assessmentCount)
    : student(student),
      scores(assessmentCount, 0.0),
      average(0.0),
      letterGrade("") {
    if (student == nullptr) {
        throw EnrollmentException("Gecersiz ogrenci: nullptr ile ders kaydi olusturulamaz.");
    }
}

Student* Enrollment::getStudent() const {
    return student;
}

const std::vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getScore(std::size_t index) const {
    if (index >= scores.size()) {
        return 0.0; // Girilmemiş not 0 sayılır
    }
    return scores[index];
}

double Enrollment::getAverage() const {
    return average;
}

std::string Enrollment::getLetterGrade() const {
    return letterGrade;
}

void Enrollment::resizeScores(std::size_t count) {
    scores.resize(count, 0.0);
}

void Enrollment::setScore(std::size_t index, double score) {
    if (index >= scores.size()) {
        throw InvalidScoreException("Gecersiz degerlendirme indeksi.");
    }
    scores[index] = score;
}

double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) {
    double total = 0.0;
    for (std::size_t i = 0; i < assessments.size(); ++i) {
        double score = (i < scores.size()) ? scores[i] : 0.0;
        total += assessments[i]->contribution(score);
    }

    // Ortalama 100'ü geçerse 100 alınır (proje bonus puanı nedeniyle aşım olabilir)
    average = std::min(100.0, total);
    return average;
}

void Enrollment::setLetterGrade(const std::string& g) {
    letterGrade = g;
}
