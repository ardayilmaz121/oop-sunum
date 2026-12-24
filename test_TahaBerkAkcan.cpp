/**
 * @file test_TahaBerkAkcan.cpp
 * @brief Taha Berk Akcan modülü (CourseStatus, Enrollment, Course iş kuralları ve durum makinesi) birim testleri.
 * @author Taha Berk AKCAN
 * @date 17.12.2026
 */

#include "Course.h"
#include "CourseStatus.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Exceptions.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"

#include <cassert>
#include <cmath>
#include <iostream>

static bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

int main() {
    std::cout << "=== Kisi 2 Birim Testleri Basliyor ===\n";

    Instructor inst(10, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr. Ogr. Uyesi");
    Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
    Student s2(1002, "Ayse Demir", "ademir", "12345", 30);
    Student s3(1003, "Mehmet Sahin", "msahin", "12345", 30);
    LetterGrading letterPolicy;
    PassFailGrading pfPolicy;

    // 1. Ders oluşturma ve kapasite=2 ile kayıt kuralları
    Course c(101, "Nesne Tabanli Programlama I", 4, 2, &inst, &letterPolicy);
    assert(c.getID() == 101);
    assert(c.getStatus() == CourseStatus::Open);

    c.enroll(&s1);
    c.enroll(&s2);
    assert(c.getEnrollments().size() == 2);

    // Mükerrer kayıt reddedilmeli ve veri bozulmamalı
    bool threw = false;
    try {
        c.enroll(&s1);
    } catch (const EnrollmentException&) {
        threw = true;
    }
    assert(threw);
    assert(c.getEnrollments().size() == 2);

    // Kapasite aşımı reddedilmeli ve veri bozulmamalı
    threw = false;
    try {
        c.enroll(&s3);
    } catch (const EnrollmentException&) {
        threw = true;
    }
    assert(threw);
    assert(c.getEnrollments().size() == 2);

    // Drop ve tekrar kayıt
    c.drop(1002);
    assert(c.getEnrollments().size() == 1);
    c.enroll(&s2);
    assert(c.getEnrollments().size() == 2);

    // 2. Değerlendirme ekleme ve ağırlık sınırı
    c.addAssessment(new Exam("Vize", 30.0, 0.0));
    c.addAssessment(new Homework("Odev", 20.0, 10.0));

    // Ağırlık 100'ü aşarsa reddedilmeli
    Exam* tooHeavy = new Exam("Agir Final", 60.0, 40.0);
    threw = false;
    try {
        c.addAssessment(tooHeavy);
    } catch (const InvalidWeightException&) {
        threw = true;
        delete tooHeavy;
    }
    assert(threw);
    assert(c.getAssessments().size() == 2);

    // Toplam ağırlık 100 değilken not girişi başlatılamaz
    threw = false;
    try {
        c.startGrading();
    } catch (const InvalidWeightException&) {
        threw = true;
    }
    assert(threw);
    assert(c.getStatus() == CourseStatus::Open);

    // Politika değiştirme (Open durumunda izinli)
    c.setPolicy(&pfPolicy);
    assert(c.getPolicy() == &pfPolicy);
    c.setPolicy(&letterPolicy);

    // 3. Değerlendirmeyi ekle (toplam = 100) ve Grading durumuna geç
    c.addAssessment(new Exam("Final", 50.0, 40.0));
    assert(approxEqual(c.getTotalWeight(), 100.0));

    c.startGrading();
    assert(c.getStatus() == CourseStatus::Grading);

    // Grading durumunda kayıt/bırakma/değerlendirme ekleme/politika değiştirme yasak
    threw = false;
    try {
        c.drop(1001);
    } catch (const InvalidCourseStateException&) {
        threw = true;
    }
    assert(threw);

    threw = false;
    try {
        c.setPolicy(&pfPolicy);
    } catch (const InvalidCourseStateException&) {
        threw = true;
    }
    assert(threw);

    // 4. PDF'deki örnek not girişi (Ali Kaya: 70, 8, 60 -> 67.00 DC; Ayşe Demir: 85, 10, 35 -> 63.00 FF)
    c.enterScore(1001, 0, 70.0);
    c.enterScore(1001, 1, 8.0);
    c.enterScore(1001, 2, 60.0);

    c.enterScore(1002, 0, 85.0);
    c.enterScore(1002, 1, 10.0);
    c.enterScore(1002, 2, 35.0);

    // Geçersiz not reddedilmeli ve önceki not korunmalı
    threw = false;
    try {
        c.enterScore(1001, 1, 15.0); // Ödev maxScore = 10
    } catch (const InvalidScoreException&) {
        threw = true;
    }
    assert(threw);
    assert(approxEqual(c.findEnrollment(1001)->getScore(1), 8.0));

    // 5. Notları kesinleştir (Grading -> Finalized)
    c.finalizeGrades();
    assert(c.getStatus() == CourseStatus::Finalized);

    const Enrollment* e1 = c.findEnrollment(1001);
    const Enrollment* e2 = c.findEnrollment(1002);
    assert(e1 != nullptr && approxEqual(e1->getAverage(), 67.0) && e1->getLetterGrade() == "DC");
    assert(e2 != nullptr && approxEqual(e2->getAverage(), 63.0) && e2->getLetterGrade() == "FF");

    // Finalized durumunda not değiştirilemez
    threw = false;
    try {
        c.enterScore(1002, 2, 50.0);
    } catch (const InvalidCourseStateException&) {
        threw = true;
    }
    assert(threw);

    // Not listesini yazdır
    c.printGradeList();

    // 6. Kopyalama (Rule of Three) ve proje bonusu ile 100 üst sınırı testi
    Course c2(102, "Proje Dersi", 3, 5, &inst, &pfPolicy);
    c2.addAssessment(new Project("Proje", 100.0, 10.0));
    c2.enroll(&s1);
    Course c2Copy = c2; // Derin kopya testi
    c2Copy.startGrading();
    c2Copy.enterScore(1001, 0, 110.0); // Katkı 110 -> 100'e kırpılmalı
    c2Copy.finalizeGrades();
    assert(approxEqual(c2Copy.findEnrollment(1001)->getAverage(), 100.0));
    assert(c2Copy.findEnrollment(1001)->getLetterGrade() == "YT");

    std::cout << "=== Kisi 2 Tum Birim Testleri BASARIYLA GECTI ===\n";
    return 0;
}
