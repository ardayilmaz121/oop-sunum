/**
 * @file MainMenu.h
 * @brief Uygulamanın ana giriş menüsünü yöneten menü nesnesi.
 * @author Ahmet Özdemir
 * @date 17.12.2026
 */

#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "Menu.h"

class Department;

/**
 * @brief Ana Menü (1. Giriş yap, 2. Dersleri listele, 3. Çıkış).
 */
class MainMenu : public Menu {
private:
    Department& department;

    void handleLogin();

protected:
    void displayOptions() const override;
    bool handleChoice(int choice) override;

public:
    explicit MainMenu(Department& department);
    ~MainMenu() override = default;
};

#endif // MAIN_MENU_H
