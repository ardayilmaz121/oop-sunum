/**
 * @file User.h
 * @brief Sisteme giriş yapan tüm kullanıcılar için soyut temel sınıf (Abstract Base Class).
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#ifndef USER_H
#define USER_H

#include <string>

class Department;

/**
 * @brief Kullanıcı hiyerarşisinin soyut temel sınıfı (Student ve Instructor).
 */
class User {
private:
    int userID;           // Benzersiz kullanıcı kimliği (öğrenciler için öğrenci numarası)
    std::string name;     // Kullanıcının ad soyadı
    std::string username; // Giriş kullanıcı adı
    std::string password; // Giriş şifresi

public:
    /**
     * @brief User kurucusu.
     */
    User(int userID,
         const std::string& name,
         const std::string& username,
         const std::string& password);

    /**
     * @brief Soyut temel sınıf için sanal yıkıcı.
     */
    virtual ~User();

    // Rutin getter fonksiyonları
    int getID() const;
    std::string getName() const;
    std::string getUsername() const;

    /**
     * @brief Verilen kullanıcı adı ve şifrenin bu hesaba ait olup olmadığını doğrular.
     */
    bool checkAccount(const std::string& user, const std::string& pass) const;

    /**
     * @brief Kullanıcının rolünü döndürür ("Student" veya "Instructor").
     */
    virtual std::string getRole() const = 0;

    /**
     * @brief Kullanıcının rolüne özel menüyü görüntüler ve işlemleri yürütür.
     */
    virtual void showMenu(Department& dept) = 0;

    /**
     * @brief Kullanıcının özelliklerini ekrana yazdırır.
     */
    virtual void printProperties() const = 0;
};

#endif // USER_H
