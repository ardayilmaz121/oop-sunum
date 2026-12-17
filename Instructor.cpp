/**
 * @file Instructor.cpp
 * @brief Instructor sınıfının gerçeklemesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#include "Instructor.h"
#include "Exceptions.h"
#include "InstructorMenu.h"

#include <iostream>

Instructor::Instructor(int userID,
                       const std::string& name,
                       const std::string& username,
                       const std::string& password,
                       const std::string& title)
    : User(userID, name, username, password), title(title) {
    if (title.empty()) {
        throw CourseSystemException("Ogretim elemani unvani bos olamaz.");
    }
}

std::string Instructor::getTitle() const {
    return title;
}

std::string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::showMenu(Department& dept) {
    // Menü nesnesi üzerinden rol akışını çalıştır (OOP Menu tasarımı)
    InstructorMenu menu(this, dept);
    menu.run();
}

void Instructor::printProperties() const {
    std::cout << "[Ogretim Elemani] ID: " << getID()
              << " | Unvan ve Ad: " << title << " " << getName()
              << " | Kullanici Adi: " << getUsername() << "\n";
}
