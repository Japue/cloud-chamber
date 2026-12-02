#pragma once

#include <opencv2/core.hpp>
#include <vector>

struct Output {
	std::vector<int> classification;
	std::vector<std::vector<cv::Point>> points;

	Output() : classification ({}), points ({{}}) {}
	Output(std::vector<int> classification_, std::vector<std::vector<cv::Point>> points_) : classification (classification_), points (points_) {}
};

void draw_output(cv::Mat& frame, Output& output, const int thickness);
