/**
 * @file Enrollment.h
 * @brief Bir öğrencinin belirli bir derse kaydını ve not bilgilerini tutan sınıf.
 * @author Taha Berk AKCAN
 * @date 17.12.2026
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include "Assessment.h"

#include <cstddef>
#include <string>
#include <vector>

class Student;

/**
 * @brief Öğrenci ders kaydı (student, scores, average, letterGrade).
 */
class Enrollment {
private:
    Student* student;           // Kayıtlı öğrenci (sahiplik Department'tadır)
    std::vector<double> scores; // Her değerlendirme için bir not (varsayılan 0.0)
    double average;             // Hesaplanan dönem ortalaması (0-100)
    std::string letterGrade;    // Kesinleşen harf notu

public:
    /**
     * @brief Enrollment kurucusu.
     * @param student Kayıtlı öğrenci işaretçisi (nullptr olamaz).
     * @param assessmentCount Başlangıçtaki değerlendirme sayısı.
     */
    explicit Enrollment(Student* student, std::size_t assessmentCount = 0);

    ~Enrollment() = default;

    // Rutin getter fonksiyonları
    Student* getStudent() const;
    const std::vector<double>& getScores() const;
    double getScore(std::size_t index) const;
    double getAverage() const;
    std::string getLetterGrade() const;

    /**
     * @brief Değerlendirme sayısı değiştikçe not vektörünü 0.0 ile senkronize eder.
     */
    void resizeScores(std::size_t count);

    /**
     * @brief Belirtilen indeksteki değerlendirme notunu kaydeder.
     * @throws InvalidScoreException İndeks sınır dışıysa.
     */
    void setScore(std::size_t index, double score);

    /**
     * @brief Tüm değerlendirmelerin katkılarını toplayarak (en fazla 100.0) ortalamayı hesaplar.
     * @param assessments Dersin değerlendirme listesi.
     * @return Hesaplanan ortalama.
     */
    double calculateAverage(const std::vector<Assessment*>& assessments);

    /**
     * @brief Hesaplanan harf notunu kaydeder.
     */
    void setLetterGrade(const std::string& g);
};

#endif // ENROLLMENT_H
