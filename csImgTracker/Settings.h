#pragma once

#include "VideoReader.h"

#include <QString>

// The settings of the user: csImgTracker.json in the folder of the user for the settings of applications (Windows:
// %LOCALAPPDATA%/csImgTracker, macOS: ~/Library/Preferences/csImgTracker, Linux: ~/.config/csImgTracker), read at the
// start, written at each change. The file:
//
//   {
//     "version": 1,
//     "videoReader": "automatic"
//   }
//
// "version" is the version of the format. A file of an older format is converted when read (upgradeFrom); a file of a
// newer format (a newer csImgTracker) is read for what this version knows and never written, so the newer settings are
// kept. A new format adds its conversion, from the previous one, and increments kVersion.
//
// "videoReader": "automatic" or OpenCV's name of a reader ("FFMPEG", "MSMF", "AVFOUNDATION", "GSTREAMER",
// "CV_MJPEG").
class Settings {
public:
  static constexpr int kVersion = 1;

  // the settings at path; the defaults when the file does not exist, or cannot be read (problem())
  explicit Settings(QString path);

  // csImgTracker.json in the folder of the user for the settings of applications
  static QString defaultPath();

  const QString &path() const { return m_path; }
  // what went wrong reading or writing the file (empty: nothing)
  const QString &problem() const { return m_problem; }

  VideoReaderChoice videoReader() const { return m_videoReader; }
  // changes the reader and writes the file: false when it could not be written (problem())
  bool setVideoReader(VideoReaderChoice reader);

private:
  bool save();

  QString m_path;
  QString m_problem;
  // false for a file of a newer format, or a file not read: it is not overwritten
  bool m_writable = true;
  VideoReaderChoice m_videoReader;
};
