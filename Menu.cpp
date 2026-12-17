/**
 * @file Menu.cpp
 * @brief Menu soyut temel sınıfının döngü ve güvenli girdi yardımcıları gerçeklemesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#include "Menu.h"
#include "Exceptions.h"

#include <iostream>
#include <limits>
#include <sstream>

bool Menu::readInt(const std::string& prompt, int& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false; // EOF
        }
        std::istringstream iss(line);
        int val = 0;
        char extra = '\0';
        if (iss >> val && !(iss >> extra)) {
            outValue = val;
            return true;
        }
        std::cout << "Hata: Lutfen gecerli bir tam sayi giriniz.\n";
    }
}

bool Menu::readDouble(const std::string& prompt, double& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false; // EOF
        }
        std::istringstream iss(line);
        double val = 0.0;
        char extra = '\0';
        if (iss >> val && !(iss >> extra)) {
            outValue = val;
            return true;
        }
        std::cout << "Hata: Lutfen gecerli bir sayisal deger giriniz.\n";
    }
}

bool Menu::readString(const std::string& prompt, std::string& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        std::istringstream iss(line);
        std::string token;
        if (iss >> token) {
            outValue = token;
            return true;
        }
        std::cout << "Hata: Bos deger girilemez.\n";
    }
}

bool Menu::readLine(const std::string& prompt, std::string& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        if (!line.empty()) {
            outValue = line;
            return true;
        }
        std::cout << "Hata: Bos metin girilemez.\n";
    }
}

void Menu::run() {
    bool running = true;
    while (running) {
        displayOptions();
        int choice = 0;
        if (!readInt("Seciminiz: ", choice)) {
            // Girdi akışı sona erdiyse (EOF) menüden güvenli çık
            break;
        }

        try {
            running = handleChoice(choice);
        } catch (const CourseSystemException& ex) {
            std::cout << "Hata: " << ex.what() << "\n";
        } catch (const std::exception& ex) {
            std::cout << "Beklenmeyen hata: " << ex.what() << "\n";
        }
    }
}
