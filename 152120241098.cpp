/**
 * @file test_kisi1.cpp
 * @brief Emir Ali BALCI modülü (Assessment hiyerarşisi, GradingPolicy hiyerarşisi ve Exceptions) birim testleri.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#include "Assessment.h"
#include "Exam.h"
#include "Exceptions.h"
#include "GradingPolicy.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

static bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

int main() {
    std::cout << "=== Kisi 1 Birim Testleri Basliyor ===\n";

    // 1. Exam testleri
    Exam midterm("Midterm", 30.0, 0.0);
    Exam finalExam("Final", 50.0, 40.0);
    assert(approxEqual(midterm.getMaxScore(), 100.0));
    assert(approxEqual(midterm.contribution(70.0), 21.0));
    assert(midterm.isPassing(0.0) == true);
    assert(finalExam.isPassing(39.99) == false);
    assert(finalExam.isPassing(40.0) == true);
    assert(approxEqual(finalExam.contribution(60.0), 30.0));

    // Geçersiz sınav notu istisnası
    bool threw = false;
    try {
        midterm.validateScore(101.0);
    } catch (const InvalidScoreException&) {
        threw = true;
    }
    assert(threw);

    // 2. Homework testleri
    Homework hw("Odev 1", 20.0, 10.0);
    assert(approxEqual(hw.getMaxScore(), 10.0));
    assert(approxEqual(hw.contribution(8.0), 16.0));
    assert(hw.isPassing(0.0) == true);

    threw = false;
    try {
        hw.validateScore(11.0);
    } catch (const InvalidScoreException&) {
        threw = true;
    }
    assert(threw);

    // 3. Project testleri (bonus dahil)
    Project proj("Donem Projesi", 40.0, 10.0);
    assert(approxEqual(proj.getMaxScore(), 110.0));
    assert(approxEqual(proj.contribution(110.0), 44.0));

    threw = false;
    try {
        proj.validateScore(-1.0);
    } catch (const InvalidScoreException&) {
        threw = true;
    }
    assert(threw);

    // 4. Geçersiz ağırlık istisnası
    threw = false;
    try {
        Exam badWeight("Bad", 0.0);
    } catch (const InvalidWeightException&) {
        threw = true;
    }
    assert(threw);

    // 5. Polymorphism testi (Assessment*)
    std::vector<Assessment*> items;
    items.push_back(midterm.clone());
    items.push_back(hw.clone());
    items.push_back(finalExam.clone());
    double pdfExampleAvg = items[0]->contribution(70.0)
                         + items[1]->contribution(8.0)
                         + items[2]->contribution(60.0);
    assert(approxEqual(pdfExampleAvg, 67.0));
    for (Assessment* a : items) {
        delete a;
    }

    // 6. LetterGrading testleri (yuvarlama ve baraj dahil)
    GradingPolicy* letter = new LetterGrading();
    assert(letter->letterFor(90.0, true) == "AA");
    assert(letter->letterFor(89.994, true) == "BA");
    assert(letter->letterFor(89.996, true) == "AA"); // 2 ondalığa yuvarlama -> 90.00
    assert(letter->letterFor(67.0, true) == "DC");
    assert(letter->letterFor(63.0, false) == "FF");  // Baraj başarısız -> FF
    assert(letter->letterFor(50.0, true) == "FD");
    assert(letter->letterFor(49.99, true) == "FF");
    delete letter;

    // 7. PassFailGrading testleri
    GradingPolicy* pf = new PassFailGrading();
    assert(pf->letterFor(60.0, true) == "YT");
    assert(pf->letterFor(59.99, true) == "YZ");
    assert(pf->letterFor(59.996, true) == "YT"); // Yuvarlama -> 60.00
    assert(pf->letterFor(85.0, false) == "YZ");  // Baraj başarısız -> YZ
    delete pf;

    std::cout << "=== Kisi 1 Tum Birim Testleri BASARIYLA GECTI ===\n";
    return 0;
}
