/**
 * @file Exceptions.h
 * @brief Ders Kayıt ve Not Sistemi için özel istisna (exception) hiyerarşisi.
 * @author Emir Ali BALCI
 * @date 17.12.2026
 */

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

/**
 * @brief Sistem genelindeki tüm iş kuralı hatalarının temel sınıfı.
 */
class CourseSystemException : public std::runtime_error {
public:
    explicit CourseSystemException(const std::string& message)
        : std::runtime_error(message) {}
};

/**
 * @brief Geçersiz not değeri veya geçersiz değerlendirme indeksi hatası.
 */
class InvalidScoreException : public CourseSystemException {
public:
    explicit InvalidScoreException(const std::string& message)
        : CourseSystemException(message) {}
};

/**
 * @brief Değerlendirme ağırlığı (<= 0, toplam > 100 veya not girişinde != 100) hatası.
 */
class InvalidWeightException : public CourseSystemException {
public:
    explicit InvalidWeightException(const std::string& message)
        : CourseSystemException(message) {}
};

/**
 * @brief Dersin mevcut durumunda (Open/Grading/Finalized) izin verilmeyen işlem hatası.
 */
class InvalidCourseStateException : public CourseSystemException {
public:
    explicit InvalidCourseStateException(const std::string& message)
        : CourseSystemException(message) {}
};

/**
 * @brief Ders kaydı veya bırakma kuralları (kapasite, mükerrer kayıt, kredi sınırı) hatası.
 */
class EnrollmentException : public CourseSystemException {
public:
    explicit EnrollmentException(const std::string& message)
        : CourseSystemException(message) {}
};

/**
 * @brief Kullanıcı adı veya şifre doğrulama hatası.
 */
class AuthenticationException : public CourseSystemException {
public:
    explicit AuthenticationException(const std::string& message)
        : CourseSystemException(message) {}
};

/**
 * @brief Aranan ders, kullanıcı veya kayıt bulunamadığında fırlatılan hata.
 */
class NotFoundException : public CourseSystemException {
public:
    explicit NotFoundException(const std::string& message)
        : CourseSystemException(message) {}
};

/**
 * @brief Yetkisiz işlem (ör. öğretim elemanının başka bir hocanın dersine müdahalesi) hatası.
 */
class UnauthorizedException : public CourseSystemException {
public:
    explicit UnauthorizedException(const std::string& message)
        : CourseSystemException(message) {}
};

#endif // EXCEPTIONS_H
