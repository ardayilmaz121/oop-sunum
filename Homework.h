/**
 * @file Homework.h
 * @brief Belirli bir üst puan (maxScore) üzerinden notlandırılan ödev sınıfı.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

/**
 * @brief Ödev değerlendirmesi (Assessment alt sınıfı).
 */
class Homework : public Assessment {
private:
    double maxScore; // Ödevin en yüksek notu (örn. 10, 20, 100)

public:
    /**
     * @brief Homework kurucusu.
     * @param name Ödev adı.
     * @param weight Ağırlık yüzdesi.
     * @param maxScore Ödevin en yüksek notu (0'dan büyük olmalıdır).
     */
    Homework(const std::string& name, double weight, double maxScore);

    ~Homework() override = default;

    // Assessment sanal metotlarının gerçeklemeleri
    double getMaxScore() const override;
    double contribution(double score) const override;
    Assessment* clone() const override;
    std::string getTypeName() const override;
};

#endif // HOMEWORK_H
