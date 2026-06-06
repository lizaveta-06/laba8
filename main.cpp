#include "task1.h"
#include "task2.h"
#include "task3.h"
#include <iostream>
#include <string>
#include <fstream>

int main() {
    votersList.clear();
    votersHashes.clear();
    duplicateCount = 0;
    
    enrolled("task.txt");
    
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "end") break;
        unenrolled(input);
    }
    
    std::cout << "\n-----------------------------------" << std::endl;
    std::cout << "Number of unique voters: " << votersList.size() << std::endl;
    std::cout << "Number of duplicates: " << duplicateCount << std::endl;
    std::cout << "\nList of voters:" << std::endl;
    for (const std::string& name : votersList) {
        std::cout << name << std::endl;
    }

    HashTable shop;
    double price;

    shop.add("cement", 350.50);
    shop.add("kirpich", 25.30);
    shop.add("pesok", 1200.00);
    shop.add("doska", 450.90);
    shop.add("kran", 5000.00);
    shop.add("gvozdi", 80.00);

    std::cout << "\nsearch 'cement': ";
    bool found = shop.find("cement", price);
    std::cout << (found ? "found" : "not found") << std::endl;
    std::cout << "price: " << price << std::endl;

    std::cout << "search 'oboi': ";
    found = shop.find("oboi", price);
    std::cout << (found ? "found" : "not found") << std::endl;

    std::cout << "remove 'kran': ";
    bool deleted = shop.remove("kran");
    std::cout << (deleted ? "success" : "error") << std::endl;

    std::cout << "remaining items: " << shop.getSize() << std::endl;
    std::cout << "table is empty? " << (shop.isEmpty() ? "yes" : "no") << std::endl;
    
    cv::Mat image = cv::imread("C:/laba8/cat.jpg", cv::IMREAD_COLOR); 
    if (!image.empty()) {
        std::ofstream out("out.txt");
        if (out.is_open()) {
            std::string hash1 = sha256(image);
            std::cout << "\nOriginal SHA256: " << hash1 << std::endl;
            out << "Original SHA256: " << hash1 << std::endl;

            modifyImage(image);

            std::string hash2 = sha256(image);
            std::cout << "After modification: " << hash2 << std::endl;
            out << "After modification: " << hash2 << std::endl;

            if (hash1 == hash2) {
                std::cout << "SHA256 is the same" << std::endl;
                out << "SHA256 is the same" << std::endl;
            } else {
                std::cout << "SHA256 is different" << std::endl;
                out << "SHA256 is different" << std::endl;
            }
            out.close();
        }
    } else {
        std::cerr << "Error: Cannot open image" << std::endl;
    }
    
    return 0;
}