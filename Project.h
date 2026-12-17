/**
 * @file Project.h
 * @brief 100 üzerinden notlandırılan ve isteğe bağlı ek puan (bonusLimit) içeren proje sınıfı.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

/**
 * @brief Proje değerlendirmesi (Assessment alt sınıfı).
 */
class Project : public Assessment {
private:
    double bonusLimit; // İsteğe bağlı özellikler için verilebilecek ek puan (örn. 10)

public:
    /**
     * @brief Project kurucusu.
     * @param name Proje adı.
     * @param weight Ağırlık yüzdesi.
     * @param bonusLimit Ek puan üst sınırı (>= 0).
     */
    Project(const std::string& name, double weight, double bonusLimit = 0.0);

    ~Project() override = default;

    double getBonusLimit() const;

    // Assessment sanal metotlarının gerçeklemeleri
    double getMaxScore() const override;
    double contribution(double score) const override;
    Assessment* clone() const override;
    std::string getTypeName() const override;
};

#endif // PROJECT_H
