/**
 * @file CourseStatus.h
 * @brief Dersin yaşam döngüsü durumlarını tanımlayan enum yapısı.
 * @author Taha Berk AKCAN
 * @date 17.12.2026
 */

#ifndef COURSE_STATUS_H
#define COURSE_STATUS_H

#include <string>

/**
 * @brief Ders durum makinesi: yalnızca ileri gider (Open -> Grading -> Finalized).
 */
enum class CourseStatus {
    Open,      // Kayıt, bırakma, değerlendirme ve politika değişikliğine açık
    Grading,   // Not girişi dönemi
    Finalized  // Ortalamalar ve harf notları kesinleşti, salt okunur
};

/**
 * @brief CourseStatus değerini okunabilir Türkçe metne çevirir.
 */
std::string courseStatusToString(CourseStatus status);

#endif // COURSE_STATUS_H
