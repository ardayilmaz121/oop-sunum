/**
 * @file Department.cpp
 * @brief Department sınıfının gerçeklemesi.
 * @author Ahmet Özdemir
 * @date 17.12.2026
 */

#include "Department.h"
#include "Exceptions.h"
#include "Instructor.h"
#include "Student.h"
#include "Templates.h"

#include <iostream>

Department::Department(const std::string& name)
    : name(name), users(), courses(), letterPolicy(), passFailPolicy() {
    if (name.empty()) {
        throw CourseSystemException("Bolum adi bos olamaz.");
    }
}

Department::~Department() {
    for (User* u : users) {
        delete u;
    }
    users.clear();
}

std::string Department::getName() const {
    return name;
}

const std::vector<User*>& Department::getUsers() const {
    return users;
}

std::vector<Course>& Department::getCourses() {
    return courses;
}

const std::vector<Course>& Department::getCourses() const {
    return courses;
}

GradingPolicy* Department::getLetterGradingPolicy() {
    return &letterPolicy;
}

GradingPolicy* Department::getPassFailGradingPolicy() {
    return &passFailPolicy;
}

void Department::addUser(User* u) {
    if (u == nullptr) {
        throw CourseSystemException("Gecersiz kullanici: nullptr eklenemez.");
    }
    if (findByID(users, u->getID()) != nullptr) {
        throw CourseSystemException("Bu ID ile kayitli bir kullanici zaten var.");
    }
    for (const User* existing : users) {
        if (existing->getUsername() == u->getUsername()) {
            throw CourseSystemException("Bu kullanici adi zaten kullanimda.");
        }
    }
    users.push_back(u);
}

void Department::addCourse(const Course& c) {
    if (findByID(courses, c.getID()) != nullptr) {
        throw CourseSystemException("Bu ID ile kayitli bir ders zaten var.");
    }
    courses.push_back(c);
}

User* Department::login(const std::string& user, const std::string& pass) {
    for (User* u : users) {
        if (u->checkAccount(user, pass)) {
            return u;
        }
    }
    throw AuthenticationException("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) {
    Course* course = findByID(courses, courseID);
    if (course == nullptr) {
        throw NotFoundException("Belirtilen ID'ye sahip ders bulunamadi.");
    }
    return course;
}

const Course* Department::findCourse(int courseID) const {
    const Course* course = findByID(courses, courseID);
    if (course == nullptr) {
        throw NotFoundException("Belirtilen ID'ye sahip ders bulunamadi.");
    }
    return course;
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw EnrollmentException("Gecersiz ogrenci.");
    }

    Course* course = findCourse(courseID);

    // Önce kredi sınırı kontrolü (ders kaydı yapılmadan önce veri bütünlüğünü koru)
    if (!course->isEnrolled(s->getID())) {
        int currentCredits = totalCredits(s->getID());
        if (currentCredits + course->getCredits() > s->getMaxCredits()) {
            throw EnrollmentException(
                "Kredi siniri asiliyor (" + std::to_string(currentCredits) + " + "
                + std::to_string(course->getCredits()) + " > "
                + std::to_string(s->getMaxCredits()) + "). Kayit yapilamadi.");
        }
    }

    // Kapasite, mükerrer kayıt ve Open durumu kontrolleri Course::enroll içinde yapılır
    course->enroll(s);
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (const Course& c : courses) {
        if (c.isEnrolled(studentID)) {
            total += c.getCredits();
        }
    }
    return total;
}

void Department::dropCourse(int studentID, int courseID) {
    Course* course = findCourse(courseID);
    course->drop(studentID);
}

std::vector<Course*> Department::getCoursesByInstructor(int instructorID) {
    return filterPointers(courses, [instructorID](const Course& c) {
        return c.getInstructor() != nullptr && c.getInstructor()->getID() == instructorID;
    });
}

std::vector<const Course*> Department::getCoursesByStudent(int studentID) const {
    return filterConstPointers(courses, [studentID](const Course& c) {
        return c.isEnrolled(studentID);
    });
}

void Department::listCourses() const {
    std::cout << "\n=== " << name << " - Ders Listesi ===\n";
    printAllProperties(courses);
}

void Department::listUsers() const {
    std::cout << "\n=== " << name << " - Kullanici Listesi ===\n";
    printAllProperties(users);
}
