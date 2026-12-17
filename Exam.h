/**
 * @file Exam.h
 * @brief 100 üzerinden notlandırılan ve isteğe bağlı baraj (minScore) içeren sınav sınıfı.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

/**
 * @brief Sınav değerlendirmesi (Assessment alt sınıfı).
 */
class Exam : public Assessment {
private:
    double minScore; // Dersi geçmek için gereken en düşük sınav notu (yoksa 0)

public:
    /**
     * @brief Exam kurucusu.
     * @param name Sınav adı (örn. Midterm, Final).
     * @param weight Ağırlık yüzdesi.
     * @param minScore Asgari geçme notu (varsayılan 0.0, [0, 100] aralığında).
     */
    Exam(const std::string& name, double weight, double minScore = 0.0);

    ~Exam() override = default;

    double getMinScore() const;

    // Assessment sanal metotlarının gerçeklemeleri
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
    Assessment* clone() const override;
    std::string getTypeName() const override;
};

#endif // EXAM_H
