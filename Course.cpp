/**
 * @file Course.cpp
 * @brief Course sınıfının iş kuralları, durum geçişleri ve çıktı biçimlendirmesi gerçeklemesi.
 * @author Taha Berk AKCAN
 * @date 17.12.2026
 */

#include "Course.h"
#include "Exceptions.h"
#include "Instructor.h"
#include "Student.h"

#include <cmath>
#include <iomanip>
#include <iostream>

namespace {
constexpr double WEIGHT_EPS = 1e-9;
}

void Course::clearAssessments() {
    for (Assessment* a : assessments) {
        delete a;
    }
    assessments.clear();
}

Course::Course(int courseID,
               const std::string& name,
               int credits,
               int capacity,
               Instructor* instructor,
               GradingPolicy* policy)
    : courseID(courseID),
      name(name),
      credits(credits),
      capacity(capacity),
      status(CourseStatus::Open),
      instructor(instructor),
      assessments(),
      enrollments(),
      policy(policy) {
    if (name.empty()) {
        throw CourseSystemException("Ders adi bos olamaz.");
    }
    if (credits <= 0) {
        throw CourseSystemException("Ders kredisi 0'dan buyuk olmalidir.");
    }
    if (capacity <= 0) {
        throw CourseSystemException("Ders kapasitesi 0'dan buyuk olmalidir.");
    }
    if (instructor == nullptr) {
        throw CourseSystemException("Dersin bir ogretim elemani olmalidir.");
    }
    if (policy == nullptr) {
        throw CourseSystemException("Dersin bir notlandirma politikasi olmalidir.");
    }
}

Course::Course(const Course& other)
    : courseID(other.courseID),
      name(other.name),
      credits(other.credits),
      capacity(other.capacity),
      status(other.status),
      instructor(other.instructor),
      assessments(),
      enrollments(other.enrollments),
      policy(other.policy) {
    assessments.reserve(other.assessments.size());
    for (const Assessment* a : other.assessments) {
        assessments.push_back(a->clone());
    }
}

Course& Course::operator=(const Course& other) {
    if (this != &other) {
        // Exception safety: önce klonları oluştur, sonra mevcut veriyi değiştir
        std::vector<Assessment*> cloned;
        cloned.reserve(other.assessments.size());
        try {
            for (const Assessment* a : other.assessments) {
                cloned.push_back(a->clone());
            }
        } catch (...) {
            for (Assessment* a : cloned) {
                delete a;
            }
            throw;
        }

        clearAssessments();
        courseID = other.courseID;
        name = other.name;
        credits = other.credits;
        capacity = other.capacity;
        status = other.status;
        instructor = other.instructor;
        assessments = std::move(cloned);
        enrollments = other.enrollments;
        policy = other.policy;
    }
    return *this;
}

Course::Course(Course&& other) noexcept
    : courseID(other.courseID),
      name(std::move(other.name)),
      credits(other.credits),
      capacity(other.capacity),
      status(other.status),
      instructor(other.instructor),
      assessments(std::move(other.assessments)),
      enrollments(std::move(other.enrollments)),
      policy(other.policy) {
    other.assessments.clear();
}

Course& Course::operator=(Course&& other) noexcept {
    if (this != &other) {
        clearAssessments();
        courseID = other.courseID;
        name = std::move(other.name);
        credits = other.credits;
        capacity = other.capacity;
        status = other.status;
        instructor = other.instructor;
        assessments = std::move(other.assessments);
        enrollments = std::move(other.enrollments);
        policy = other.policy;
        other.assessments.clear();
    }
    return *this;
}

Course::~Course() {
    clearAssessments();
}

int Course::getID() const {
    return courseID;
}

std::string Course::getName() const {
    return name;
}

int Course::getCredits() const {
    return credits;
}

int Course::getCapacity() const {
    return capacity;
}

CourseStatus Course::getStatus() const {
    return status;
}

Instructor* Course::getInstructor() const {
    return instructor;
}

const std::vector<Assessment*>& Course::getAssessments() const {
    return assessments;
}

