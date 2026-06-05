#include "task2.h"
#include <iostream>

// Создаём таблицу на 10 позиций
HashTable::HashTable() : tableSize(10) {
    table.resize(tableSize);
}

// Добавление товара
void HashTable::add(const std::string& product, double price) {
    size_t index = customHash(product);
    
    // Проверяем нет ли уже такого товара
    for (auto& node : table[index]) {
        if (node.product == product) {
            std::cout << "Product already exists, updating price" << std::endl;
            node.price = price;
            return;
        }
    }
    
    // Если не нашли, то добавляем
    table[index].push_back(Node(product, price));
    std::cout << "Product \"" << product << "\" added (price: " << price << ")" << std::endl;
}

// Поиск товара
bool HashTable::find(const std::string& product, double& outPrice) {
    size_t index = customHash(product);
    
    for (const auto& node : table[index]) {
        if (node.product == product) {
            outPrice = node.price;
            return true;
        }
    }
    return false;
}

// Удаление товара
bool HashTable::remove(const std::string& product) {
    size_t index = customHash(product);
    auto& bucket = table[index];
    
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->product == product) {
            bucket.erase(it);
            std::cout << "Product \"" << product << "\" removed" << std::endl;
            return true;
        }
    }
    std::cout << "Product \"" << product << "\" not found" << std::endl;
    return false;
}

// Проверка на пустоту
bool HashTable::isEmpty() {
    for (const auto& bucket : table) {
        if (!bucket.empty()) {
            return false;
        }
    }
    return true;
}

// Размер таблицы
int HashTable::getSize() {
    int count = 0;
    for (const auto& bucket : table) {
        count += bucket.size();
    }
    return count;
}