/*
 file: Assessment.h
 brief: Ders değerlendirme için Abstract Base Class.
 author Emir Ali BALCI
 date 17.12.2026
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

/*
 Exam, Homework ve Project gibi sınıfların ortak arayüzü.
 Polymorphism ve Template Method desenini (validateScore -> getMaxScore) kullanır.
 */
class Assessment {
private:
    std::string name; // Değerlendirmenin adı 
    double weight;    // Ortalamadaki ağırlık yüzdesi (> 0)

public:
    /*
     Assessment constructor.
     throws InvalidWeightException weight <= 0 ise.
     throws CourseSystemException name boş ise.
     */
    Assessment(const std::string& name, double weight);

    /*
     Temel sınıf için (virtual destructor).
     */
    virtual ~Assessment();

    
    std::string getName() const;
    double getWeight() const;

    /*
      Geçerli en yüksek puanı döndürür(pure virtual).
     */
    virtual double getMaxScore() const = 0;

    /*
     Verilen notun [0, getMaxScore()] aralığında olduğunu doğrular.
     */
    void validateScore(double score) const;

    /*
     Verilen notun ders ortalamasına katkısını hesaplar (pure virtual).
     */
    virtual double contribution(double score) const = 0;

    /*
     Notun değerlendirmenin alt sınırı geçip gecmedigini kontrol edip  döndürür.      
     */
    virtual bool isPassing(double score) const;

    /*
      Değerlendirme nesnesinin polimorfik kopyasını oluşturur.
     */
    virtual Assessment* clone() const = 0;

    /*
    Değerlendirme türünü metin olarak döndürür.
     */
    virtual std::string getTypeName() const = 0;
};

#endif 