const std::vector<Enrollment>& Course::getEnrollments() const {
    return enrollments;
}

GradingPolicy* Course::getPolicy() const {
    return policy;
}

double Course::getTotalWeight() const {
    double total = 0.0;
    for (const Assessment* a : assessments) {
        total += a->getWeight();
    }
    return total;
}

bool Course::isEnrolled(int studentID) const {
    return findEnrollment(studentID) != nullptr;
}

const Enrollment* Course::findEnrollment(int studentID) const {
    for (const Enrollment& e : enrollments) {
        if (e.getStudent()->getID() == studentID) {
            return &e;
        }
    }
    return nullptr;
}

void Course::addAssessment(Assessment* a) {
    if (a == nullptr) {
        throw CourseSystemException("Gecersiz degerlendirme: nullptr eklenemez.");
    }
    if (status != CourseStatus::Open) {
        throw InvalidCourseStateException(
            "Degerlendirme yalnizca ders 'Acik' (Open) durumundayken eklenebilir.");
    }

    double newTotal = getTotalWeight() + a->getWeight();
    if (newTotal > 100.0 + WEIGHT_EPS) {
        throw InvalidWeightException(
            "Toplam agirlik 100'u asamaz. Degerlendirme eklenemedi.");
    }

    assessments.push_back(a);
    // Mevcut öğrenci kayıtlarının not vektörlerini yeni boyuta eşitle
    for (Enrollment& e : enrollments) {
        e.resizeScores(assessments.size());
    }
}

void Course::setPolicy(GradingPolicy* p) {
    if (p == nullptr) {
        throw CourseSystemException("Gecersiz notlandirma politikasi: nullptr atanamaz.");
    }
    if (status != CourseStatus::Open) {
        throw InvalidCourseStateException(
            "Notlandirma politikasi yalnizca ders 'Acik' (Open) durumundayken degistirilebilir.");
    }
    policy = p;
}

void Course::enroll(Student* s) {
    if (s == nullptr) {
        throw EnrollmentException("Gecersiz ogrenci: nullptr derse kaydedilemez.");
    }
    if (status != CourseStatus::Open) {
        throw InvalidCourseStateException(
            "Derse kayit yalnizca ders 'Acik' (Open) durumundayken yapilabilir.");
    }
    if (isEnrolled(s->getID())) {
        throw EnrollmentException("Ogrenci bu derse zaten kayitli.");
    }
    if (static_cast<int>(enrollments.size()) >= capacity) {
        throw EnrollmentException("Ders kapasitesi dolu. Kayit yapilamadi.");
    }

    enrollments.emplace_back(s, assessments.size());
}

void Course::drop(int studentID) {
    if (status != CourseStatus::Open) {
        throw InvalidCourseStateException(
            "Ders birakma yalnizca ders 'Acik' (Open) durumundayken yapilabilir.");
    }

    for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
        if (it->getStudent()->getID() == studentID) {
            enrollments.erase(it);
            return;
        }
    }
    throw NotFoundException("Ogrenci bu derste kayitli degil.");
}

void Course::startGrading() {
    if (status != CourseStatus::Open) {
        throw InvalidCourseStateException(
            "Not girisi yalnizca 'Acik' (Open) durumundaki derslerde baslatilabilir.");
    }
    if (policy == nullptr) {
        throw CourseSystemException("Notlandirma politikasi belirlenmeden not girisi baslatilamaz.");
    }

    double total = getTotalWeight();
    if (std::fabs(total - 100.0) > WEIGHT_EPS) {
        throw InvalidWeightException(
            "Not girisini baslatmak icin degerlendirmelerin toplam agirligi tam 100 olmalidir.");
    }

    // Tüm öğrencilerin not vektörlerini değerlendirme sayısıyla eşitle (girilmeyenler 0.0)
    for (Enrollment& e : enrollments) {
        e.resizeScores(assessments.size());
    }
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, std::size_t index, double score) {
    if (status != CourseStatus::Grading) {
        throw InvalidCourseStateException(
            "Not girisi yalnizca ders 'Not Girisi' (Grading) durumundayken yapilabilir.");
    }
    if (index >= assessments.size()) {
        throw InvalidScoreException("Gecersiz degerlendirme indeksi.");
    }

    // Önce notu doğrula; geçersizse hiçbir veri değişmez
    assessments[index]->validateScore(score);

    for (Enrollment& e : enrollments) {
        if (e.getStudent()->getID() == studentID) {
            e.setScore(index, score);
            return;
        }
    }
    throw NotFoundException("Belirtilen ogrenci bu derse kayitli degil.");
}

