#include "task3.h"
#include <iostream>
#include <fstream>
#include <string>

int main() {
    // ЗАМЕНИТЕ ПУТЬ НА ВАШ
    cv::Mat image = cv::imread("C:/laba8/cat.jpg", cv::IMREAD_COLOR);
    
    if (image.empty()) {
        std::cerr << "Error: Cannot open image file" << std::endl;
        return -1;
    }

    // Создаём выходной файл
    std::ofstream out("out.txt");
    if (!out.is_open()) {
        std::cerr << "Error: Cannot create output file" << std::endl;
        return -2;
    }

    std::cout << "Image loaded" << std::endl;
    out << "Image loaded" << std::endl;

    // Вычисляем хэш исходного изображения
    std::string hash1 = sha256(image);
    std::cout << "Original SHA256: " << hash1 << std::endl;
    out << "Original SHA256: " << hash1 << std::endl;

    // Изменяем изображение
    modifyImage(image);

    // Вычисляем хэш изменённого изображения
    std::string hash2 = sha256(image);
    std::cout << "After modification: " << hash2 << std::endl;
    out << "After modification: " << hash2 << std::endl;

    // Сравниваем
    if (hash1 == hash2) {
        std::cout << "SHA256 is the same" << std::endl;
        out << "SHA256 is the same" << std::endl;
    } else {
        std::cout << "SHA256 is different" << std::endl;
        out << "SHA256 is different" << std::endl;
    }

    out.close();
    return 0;
}