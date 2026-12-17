/**
 * @file Assessment.h
 * @brief Ders değerlendirme bileşenleri için soyut temel sınıf (Abstract Base Class).
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

/**
 * @brief Sınav, ödev ve proje gibi notlandırılan bileşenlerin ortak arayüzü.
 *
 * Polymorphism ve Template Method desenini (validateScore -> getMaxScore) kullanır.
 */
class Assessment {
private:
    std::string name; // Değerlendirmenin adı (örn. Midterm, Final)
    double weight;    // Ortalamadaki ağırlık yüzdesi (> 0)

public:
    /**
     * @brief Assessment kurucusu.
     * @param name Değerlendirme adı (boş olamaz).
     * @param weight Ağırlık yüzdesi (0'dan büyük olmalıdır).
     * @throws InvalidWeightException weight <= 0 ise.
     * @throws CourseSystemException name boş ise.
     */
    Assessment(const std::string& name, double weight);

    /**
     * @brief Soyut temel sınıf için sanal yıkıcı (virtual destructor).
     */
    virtual ~Assessment();

    // Rutin getter fonksiyonları
    std::string getName() const;
    double getWeight() const;

    /**
     * @brief Bu değerlendirme için geçerli en yüksek puanı döndürür (saf sanal).
     */
    virtual double getMaxScore() const = 0;

    /**
     * @brief Verilen notun [0, getMaxScore()] aralığında olduğunu doğrular.
     * @param score Denetlenecek not.
     * @throws InvalidScoreException Not geçerli aralık dışındaysa.
     */
    void validateScore(double score) const;

    /**
     * @brief Verilen notun ders ortalamasına katkısını hesaplar (saf sanal).
     */
    virtual double contribution(double score) const = 0;

    /**
     * @brief Notun değerlendirmenin asgari geçme koşulunu sağlayıp sağlamadığını döndürür.
     *        Varsayılan olarak true döner.
     */
    virtual bool isPassing(double score) const;

    /**
     * @brief Değerlendirme nesnesinin polimorfik kopyasını oluşturur (Prototype Pattern).
     */
    virtual Assessment* clone() const = 0;

    /**
     * @brief Değerlendirme türünü metin olarak döndürür (örn. "Exam", "Homework", "Project").
     */
    virtual std::string getTypeName() const = 0;
};

#endif // ASSESSMENT_H
