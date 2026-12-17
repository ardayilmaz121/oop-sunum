/**
 * @file CourseStatus.cpp
 * @brief CourseStatus yardımcı fonksiyonunun gerçeklemesi.
 * @author Taha Berk AKCAN
 * @date 17.12.2026
 */

#include "CourseStatus.h"

std::string courseStatusToString(CourseStatus status) {
    switch (status) {
        case CourseStatus::Open:
            return "Acik";
        case CourseStatus::Grading:
            return "Not Girisi";
        case CourseStatus::Finalized:
            return "Kesinlesti";
        default:
            return "Bilinmiyor";
    }
}
