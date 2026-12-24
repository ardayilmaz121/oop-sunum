/**
 * @file Department.h
 * @brief Bölüm kullanıcılarını, derslerini ve kayıt/kimlik doğrulama akışını yöneten sınıf.
 * @author Ahmet Özdemir
 * @date 17.12.2026
 */

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include "Course.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "User.h"

#include <string>
#include <vector>

class Student;

/**
 * @brief Bölüm yönetim sınıfı (users ve courses koleksiyonlarının sahibi).
 */
class Department {
private:
    std::string name;           // Bölümün adı
    std::vector<User*> users;   // Bölüm kullanıcıları (Composition: Department siler)
    std::vector<Course> courses; // Bölüm dersleri (Composition)

    // Derslerin paylaştığı standart notlandırma politikası nesneleri
    LetterGrading letterPolicy;
    PassFailGrading passFailPolicy;

public:
    explicit Department(const std::string& name);

    // Kullanıcı işaretçisi sahipliği nedeniyle kopyalama devre dışı bırakılmıştır
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    ~Department();

    // Rutin getter fonksiyonları
    std::string getName() const;
    const std::vector<User*>& getUsers() const;
    std::vector<Course>& getCourses();
    const std::vector<Course>& getCourses() const;

    // Paylaşılan notlandırma politikası erişicileri
    GradingPolicy* getLetterGradingPolicy();
    GradingPolicy* getPassFailGradingPolicy();

    // Kullanıcı ve ders ekleme yardımcıları
    void addUser(User* u);
    void addCourse(const Course& c);

    // UML diyagramındaki temel metotlar
    User* login(const std::string& user, const std::string& pass);
    Course* findCourse(int courseID);
    const Course* findCourse(int courseID) const;
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    // Menü ve raporlama yardımcıları
    void dropCourse(int studentID, int courseID);
    std::vector<Course*> getCoursesByInstructor(int instructorID);
    std::vector<const Course*> getCoursesByStudent(int studentID) const;
    void listCourses() const;
    void listUsers() const;
};

#endif // DEPARTMENT_H
