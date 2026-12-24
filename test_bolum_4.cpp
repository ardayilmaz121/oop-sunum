/**
 * @file test_Ahmet_Ozdemir.cpp
 * @brief Ahmet Özdemir modülü (Department, Templates) birim testleri ve uçtan uca entegrasyon testi.
 * @author Ahmet Özdemir
 * @date 17.12.2026
 */

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Exceptions.h"
#include "Homework.h"
#include "Instructor.h"
#include "Project.h"
#include "Student.h"
#include "Templates.h"

#include <cassert>
#include <cmath>
#include <iostream>

static bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

int main() {
    std::cout << "=== Kisi 4 Birim ve Uctan Uca Entegrasyon Testleri Basliyor ===\n";

    Department dept("Bilgisayar Muhendisligi");

    // 1. Kullanıcı ekleme ve kimlik doğrulama testleri
    auto* inst1 = new Instructor(10, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr. Ogr. Uyesi");
    auto* inst2 = new Instructor(11, "Zeynep Kara", "zkara", "1234", "Prof. Dr.");
    auto* s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 10); // Kredi sınırı = 10
    auto* s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);

    dept.addUser(inst1);
    dept.addUser(inst2);
    dept.addUser(s1);
    dept.addUser(s2);

    assert(dept.login("akaya", "12345") == s1);
    assert(dept.login("ayilmaz", "1234") == inst1);

    bool threw = false;
    try {
        dept.login("akaya", "yanlis");
    } catch (const AuthenticationException&) {
        threw = true;
    }
    assert(threw);

    // 2. Ders ekleme ve şablon (findByID) arama testleri
    Course c1(101, "Nesne Tabanli Programlama I", 4, 2, inst1, dept.getLetterGradingPolicy());
    c1.addAssessment(new Exam("Vize", 30.0, 0.0));
    c1.addAssessment(new Homework("Odev", 20.0, 10.0));
    c1.addAssessment(new Exam("Final", 50.0, 40.0));

    Course c2(102, "Algoritmalar", 4, 2, inst1, dept.getLetterGradingPolicy());
    c2.addAssessment(new Exam("Vize", 40.0));
    c2.addAssessment(new Project("Proje", 60.0, 10.0));

    Course c3(103, "Seminer", 3, 2, inst2, dept.getPassFailGradingPolicy());
    c3.addAssessment(new Homework("Sunum", 50.0, 10.0));
    c3.addAssessment(new Exam("Final", 50.0, 40.0));

    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.addCourse(c3);

    assert(dept.findCourse(101)->getName() == "Nesne Tabanli Programlama I");

    threw = false;
    try {
        dept.findCourse(999);
    } catch (const NotFoundException&) {
        threw = true;
    }
    assert(threw);

    // 3. Kredi sınırı denetimi (Ali maxCredits = 10 -> 4 + 4 = 8 OK, +3 = 11 RED)
    dept.enroll(s1, 101);
    dept.enroll(s1, 102);
    assert(dept.totalCredits(1001) == 8);

    threw = false;
    try {
        dept.enroll(s1, 103); // 8 + 3 = 11 > 10
    } catch (const EnrollmentException&) {
        threw = true;
    }
    assert(threw);
    assert(dept.totalCredits(1001) == 8); // Veri bozulmamış olmalı

    // 4. Öğretim elemanı ve öğrenci filtreleme şablonları
    assert(dept.getCoursesByInstructor(10).size() == 2);
    assert(dept.getCoursesByInstructor(11).size() == 1);
    assert(dept.getCoursesByStudent(1001).size() == 2);

    // 5. Uçtan uca senaryo: kayıt -> not girişi -> kesinleştirme -> harf notu doğrulama
    dept.enroll(s2, 101);
    Course* ntp = dept.findCourse(101);
    ntp->startGrading();
    ntp->enterScore(1001, 0, 70.0);
    ntp->enterScore(1001, 1, 8.0);
    ntp->enterScore(1001, 2, 60.0);

    ntp->enterScore(1002, 0, 85.0);
    ntp->enterScore(1002, 1, 10.0);
    ntp->enterScore(1002, 2, 35.0);
    ntp->finalizeGrades();

    assert(approxEqual(ntp->findEnrollment(1001)->getAverage(), 67.0));
    assert(ntp->findEnrollment(1001)->getLetterGrade() == "DC");
    assert(approxEqual(ntp->findEnrollment(1002)->getAverage(), 63.0));
    assert(ntp->findEnrollment(1002)->getLetterGrade() == "FF");

    // PassFailGrading uçtan uca senaryo
    dept.enroll(s2, 103);
    Course* sem = dept.findCourse(103);
    sem->startGrading();
    sem->enterScore(1002, 0, 8.0);  // 40 puan
    sem->enterScore(1002, 1, 50.0); // 25 puan -> toplam 65 >= 60 ve >= minScore(40) -> YT
    sem->finalizeGrades();
    assert(approxEqual(sem->findEnrollment(1002)->getAverage(), 65.0));
    assert(sem->findEnrollment(1002)->getLetterGrade() == "YT");

    dept.listCourses();
    ntp->printGradeList();
    sem->printGradeList();

    std::cout << "=== Kisi 4 Tum Birim ve Entegrasyon Testleri BASARIYLA GECTI ===\n";
    return 0;
}
