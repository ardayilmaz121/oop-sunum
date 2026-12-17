/**
 * @file StudentMenu.h
 * @brief Öğrenci rolüne özel menü nesnesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#ifndef STUDENT_MENU_H
#define STUDENT_MENU_H

#include "Menu.h"

class Department;
class Student;

/**
 * @brief Öğrencinin ders listeleme, kayıt, bırakma ve not görüntüleme işlemlerini yürüten menü.
 */
class StudentMenu : public Menu {
private:
    Student* student;
    Department& department;

    void handleEnroll();
    void handleDrop();
    void handleShowMyCoursesAndGrades() const;

protected:
    void displayOptions() const override;
    bool handleChoice(int choice) override;

public:
    StudentMenu(Student* student, Department& department);
    ~StudentMenu() override = default;
};

#endif // STUDENT_MENU_H
