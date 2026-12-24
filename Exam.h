/*
 file: Exam.h
 brief: 100 üzerinden notlandırılan ve isteğe bağlı (minScore) içeren sınav sınıfı.
 author: Emir Ali BALCI
 date: 17.12.2026
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

/*
  Assesment alt sınıf Exam sınıfı..
 */
class Exam : public Assessment {
private:
    double minScore; // Dersi geçmek için gereken en düşük sınav notu 

public:
    /*
     Exam constructor.
     */
    Exam(const std::string& name, double weight, double minScore = 0.0);

    ~Exam() override = default;

    double getMinScore() const;

    // Assessment virtual methodların tanıtımları.
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
    Assessment* clone() const override;
    std::string getTypeName() const override;
};

#endif 
