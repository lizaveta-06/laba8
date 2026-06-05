#pragma once
#include <opencv2/opencv.hpp>
#include <string>

std::string sha256(const cv::Mat& image);
void modifyImage(cv::Mat& image);