/**
 * @file LetterGrading.h
 * @brief Standart AA–FF harf notu tablosunu uygulayan notlandırma politikası.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef LETTER_GRADING_H
#define LETTER_GRADING_H

#include "GradingPolicy.h"

/**
 * @brief AA, BA, BB, CB, CC, DC, DD, FD, FF harf notu stratejisi.
 */
class LetterGrading : public GradingPolicy {
public:
    LetterGrading() = default;
    ~LetterGrading() override = default;

    /**
     * @brief İki ondalığa yuvarlanmış ortalamaya göre harf notu döndürür.
     *        passed değeri false ise ortalama ne olursa olsun "FF" döner.
     */
    std::string letterFor(double average, bool passed) const override;

    std::string getName() const override;
};

#endif // LETTER_GRADING_H
