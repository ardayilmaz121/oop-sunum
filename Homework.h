/*
 file: Homework.h
 brief: Belirli bir üst puan (maxScore) üzerinden notlandırılan ödev sınıfı.
 author: Emir Ali BALCI
 date: 17.12.2026
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

/*
 Assesment sınıfının alt sınıfı olan Homework sınıfı.
 */
class Homework : public Assessment {
private:
    double maxScore; // Ödevin en yüksek notu.

public:
    /*
     Homework constructor..
     */
    Homework(const std::string& name, double weight, double maxScore);

    ~Homework() override = default;

    // Assessment sanal metotlarının gerçeklemeleri
    double getMaxScore() const override;
    double contribution(double score) const override;
    Assessment* clone() const override;
    std::string getTypeName() const override;
};

#endif 
