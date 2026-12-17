/**
 * @file Student.cpp
 * @brief Student sınıfının gerçeklemesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#include "Student.h"
#include "Exceptions.h"
#include "StudentMenu.h"

#include <iostream>

Student::Student(int userID,
                 const std::string& name,
                 const std::string& username,
                 const std::string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) {
        throw CourseSystemException("Ogrenci maksimum kredi siniri 0'dan buyuk olmalidir.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

void Student::showMenu(Department& dept) {
    // Menü nesnesi üzerinden rol akışını çalıştır (OOP Menu tasarımı)
    StudentMenu menu(this, dept);
    menu.run();
}

void Student::printProperties() const {
    std::cout << "[Ogrenci] No: " << getID()
              << " | Ad Soyad: " << getName()
              << " | Kullanici Adi: " << getUsername()
              << " | Maks. Kredi: " << maxCredits << "\n";
}
