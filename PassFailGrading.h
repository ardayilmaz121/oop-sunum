/**
 * @file PassFailGrading.h
 * @brief Geçti/Kaldı (YT/YZ) notlandırma politikası.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef PASS_FAIL_GRADING_H
#define PASS_FAIL_GRADING_H

#include "GradingPolicy.h"

/**
 * @brief Ortalama >= 60 ve passed == true ise YT (Yeterli), aksi halde YZ (Yetersiz) verir.
 */
class PassFailGrading : public GradingPolicy {
public:
    PassFailGrading() = default;
    ~PassFailGrading() override = default;

    std::string letterFor(double average, bool passed) const override;
    std::string getName() const override;
};

#endif // PASS_FAIL_GRADING_H
