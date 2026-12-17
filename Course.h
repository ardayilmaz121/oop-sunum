/**
 * @file Course.h
 * @brief Dönem içinde açılan dersi, değerlendirmelerini, kayıtlarını ve durum makinesini yöneten sınıf.
 * @author Taha Berk AKCAN
 * @date 17.12.2026
 */

#ifndef COURSE_H
#define COURSE_H

#include "Assessment.h"
#include "CourseStatus.h"
#include "Enrollment.h"
#include "GradingPolicy.h"

#include <cstddef>
#include <string>
#include <vector>

class Instructor;
class Student;

/**
 * @brief Ders çekirdek sınıfı (Open -> Grading -> Finalized durum makinesi).
 *
 * assessments üzerinde composition (sahiplik) ilişkisi vardır; Rule of Five ile
 * kopyalama, taşıma ve bellek temizliği güvenli biçimde yönetilir.
 */
class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;               // Association (sahiplik Department'ta)
    std::vector<Assessment*> assessments; // Composition (sahiplik Course'ta)
    std::vector<Enrollment> enrollments;  // Composition
    GradingPolicy* policy;                // Association (sahiplik dışarıda/Department'ta)

    void clearAssessments();

public:
    /**
     * @brief Course kurucusu.
     * @param courseID Benzersiz ders kimliği.
     * @param name Ders adı.
     * @param credits Ders kredisi (> 0).
     * @param capacity Maksimum öğrenci kapasitesi (> 0).
     * @param instructor Dersi veren öğretim elemanı (nullptr olamaz).
     * @param policy Dersin başlangıç notlandırma politikası (nullptr olamaz).
     */
    Course(int courseID,
           const std::string& name,
           int credits,
           int capacity,
           Instructor* instructor,
           GradingPolicy* policy);

    // Rule of Five (std::vector<Course> içinde güvenli kopyalama/taşıma için)
    Course(const Course& other);
    Course& operator=(const Course& other);
    Course(Course&& other) noexcept;
    Course& operator=(Course&& other) noexcept;
    ~Course();

    // Rutin getter fonksiyonları
    int getID() const;
    std::string getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    GradingPolicy* getPolicy() const;

    // Yardımcı sorgu fonksiyonları
    double getTotalWeight() const;
    bool isEnrolled(int studentID) const;
    const Enrollment* findEnrollment(int studentID) const;

    // UML diyagramındaki çekirdek iş kuralı metotları
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, std::size_t index, double score);
    void finalizeGrades();
    void printGradeList() const;
    void printProperties() const;
};

#endif // COURSE_H
