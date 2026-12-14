#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main(int, char**){
    Mat frame;

    VideoCapture cap;

    //Basic camera settings
    int device = 0;
    int apiID = cv::CAP_ANY;

    cap.open(device, apiID);
    if(!cap.isOpened()) {
        cerr << "ERROR! Unable to open camera\n";
        return -1;
    }

    cout << "Start grabbing, press any key to terminate\n";

    for(;;){
        cap.read(frame);
        if(frame.empty()) {
            cerr << "ERROR! blank frame grabbed\n";
            break;
        }

        imshow("Live", frame);

        if(waitKey(5) >= 0)
            break;
    }
    return 0;
}