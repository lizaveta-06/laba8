#include "task1.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>

std::vector<std::string> votersList;
std::unordered_set<size_t> votersHashes;
size_t duplicateCount = 0;

std::string normalize(const std::string& s) {
    std::string result = s;
    
    while (!result.empty() && (result.back() == '\r' || result.back() == ' ')) {
        result.pop_back();
    }
    
    return result;
}
// Хэш-функция
size_t customHash(const std::string& surname) {
    std::string norm = normalize(surname);
    size_t hashValue = 0;
    const size_t base = 31;
    
    for (char character : norm) {
        hashValue = hashValue * base + static_cast<size_t>(character);
    }
    
    return hashValue;
}

void enrolled(const std::string& filepath) {
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filepath << std::endl;
        return;
    }

    std::string surname;
    while (std::getline(file, surname)) {
        surname = normalize(surname);
        
        if (!surname.empty()) {
            size_t hash = customHash(surname);
            
            if (votersHashes.find(hash) != votersHashes.end()) {
                duplicateCount++;
            } else {
                votersHashes.insert(hash);
                votersList.push_back(surname);
            }
        }
    }
    file.close();
}

void unenrolled(const std::string& surname) {
    std::string norm = normalize(surname);
    if (norm.empty()) return;
    
    size_t hash = customHash(norm);
    
    if (votersHashes.find(hash) != votersHashes.end()) {
        duplicateCount++;
    } else {
        votersHashes.insert(hash);
        votersList.push_back(norm);
    }
}