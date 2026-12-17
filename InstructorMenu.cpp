/**
 * @file InstructorMenu.cpp
 * @brief InstructorMenu sınıfının gerçeklemesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#include "InstructorMenu.h"
#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Exceptions.h"
#include "Homework.h"
#include "Instructor.h"
#include "Project.h"

#include <iostream>
#include <memory>
#include <vector>

InstructorMenu::InstructorMenu(Instructor* instructor, Department& department)
    : instructor(instructor), department(department) {}

void InstructorMenu::displayOptions() const {
    std::cout << "\nOgretim Elemani Menusu (" << instructor->getTitle()
              << " " << instructor->getName() << ")\n"
              << "1. Derslerimi goster\n"
              << "2. Degerlendirme ekle\n"
              << "3. Notlandirma politikasini degistir\n"
              << "4. Not girisini baslat\n"
              << "5. Not gir\n"
              << "6. Notlari kesinlestir\n"
              << "7. Not listesini goster\n"
              << "8. Oturumu kapat\n";
}

bool InstructorMenu::handleChoice(int choice) {
    switch (choice) {
        case 1:
            handleShowMyCourses();
            return true;
        case 2:
            handleAddAssessment();
            return true;
        case 3:
            handleChangePolicy();
            return true;
        case 4:
            handleStartGrading();
            return true;
        case 5:
            handleEnterScore();
            return true;
        case 6:
            handleFinalizeGrades();
            return true;
        case 7:
            handlePrintGradeList();
            return true;
        case 8:
            std::cout << "Oturum kapatildi.\n";
            return false;
        default:
            std::cout << "Gecersiz secim. Lutfen 1-8 arasi bir deger giriniz.\n";
            return true;
    }
}

Course* InstructorMenu::selectOwnedCourse() {
    int courseID = 0;
    if (!readInt("Ders kimligi: ", courseID)) {
        return nullptr;
    }

    Course* course = department.findCourse(courseID);
    if (course->getInstructor()->getID() != instructor->getID()) {
        throw UnauthorizedException("Bu ders size ait degil. Yalnizca kendi derslerinizde islem yapabilirsiniz.");
    }
    return course;
}

void InstructorMenu::handleShowMyCourses() {
    std::vector<Course*> myCourses = department.getCoursesByInstructor(instructor->getID());
    std::cout << "\n--- Verdigim Dersler ---\n";
    if (myCourses.empty()) {
        std::cout << "Uzerinize tanimli ders bulunmamaktadir.\n";
        return;
    }
    for (const Course* c : myCourses) {
        c->printProperties();
    }
}

void InstructorMenu::handleAddAssessment() {
    Course* course = selectOwnedCourse();
    if (!course) {
        return;
    }

    std::cout << "Degerlendirme turu:\n"
              << "1. Sinav (Exam)\n"
              << "2. Odev (Homework)\n"
              << "3. Proje (Project)\n";
    int typeChoice = 0;
    if (!readInt("Tur seciminiz: ", typeChoice)) {
        return;
    }

    std::string name;
    if (!readLine("Degerlendirme adi: ", name)) {
        return;
    }

    double weight = 0.0;
    if (!readDouble("Agirlik yuzdesi (0-100): ", weight)) {
        return;
    }

    // Bellek sızıntısını önlemek için önce unique_ptr ile oluştur, başarıyla eklenince sahipliği devret
    std::unique_ptr<Assessment> assessment;
    if (typeChoice == 1) {
        double minScore = 0.0;
        if (!readDouble("Asgari gecme notu (yoksa 0): ", minScore)) {
            return;
        }
        assessment.reset(new Exam(name, weight, minScore));
    } else if (typeChoice == 2) {
        double maxScore = 0.0;
        if (!readDouble("Odevin en yuksek notu (orn. 10): ", maxScore)) {
            return;
        }
        assessment.reset(new Homework(name, weight, maxScore));
    } else if (typeChoice == 3) {
        double bonusLimit = 0.0;
        if (!readDouble("Proje ek puan siniri (yoksa 0): ", bonusLimit)) {
            return;
        }
        assessment.reset(new Project(name, weight, bonusLimit));
    } else {
        std::cout << "Gecersiz degerlendirme turu.\n";
        return;
    }

    course->addAssessment(assessment.get());
    assessment.release(); // Sahiplik başarıyla Course'a geçti

    std::cout << "Degerlendirme eklendi. Yeni toplam agirlik: %"
              << course->getTotalWeight() << "\n";
}

void InstructorMenu::handleChangePolicy() {
    Course* course = selectOwnedCourse();
    if (!course) {
        return;
    }

    std::cout << "Notlandirma politikasi seciniz:\n"
              << "1. Harf Notu (LetterGrading: AA-FF)\n"
              << "2. Gecti/Kaldi (PassFailGrading: YT/YZ)\n";
    int pChoice = 0;
    if (!readInt("Politika seciminiz: ", pChoice)) {
        return;
    }

    if (pChoice == 1) {
        course->setPolicy(department.getLetterGradingPolicy());
    } else if (pChoice == 2) {
        course->setPolicy(department.getPassFailGradingPolicy());
    } else {
        std::cout << "Gecersiz politika secimi.\n";
        return;
    }

    std::cout << "Notlandirma politikasi '" << course->getPolicy()->getName()
              << "' olarak guncellendi.\n";
}

void InstructorMenu::handleStartGrading() {
    Course* course = selectOwnedCourse();
    if (!course) {
        return;
    }

    course->startGrading();
    std::cout << course->getID() << " " << course->getName()
              << " dersi icin not girisi baslatildi (Durum: Not Girisi).\n";
}

void InstructorMenu::handleEnterScore() {
    Course* course = selectOwnedCourse();
    if (!course) {
        return;
    }

    // Öğretim elemanına değerlendirme indekslerini hatırlat
    const auto& assessments = course->getAssessments();
    if (assessments.empty()) {
        std::cout << "Bu derste tanimli degerlendirme bulunmamaktadir.\n";
        return;
    }
    std::cout << "Degerlendirmeler:\n";
    for (std::size_t i = 0; i < assessments.size(); ++i) {
        std::cout << "  [" << i << "] " << assessments[i]->getName()
                  << " (0 - " << assessments[i]->getMaxScore() << ")\n";
    }

    int studentID = 0;
    int index = 0;
    double score = 0.0;
    if (!readInt("Ogrenci numarasi: ", studentID)) {
        return;
    }
    if (!readInt("Degerlendirme indeksi: ", index)) {
        return;
    }
    if (index < 0) {
        throw InvalidScoreException("Degerlendirme indeksi negatif olamaz.");
    }
    if (!readDouble("Not: ", score)) {
        return;
    }

    course->enterScore(studentID, static_cast<std::size_t>(index), score);
    std::cout << "Not basariyla kaydedildi.\n";
}

void InstructorMenu::handleFinalizeGrades() {
    Course* course = selectOwnedCourse();
    if (!course) {
        return;
    }

    course->finalizeGrades();
    std::cout << course->getID() << " " << course->getName()
              << " dersinin notlari kesinlestirildi (Durum: Kesinlesti).\n";
}

void InstructorMenu::handlePrintGradeList() {
    Course* course = selectOwnedCourse();
    if (!course) {
        return;
    }

    course->printGradeList();
}
