/**
 * @file Menu.h
 * @brief Konsol menülerini nesne yönelimli olarak modelleyen soyut temel sınıf (Template Method Pattern).
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#ifndef MENU_H
#define MENU_H

#include <string>

/**
 * @brief Tüm konsol menülerinin (MainMenu, StudentMenu, InstructorMenu) ortak temel sınıfı.
 *
 * run() şablon metodu ortak menü döngüsünü ve hata yakalama akışını yönetir;
 * alt sınıflar yalnızca seçenekleri yazdırma (displayOptions) ve işleme (handleChoice) adımlarını belirler.
 */
class Menu {
protected:
    /**
     * @brief Menü başlığını ve seçeneklerini ekrana yazdırır.
     */
    virtual void displayOptions() const = 0;

    /**
     * @brief Kullanıcının seçimini işler.
     * @param choice Kullanıcının girdiği tam sayı seçim.
     * @return Menü çalışmaya devam edecekse true, çıkış/oturum kapatma ise false.
     */
    virtual bool handleChoice(int choice) = 0;

    // Güvenli konsol girdi yardımcıları
    static bool readInt(const std::string& prompt, int& outValue);
    static bool readDouble(const std::string& prompt, double& outValue);
    static bool readString(const std::string& prompt, std::string& outValue);
    static bool readLine(const std::string& prompt, std::string& outValue);

public:
    virtual ~Menu() = default;

    /**
     * @brief Menü etkileşim döngüsünü çalıştırır.
     */
    void run();
};

#endif // MENU_H
