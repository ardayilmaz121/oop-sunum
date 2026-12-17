/**
 * @file test_arda.cpp
 * @brief Kişi 3 modülü (User, Student, Instructor hiyerarşisi ve kimlik doğrulama) birim testleri.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#include "Exceptions.h"
#include "Instructor.h"
#include "Student.h"
#include "User.h"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Kisi 3 Birim Testleri Basliyor ===\n";

    // 1. Student oluşturma ve özellik testleri
    Student s(1001, "Ali Kaya", "akaya", "12345", 30);
    assert(s.getID() == 1001);
    assert(s.getName() == "Ali Kaya");
    assert(s.getUsername() == "akaya");
    assert(s.getMaxCredits() == 30);
    assert(s.getRole() == "Student");
    assert(s.checkAccount("akaya", "12345") == true);
    assert(s.checkAccount("akaya", "yanlis") == false);
    assert(s.checkAccount("baska", "12345") == false);

    // 2. Instructor oluşturma ve özellik testleri
    Instructor inst(10, "Ahmet Yilmaz", "ayilmaz", "sifre1", "Dr. Ogr. Uyesi");
    assert(inst.getID() == 10);
    assert(inst.getName() == "Ahmet Yilmaz");
    assert(inst.getTitle() == "Dr. Ogr. Uyesi");
    assert(inst.getRole() == "Instructor");
    assert(inst.checkAccount("ayilmaz", "sifre1") == true);
    assert(inst.checkAccount("ayilmaz", "1234") == false);

    // 3. Polimorfik kullanım (User* vektörü üzerinden)
    std::vector<User*> users;
    users.push_back(new Student(1002, "Ayse Demir", "ademir", "12345", 24));
    users.push_back(new Instructor(11, "Zeynep Kara", "zkara", "sifre2", "Prof. Dr."));

    assert(users[0]->getRole() == "Student");
    assert(users[1]->getRole() == "Instructor");

    for (const User* u : users) {
        u->printProperties();
    }

    for (User* u : users) {
        delete u; // Sanal yıkıcı (virtual destructor) doğrulaması
    }

    // 4. Geçersiz parametre istisnaları
    bool threw = false;
    try {
        Student badStudent(1003, "Test", "test", "123", 0);
    } catch (const CourseSystemException&) {
        threw = true;
    }
    assert(threw);

    threw = false;
    try {
        Instructor badInst(12, "Test", "test", "123", "");
    } catch (const CourseSystemException&) {
        threw = true;
    }
    assert(threw);

    std::cout << "=== Kisi 3 Tum Birim Testleri BASARIYLA GECTI ===\n";
    return 0;
}
