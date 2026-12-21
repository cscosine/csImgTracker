#pragma once

#include <opencv2/videoio.hpp>

#include <memory>
#include <optional>
#include <string>
#include <vector>

// The readers of the video files: OpenCV's backends that read a file on this machine (Windows: FFmpeg, Media
// Foundation; macOS: AVFoundation; Linux: FFmpeg, GStreamer; everywhere OpenCV's own Motion JPEG), and the choice of
// one of them. No reader chosen (std::nullopt): automatic, the readers in OpenCV's order, the first that decodes the
// video.
using VideoReaderChoice = std::optional<cv::VideoCaptureAPIs>;

// the readers present on this machine, in OpenCV's order for files
std::vector<cv::VideoCaptureAPIs> availableVideoReaders();

// the name shown to the user ("FFmpeg", "Media Foundation", ...)
std::string videoReaderLabel(cv::VideoCaptureAPIs reader);

// OpenCV's name of the reader ("FFMPEG", "MSMF", ...): the one written in the settings
std::string videoReaderName(cv::VideoCaptureAPIs reader);

// the reader of OpenCV's name, also when it is not present on this machine; std::nullopt when OpenCV has no such
// backend
std::optional<cv::VideoCaptureAPIs> videoReaderFromName(const std::string &name);

// A video opened: the capture at its first frame, the reader that reads it, and the readers tried before it that could
// not (automatic), each with why ("AVFoundation: opened the file, decoded no frame").
struct VideoOpening {
  std::unique_ptr<cv::VideoCapture> capture; // nullptr when no reader could read the video
  cv::VideoCaptureAPIs reader = cv::CAP_ANY;
  std::vector<std::string> failures;
};

// Opens the video file with the reader chosen, or automatically: a reader is taken only when it opens the file and
// decodes its first frame.
VideoOpening openVideoFile(const std::string &filename, VideoReaderChoice choice);
