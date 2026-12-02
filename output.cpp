#include "output.h"
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>


void draw_output(cv::Mat& frame, Output& output, const int thickness) {
	cv::Scalar green(0, 255, 0);
	for (int i = 0; i < output.classification.size(); i++) {
		int particle = output.classification.at(i);
		std::vector<cv::Point> rec_points = output.points.at(i);

		cv::rectangle(frame, rec_points.at(0), rec_points.at(1), green, thickness);
	}
}
