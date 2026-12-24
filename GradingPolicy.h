/*
 file: GradingPolicy.h
 brief: Ortalamayı harf notuna dönüştüren soyut notlandırma politikası (Strategy Pattern).
 author: Emir Ali BALCI
 date: 17.12.2026
 */

#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

/**
 * @brief Dersin notlandırma stratejisini tanımlayan soyut temel sınıf (Abstract Base Class).
 */
class GradingPolicy {
public:
    /*
      Sınıf için virtual destructor.
     */
    virtual ~GradingPolicy();

    /*
     Dersi geçip geçmediğini ve harf notunu döndürür
    */
    virtual std::string letterFor(double average, bool passed) const = 0;

    /*
      adını döndürür.
     */
    virtual std::string getName() const = 0;
};

#endif 
