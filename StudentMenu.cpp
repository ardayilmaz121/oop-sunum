/**
 * @file StudentMenu.cpp
 * @brief StudentMenu sınıfının gerçeklemesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#include "StudentMenu.h"
#include "Course.h"
#include "Department.h"
#include "Student.h"

#include <iomanip>
#include <iostream>
#include <vector>

StudentMenu::StudentMenu(Student* student, Department& department)
    : student(student), department(department) {}

void StudentMenu::displayOptions() const {
    std::cout << "\nOgrenci Menusu (" << student->getName() << " - Kredi: "
              << department.totalCredits(student->getID()) << "/"
              << student->getMaxCredits() << ")\n"
              << "1. Dersleri listele\n"
              << "2. Derse kaydol\n"
              << "3. Dersi birak\n"
              << "4. Derslerimi ve notlarimi goster\n"
              << "5. Oturumu kapat\n";
}

bool StudentMenu::handleChoice(int choice) {
    switch (choice) {
        case 1:
            department.listCourses();
            return true;
        case 2:
            handleEnroll();
            return true;
        case 3:
            handleDrop();
            return true;
        case 4:
            handleShowMyCoursesAndGrades();
            return true;
        case 5:
            std::cout << "Oturum kapatildi.\n";
            return false;
        default:
            std::cout << "Gecersiz secim. Lutfen 1-5 arasi bir deger giriniz.\n";
            return true;
    }
}

void StudentMenu::handleEnroll() {
    int courseID = 0;
    if (!readInt("Ders kimligi: ", courseID)) {
        return;
    }

    Course* course = department.findCourse(courseID);
    department.enroll(student, courseID);

    std::cout << course->getID() << " " << course->getName()
              << " (" << course->getCredits() << " kredi) dersine kaydoldunuz.\n"
              << "Toplam kredi: " << department.totalCredits(student->getID())
              << "/" << student->getMaxCredits() << "\n";
}

void StudentMenu::handleDrop() {
    int courseID = 0;
    if (!readInt("Birakmak istediginiz ders kimligi: ", courseID)) {
        return;
    }

    Course* course = department.findCourse(courseID);
    department.dropCourse(student->getID(), courseID);

    std::cout << course->getID() << " " << course->getName()
              << " dersinden kaydiniz silindi.\n"
              << "Toplam kredi: " << department.totalCredits(student->getID())
              << "/" << student->getMaxCredits() << "\n";
}

void StudentMenu::handleShowMyCoursesAndGrades() const {
    std::vector<const Course*> myCourses = department.getCoursesByStudent(student->getID());

    std::cout << "\n--- Kayitli Derslerim ve Notlarim ---\n";
    if (myCourses.empty()) {
        std::cout << "Henuz kayitli oldugunuz bir ders bulunmamaktadir.\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2);
    for (const Course* c : myCourses) {
        const Enrollment* e = c->findEnrollment(student->getID());
        std::cout << "\n[" << c->getID() << "] " << c->getName()
                  << " (" << c->getCredits() << " kredi, "
                  << courseStatusToString(c->getStatus()) << ")\n";

        const auto& assessments = c->getAssessments();
        if (assessments.empty()) {
            std::cout << "  Tanimli degerlendirme yok.\n";
        } else {
            for (std::size_t i = 0; i < assessments.size(); ++i) {
                std::cout << "  - " << assessments[i]->getName()
                          << " (%" << std::setprecision(0) << assessments[i]->getWeight()
                          << std::setprecision(2) << "): "
                          << (e ? e->getScore(i) : 0.0)
                          << " / " << assessments[i]->getMaxScore() << "\n";
            }
        }

        if (c->getStatus() == CourseStatus::Finalized && e != nullptr) {
            std::cout << "  Ortalama: " << e->getAverage()
                      << " | Harf Notu: " << e->getLetterGrade() << "\n";
        } else {
            std::cout << "  Ortalama: - | Harf Notu: Henuz kesinlesmedi\n";
        }
    }
    std::cout << "\nToplam kredi: " << department.totalCredits(student->getID())
              << "/" << student->getMaxCredits() << "\n";
}
