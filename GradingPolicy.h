/**
 * @file GradingPolicy.h
 * @brief Ortalamayı harf notuna dönüştüren soyut notlandırma politikası (Strategy Pattern).
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

/**
 * @brief Dersin notlandırma stratejisini tanımlayan soyut temel sınıf (Abstract Base Class).
 */
class GradingPolicy {
public:
    /**
     * @brief Soyut temel sınıf için sanal yıkıcı.
     */
    virtual ~GradingPolicy();

    /**
     * @brief Verilen ortalama ve geçme durumuna göre harf notunu döndürür.
     * @param average Ders ortalaması (0-100).
     * @param passed Tüm değerlendirmelerin isPassing() koşulu sağlandıysa true, aksi halde false.
     * @return Harf notu (örn. "AA", "FF", "YT", "YZ").
     */
    virtual std::string letterFor(double average, bool passed) const = 0;

    /**
     * @brief Politikanın açıklayıcı adını döndürür.
     */
    virtual std::string getName() const = 0;
};

#endif // GRADING_POLICY_H
