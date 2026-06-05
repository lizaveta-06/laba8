#pragma once
#include <string>
#include <vector>
#include <list>

class HashTable {
private:
    struct Node {
        std::string product;
        double price;
        Node(const std::string& p, double pe) : product(p), price(pe) {}
    };
    
    int tableSize;
    std::vector<std::list<Node>> table;
    
    size_t customHash(const std::string& key) {
        size_t h = 0;
        const size_t base = 31;
        for (char i : key) {
            h = h * base + static_cast<size_t>(i);
        }
        return h % tableSize;
    }
    
public:
    HashTable();
    
    void add(const std::string& product, double price);
    bool find(const std::string& product, double& outPrice);
    bool remove(const std::string& product);
    bool isEmpty();
    int getSize();
};