#pragma once
#include <opencv2/opencv.hpp>

namespace Tema {
    const int LARGURA = 960;
    const int ALTURA  = 720;

    const cv::Scalar ROSA_CHOQUE (180, 105, 255);
    const cv::Scalar ROSA_FORTE  (147,  20, 255);
    const cv::Scalar ROSA_CLARO  (203, 192, 255);
    const cv::Scalar ROSA_BEBE   (235, 225, 255);
    const cv::Scalar LILAS       (250, 170, 220);
    const cv::Scalar AMEIXA      ( 95,  25, 120); 
    const cv::Scalar DOURADO     ( 80, 215, 255);
    const cv::Scalar BRANCO      (255, 255, 255);

    const int FONTE_TITULO = cv::FONT_HERSHEY_SCRIPT_COMPLEX;
    const int FONTE_TEXTO  = cv::FONT_HERSHEY_DUPLEX;
}
