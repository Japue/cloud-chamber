#pragma once

#include <opencv2/core.hpp>
#include <optional>

std::optional<cv::Rect> calibrate(const int cam_number, const int thickness);
