#include "task3.h"
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include <vector>
#include <iostream>

std::string sha256(const cv::Mat& image) {
    std::vector<uchar> buffer;
    cv::imencode(".bmp", image, buffer);
    
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(buffer.data(), buffer.size(), hash);

    std::stringstream ss;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    
    return ss.str();    
}

void modifyImage(cv::Mat& image) {
    if (image.empty()) {
        std::cout << "Image is empty" << std::endl;
        return;
    }
    
    // Меняем красный канал пикселя в позиции (25, 25)
    if (image.rows > 25 && image.cols > 25) {
        cv::Vec3b& pixel = image.at<cv::Vec3b>(25, 25);
        pixel[2] = (pixel[2] + 1) % 256;  // канал R (в BGR это индекс 2)
        std::cout << "Pixel (25,25) modified" << std::endl;
    } else {
        // Если картинка маленькая, меняем первый пиксель
        cv::Vec3b& pixel = image.at<cv::Vec3b>(0, 0);
        pixel[2] = (pixel[2] + 1) % 256;
        std::cout << "Pixel (0,0) modified" << std::endl;
    }
}