void Course::finalizeGrades() {
    if (status != CourseStatus::Grading) {
        throw InvalidCourseStateException(
            "Notlar yalnizca ders 'Not Girisi' (Grading) durumundayken kesinlestirilebilir.");
    }
    if (policy == nullptr) {
        throw CourseSystemException("Notlandirma politikasi olmadan notlar kesinlestirilemez.");
    }

    for (Enrollment& e : enrollments) {
        double avg = e.calculateAverage(assessments);

        // Tüm değerlendirmelerin isPassing() koşulunu denetle
        bool passed = true;
        for (std::size_t i = 0; i < assessments.size(); ++i) {
            if (!assessments[i]->isPassing(e.getScore(i))) {
                passed = false;
                break;
            }
        }

        double roundedAvg = std::round(avg * 100.0) / 100.0;
        e.setLetterGrade(policy->letterFor(roundedAvg, passed));
    }

    status = CourseStatus::Finalized;
}

void Course::printGradeList() const {
    std::cout << "\n" << courseID << " " << name
              << " (" << courseStatusToString(status) << ")\n";

    if (enrollments.empty()) {
        std::cout << "Bu derse kayitli ogrenci bulunmamaktadir.\n";
        return;
    }

    // Tablo başlığı
    std::cout << std::left
              << std::setw(8) << "No"
              << std::setw(22) << "Ad Soyad";
    for (const Assessment* a : assessments) {
        std::cout << std::right << std::setw(12) << a->getName();
    }
    std::cout << std::right << std::setw(12) << "Ortalama"
              << std::setw(8) << "Harf" << "\n";

    // Ayırıcı çizgi
    std::size_t lineLen = 30 + assessments.size() * 12 + 20;
    std::cout << std::string(lineLen, '-') << "\n";

    // Öğrenci satırları
    std::cout << std::fixed << std::setprecision(2);
    for (const Enrollment& e : enrollments) {
        std::cout << std::left
                  << std::setw(8) << e.getStudent()->getID()
                  << std::setw(22) << e.getStudent()->getName();

        for (std::size_t i = 0; i < assessments.size(); ++i) {
            std::cout << std::right << std::setw(12) << e.getScore(i);
        }

        if (status == CourseStatus::Finalized) {
            std::cout << std::right << std::setw(12) << e.getAverage()
                      << std::setw(8) << e.getLetterGrade();
        } else {
            std::cout << std::right << std::setw(12) << "-"
                      << std::setw(8) << "-";
        }
        std::cout << "\n";
    }
}

void Course::printProperties() const {
    std::cout << "[" << courseID << "] " << name
              << " | Kredi: " << credits
              << " | Kapasite: " << enrollments.size() << "/" << capacity
              << " | Durum: " << courseStatusToString(status)
              << " | Politika: " << (policy ? policy->getName() : "Yok")
              << " | Ogretim Elemani: " << instructor->getTitle() << " " << instructor->getName()
              << "\n";

    if (!assessments.empty()) {
        std::cout << "    Degerlendirmeler (Toplam Agirlik: %"
                  << std::fixed << std::setprecision(0) << getTotalWeight() << "): ";
        for (std::size_t i = 0; i < assessments.size(); ++i) {
            const Assessment* a = assessments[i];
            std::cout << "[" << i << "] " << a->getName()
                      << " (" << a->getTypeName() << ", %" << a->getWeight()
                      << ", Maks: " << std::setprecision(0) << a->getMaxScore() << ")";
            if (i + 1 < assessments.size()) {
                std::cout << ", ";
            }
        }
        std::cout << "\n";
    }
}
