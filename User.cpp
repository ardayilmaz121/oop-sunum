/**
 * @file User.cpp
 * @brief User soyut temel sınıfının gerçeklemesi.
 * @author Arda Yılmaz
 * @date 17.12.2026
 */

#include "User.h"
#include "Exceptions.h"

User::User(int userID,
           const std::string& name,
           const std::string& username,
           const std::string& password)
    : userID(userID),
      name(name),
      username(username),
      password(password) {
    if (name.empty() || username.empty() || password.empty()) {
        throw CourseSystemException("Kullanici adi, isim ve sifre bos olamaz.");
    }
}

User::~User() = default;

int User::getID() const {
    return userID;
}

std::string User::getName() const {
    return name;
}

std::string User::getUsername() const {
    return username;
}

bool User::checkAccount(const std::string& user, const std::string& pass) const {
    return (username == user) && (password == pass);
}
