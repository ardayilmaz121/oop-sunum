/**
 * @file MainMenu.cpp
 * @brief MainMenu sınıfının gerçeklemesi.
 * @author Ahmet Özdemir
 * @date 17.12.2026
 */

#include "MainMenu.h"
#include "Department.h"
#include "User.h"

#include <iostream>

MainMenu::MainMenu(Department& department)
    : department(department) {}

void MainMenu::displayOptions() const {
    std::cout << "\nAna Menu (" << department.getName() << ")\n"
              << "1. Giris yap\n"
              << "2. Dersleri listele\n"
              << "3. Cikis\n";
}

bool MainMenu::handleChoice(int choice) {
    switch (choice) {
        case 1:
            handleLogin();
            return true;
        case 2:
            department.listCourses();
            return true;
        case 3:
            std::cout << "Programdan cikiliyor. Iyi gunler!\n";
            return false;
        default:
            std::cout << "Gecersiz secim. Lutfen 1-3 arasi bir deger giriniz.\n";
            return true;
    }
}

void MainMenu::handleLogin() {
    std::string username;
    std::string password;

    if (!readString("Kullanici adini giriniz: ", username)) {
        return;
    }
    if (!readString("Sifreyi giriniz: ", password)) {
        return;
    }

    User* user = department.login(username, password);
    std::string roleText = (user->getRole() == "Student") ? "Ogrenci" : "Ogretim Elemani";
    std::cout << "Hos geldiniz, " << user->getName() << " (" << roleText << ")\n";

    // Polimorfik olarak kullanıcının rolüne ait menüyü başlat
    user->showMenu(department);
}
