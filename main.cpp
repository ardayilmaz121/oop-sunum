/**
 * @file main.cpp
 * @brief Ders Kayıt ve Not Sistemi uygulamasının giriş noktası ve başlangıç verilerinin kurulumu.
 * @author Ahmet Özdemir
 * @date 17.12.2026
 */

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "MainMenu.h"
#include "Project.h"
#include "Student.h"

#include <iostream>

/**
 * @brief Proje isterlerine uygun başlangıç verilerini (2 öğretim elemanı, 5 öğrenci, 4 ders) oluşturur.
 */
static void initializeSampleData(Department& dept) {
    // 1. Öğretim Elemanları (en az 2)
    auto* inst1 = new Instructor(10, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr. Ogr. Uyesi");
    auto* inst2 = new Instructor(11, "Zeynep Kara", "zkara", "1234", "Prof. Dr.");
    dept.addUser(inst1);
    dept.addUser(inst2);

    // 2. Öğrenciler (en az 5)
    auto* s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    auto* s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
    auto* s3 = new Student(1003, "Mehmet Sahin", "msahin", "12345", 30);
    auto* s4 = new Student(1004, "Elif Yildiz", "eyildiz", "12345", 10); // Kredi sınırı testi için 10 kredi
    auto* s5 = new Student(1005, "Caner Ozkan", "cozkan", "12345", 30);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    // 3. Dersler (en az 4; her derste en az 3 değerlendirme; tüm değerlendirme ve politika türleri)
    // Ders 101: LetterGrading, Exam + Homework + Exam (toplam %100)
    Course c101(101, "Nesne Tabanli Programlama I", 4, 4, inst1, dept.getLetterGradingPolicy());
    c101.addAssessment(new Exam("Vize", 30.0, 0.0));
    c101.addAssessment(new Homework("Odev", 20.0, 10.0));
    c101.addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c101);

    // Ders 102: LetterGrading, Exam + Homework + Project (kapasite 2, toplam %100)
    Course c102(102, "Veri Yapilari", 4, 2, inst1, dept.getLetterGradingPolicy());
    c102.addAssessment(new Exam("Vize", 30.0, 0.0));
    c102.addAssessment(new Homework("Lab", 20.0, 20.0));
    c102.addAssessment(new Project("Proje", 50.0, 10.0));
    dept.addCourse(c102);

    // Ders 103: LetterGrading, Homework + Exam + Project (toplam %80 -> yeni değerlendirme eklemeye açık)
    Course c103(103, "Yazilim Muhendisligi", 5, 5, inst2, dept.getLetterGradingPolicy());
    c103.addAssessment(new Homework("Analiz", 20.0, 10.0));
    c103.addAssessment(new Exam("AraSinav", 20.0, 0.0));
    c103.addAssessment(new Project("Proje", 40.0, 10.0));
    dept.addCourse(c103);

    // Ders 104: PassFailGrading (YT/YZ), Homework + Project + Exam (toplam %100)
    Course c104(104, "Mesleki Etik ve Seminer", 3, 5, inst2, dept.getPassFailGradingPolicy());
    c104.addAssessment(new Homework("Katilim", 30.0, 10.0));
    c104.addAssessment(new Project("Seminer", 30.0, 5.0));
    c104.addAssessment(new Exam("Final", 40.0, 35.0));
    dept.addCourse(c104);

    // 4. Başlangıç öğrenci kayıtları (örnek senaryolar için hazır veri)
    dept.enroll(s1, 101);
    dept.enroll(s2, 101);
    dept.enroll(s1, 102);
    dept.enroll(s3, 102); // Ders 102 kapasitesi (2/2) doldu -> kapasite testi için hazır
    dept.enroll(s4, 103); // Elif: 5/10 kredi
    dept.enroll(s4, 104); // Elif: 8/10 kredi (101'e 4 kredilik kayıt denemesi kredi sınırından reddedilir)
    dept.enroll(s5, 104);
}

int main() {
    std::cout << "====================================================\n";
    std::cout << "  DERS KAYIT VE NOT SISTEMI (OOP DONEM PROJESI)\n";
    std::cout << "====================================================\n";

    try {
        Department department("Bilgisayar Muhendisligi Bolumu");
        initializeSampleData(department);

        std::cout << "\nOrnek Hesaplar:\n"
                  << "  Ogretim Elemanlari : ayilmaz / 1234  |  zkara / 1234\n"
                  << "  Ogrenciler         : akaya, ademir, msahin, eyildiz, cozkan / 12345\n";

        MainMenu mainMenu(department);
        mainMenu.run();
    } catch (const std::exception& ex) {
        std::cerr << "Kritik sistem hatasi: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
