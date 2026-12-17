/**
 * @file Instructor.h
 * @brief Ders veren öğretim elemanı kullanıcı sınıfı.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

/**
 * @brief Öğretim elemanı sınıfı (User alt sınıfı).
 *        Yalnızca kendi verdiği dersler üzerinde işlem yapabilir.
 */
class Instructor : public User {
private:
    std::string title; // Akademik unvan (örn. "Dr.", "Prof. Dr.")

public:
    Instructor(int userID,
               const std::string& name,
               const std::string& username,
               const std::string& password,
               const std::string& title);

    ~Instructor() override = default;

    std::string getTitle() const;

    // User sanal metotlarının gerçeklemeleri
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // INSTRUCTOR_H
