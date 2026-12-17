/**
 * @file Student.h
 * @brief Derslere kaydolan öğrenci kullanıcı sınıfı.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

/**
 * @brief Öğrenci sınıfı (User alt sınıfı).
 */
class Student : public User {
private:
    int maxCredits; // Öğrencinin dönem içinde alabileceği en yüksek toplam kredi (örn. 30)

public:
    Student(int userID,
            const std::string& name,
            const std::string& username,
            const std::string& password,
            int maxCredits = 30);

    ~Student() override = default;

    int getMaxCredits() const;

    // User sanal metotlarının gerçeklemeleri
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // STUDENT_H
