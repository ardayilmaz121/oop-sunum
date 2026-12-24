/**
 * @file Templates.h
 * @brief Proje genelinde ID tabanlı arama, listeleme ve filtreleme için genel amaçlı C++ şablonları (Templates).
 * @author Ahmet Özdemir
 * @date 17.12.2026
 */

#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <iostream>
#include <vector>

/**
 * @brief İşaretçi vektörü içinde getID() metodu üzerinden ID tabanlı arama yapar.
 * @tparam T getID() metoduna sahip sınıf (örn. User).
 * @return Eşleşen nesnenin işaretçisi, bulunamazsa nullptr.
 */
template <typename T>
T* findByID(std::vector<T*>& items, int id) {
    for (T* item : items) {
        if (item != nullptr && item->getID() == id) {
            return item;
        }
    }
    return nullptr;
}

template <typename T>
const T* findByID(const std::vector<T*>& items, int id) {
    for (const T* item : items) {
        if (item != nullptr && item->getID() == id) {
            return item;
        }
    }
    return nullptr;
}

/**
 * @brief Değer vektörü içinde getID() metodu üzerinden ID tabanlı arama yapar.
 * @tparam T getID() metoduna sahip sınıf (örn. Course).
 * @return Eşleşen nesnenin işaretçisi, bulunamazsa nullptr.
 */
template <typename T>
T* findByID(std::vector<T>& items, int id) {
    for (T& item : items) {
        if (item.getID() == id) {
            return &item;
        }
    }
    return nullptr;
}

template <typename T>
const T* findByID(const std::vector<T>& items, int id) {
    for (const T& item : items) {
        if (item.getID() == id) {
            return &item;
        }
    }
    return nullptr;
}

/**
 * @brief İşaretçi vektöründeki tüm nesnelerin printProperties() metodunu çağırır.
 */
template <typename T>
void printAllProperties(const std::vector<T*>& items) {
    if (items.empty()) {
        std::cout << "Listelenecek kayit bulunmamaktadir.\n";
        return;
    }
    for (const T* item : items) {
        if (item != nullptr) {
            item->printProperties();
        }
    }
}

/**
 * @brief Değer vektöründeki tüm nesnelerin printProperties() metodunu çağırır.
 */
template <typename T>
void printAllProperties(const std::vector<T>& items) {
    if (items.empty()) {
        std::cout << "Listelenecek kayit bulunmamaktadir.\n";
        return;
    }
    for (const T& item : items) {
        item.printProperties();
    }
}

/**
 * @brief Değer vektöründe belirli bir koşulu sağlayan öğelerin işaretçilerini döndürür.
 */
template <typename T, typename Predicate>
std::vector<T*> filterPointers(std::vector<T>& items, Predicate pred) {
    std::vector<T*> result;
    for (T& item : items) {
        if (pred(item)) {
            result.push_back(&item);
        }
    }
    return result;
}

template <typename T, typename Predicate>
std::vector<const T*> filterConstPointers(const std::vector<T>& items, Predicate pred) {
    std::vector<const T*> result;
    for (const T& item : items) {
        if (pred(item)) {
            result.push_back(&item);
        }
    }
    return result;
}

#endif // TEMPLATES_H
