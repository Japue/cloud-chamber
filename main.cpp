#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>

#include "calibration.h"
#include "output.h"


const int thickness = 1;


int main(int argc, char* argv[]) {
	const int cam_number = std::stoi(argv[1]);

	// calibration
	std::optional<cv::Rect> rect = calibrate(cam_number, thickness);
	if (!rect) {
		std::cerr << "calibration failed \n";
		return -1;
	}
	cv::Range row_range(rect -> y, rect -> y + rect -> height);
	cv::Range col_range(rect -> x, rect -> x + rect -> width);

	// initialization
	cv::Mat frame;
	cv::VideoCapture cap;
	cap.open(cam_number);
	cv::namedWindow("Feed");

	if (!cap.isOpened()) {
		std::cerr << "Unable to open camera\n";
        return -1;
    }

	std::cout << "Start grabbing" << '\n' << "Press q to terminate" << '\n';
	int k = 0;
	while(k != 'q') {
		cap.read(frame);
		if (frame.empty()) {
			std::cerr << "blank frame grabbed \n";
			cv::destroyWindow("Feed");
			return -1;
    	}

		// crop the image then convert to grayscale to make the predictions, then convert back to BGR for drawing the classification
		cv::Mat cropped = frame(row_range, col_range);
		cv::Mat gray;
		cv::Mat feed;
		cv::cvtColor(cropped, gray, cv::COLOR_BGR2GRAY);
		cv::cvtColor(gray, feed, cv::COLOR_GRAY2BGR);

		// output drawing
		Output output(
			{1}, 
			{
				{cv::Point(20, 20), cv::Point(50, 50)}
			}
		);
		draw_output(feed, output, thickness);

		cv::imshow("Feed", feed);

		// event handling
		k = cv::waitKey(5);
	}
	cap.release();
	cv::destroyAllWindows();
	return 0;
}
