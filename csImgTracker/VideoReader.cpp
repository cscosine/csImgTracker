#include "VideoReader.h"

#include <opencv2/videoio/registry.hpp>

#include <algorithm>
#include <array>
#include <utility>

namespace {

// the backends of OpenCV that read video files (the others: cameras, image sequences)
constexpr std::array<cv::VideoCaptureAPIs, 5> kFileReaders{cv::CAP_FFMPEG, cv::CAP_GSTREAMER, cv::CAP_MSMF,
                                                           cv::CAP_AVFOUNDATION, cv::CAP_OPENCV_MJPEG};

} // namespace

std::vector<cv::VideoCaptureAPIs> availableVideoReaders() {
  std::vector<cv::VideoCaptureAPIs> readers;
  for (const cv::VideoCaptureAPIs reader : cv::videoio_registry::getStreamBackends()) {
    if (std::find(kFileReaders.begin(), kFileReaders.end(), reader) != kFileReaders.end() &&
        std::find(readers.begin(), readers.end(), reader) == readers.end() &&
        cv::videoio_registry::hasBackend(reader)) {
      readers.push_back(reader);
    }
  }
  return readers;
}

std::string videoReaderLabel(cv::VideoCaptureAPIs reader) {
  switch (reader) {
  case cv::CAP_FFMPEG:
    return "FFmpeg";
  case cv::CAP_MSMF:
    return "Media Foundation";
  case cv::CAP_AVFOUNDATION:
    return "AVFoundation";
  case cv::CAP_GSTREAMER:
    return "GStreamer";
  case cv::CAP_OPENCV_MJPEG:
    return "Motion JPEG (OpenCV)";
  default:
    return videoReaderName(reader);
  }
}

std::string videoReaderName(cv::VideoCaptureAPIs reader) { return cv::videoio_registry::getBackendName(reader); }

std::optional<cv::VideoCaptureAPIs> videoReaderFromName(const std::string &name) {
  for (const cv::VideoCaptureAPIs reader : cv::videoio_registry::getBackends()) {
    if (videoReaderName(reader) == name) {
      return reader;
    }
  }
  return std::nullopt;
}

namespace {

// the capture of the file by the reader, at its first frame; else why not
std::unique_ptr<cv::VideoCapture> openWith(const std::string &filename, cv::VideoCaptureAPIs reader,
                                           std::string &failure) {
  auto capture = std::make_unique<cv::VideoCapture>();
  if (!capture->open(filename, reader)) {
    failure = videoReaderLabel(reader) + ": could not open the file";
    return nullptr;
  }
  cv::Mat frame;
  if (!capture->read(frame) || frame.empty()) {
    failure = videoReaderLabel(reader) + ": opened the file, decoded no frame";
    return nullptr;
  }
  // back to the first frame: opened again, not a seek (which some readers do not do exactly)
  capture = std::make_unique<cv::VideoCapture>();
  if (!capture->open(filename, reader)) {
    failure = videoReaderLabel(reader) + ": could not open the file again";
    return nullptr;
  }
  return capture;
}

} // namespace

VideoOpening openVideoFile(const std::string &filename, VideoReaderChoice choice) {
  VideoOpening opening;
  const std::vector<cv::VideoCaptureAPIs> available = availableVideoReaders();
  std::vector<cv::VideoCaptureAPIs> readers;
  if (choice) {
    if (std::find(available.begin(), available.end(), *choice) == available.end()) {
      opening.failures.push_back(videoReaderLabel(*choice) + ": not on this machine");
      return opening;
    }
    readers.push_back(*choice);
  } else {
    readers = available;
  }
  for (const cv::VideoCaptureAPIs reader : readers) {
    std::string failure;
    auto capture = openWith(filename, reader, failure);
    if (capture) {
      opening.capture = std::move(capture);
      opening.reader = reader;
      return opening;
    }
    opening.failures.push_back(failure);
  }
  return opening;
}
