/**
 * @file InstructorMenu.h
 * @brief Öğretim elemanı rolüne özel menü nesnesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#ifndef INSTRUCTOR_MENU_H
#define INSTRUCTOR_MENU_H

#include "Menu.h"

class Course;
class Department;
class Instructor;

/**
 * @brief Öğretim elemanının yalnızca kendi dersleri üzerinde değerlendirme, politika,
 *        not girişi ve kesinleştirme işlemlerini yürüten menü.
 */
class InstructorMenu : public Menu {
private:
    Instructor* instructor;
    Department& department;

    /**
     * @brief Kullanıcıdan ders kimliği ister ve dersin bu öğretim elemanına ait olduğunu doğrular.
     * @throws NotFoundException Ders bulunamazsa.
     * @throws UnauthorizedException Ders başka bir öğretim elemanına aitse.
     */
    Course* selectOwnedCourse();

    void handleShowMyCourses();
    void handleAddAssessment();
    void handleChangePolicy();
    void handleStartGrading();
    void handleEnterScore();
    void handleFinalizeGrades();
    void handlePrintGradeList();

protected:
    void displayOptions() const override;
    bool handleChoice(int choice) override;

public:
    InstructorMenu(Instructor* instructor, Department& department);
    ~InstructorMenu() override = default;
};

#endif // INSTRUCTOR_MENU_H
