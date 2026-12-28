#include "Settings.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>

#include <utility>

namespace {

const char *const kVersionKey = "version";
const char *const kVideoReaderKey = "videoReader";
const char *const kAutomatic = "automatic";

// Converts the settings of format version to version + 1. No conversion yet: version 1 is the first format. A new
// format adds its case here, e.g. a key renamed:
//   case 1: settings["reader"] = settings.take("videoReader"); break;
void upgradeFrom(int version, QJsonObject &settings) {
  (void)version;
  (void)settings;
}

} // namespace

Settings::Settings(QString path) : m_path(std::move(path)) {
  QFile file(m_path);
  if (!file.exists()) {
    return;
  }
  if (!file.open(QIODevice::ReadOnly)) {
    m_problem = QString("%1 cannot be read: %2").arg(m_path, file.errorString());
    m_writable = false;
    return;
  }
  QJsonParseError error{};
  const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);
  if (error.error != QJsonParseError::NoError || !document.isObject()) {
    m_problem = QString("%1 is not a JSON object (%2): the default settings, the file is kept")
                    .arg(m_path, error.error != QJsonParseError::NoError ? error.errorString() : "not an object");
    m_writable = false;
    return;
  }
  QJsonObject settings = document.object();
  const int version = settings.value(kVersionKey).toInt(0);
  if (version < 1) {
    m_problem = QString("%1 has no valid \"%2\": the default settings, the file is kept").arg(m_path, kVersionKey);
    m_writable = false;
    return;
  }
  if (version > kVersion) {
    m_problem = QString("%1 is of a newer csImgTracker (format %2, this one reads %3): its settings are used as far as "
                        "known and the file is not changed")
                    .arg(m_path)
                    .arg(version)
                    .arg(kVersion);
    m_writable = false;
  }
  for (int from = version; from < kVersion; ++from) {
    upgradeFrom(from, settings);
  }

  const QString reader = settings.value(kVideoReaderKey).toString(kAutomatic);
  if (reader != kAutomatic) {
    m_videoReader = videoReaderFromName(reader.toStdString());
    if (!m_videoReader) {
      m_problem = QString("%1: unknown video reader \"%2\", automatic").arg(m_path, reader);
    }
  }
}

QString Settings::defaultPath() {
  return QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + "/csImgTracker.json";
}

bool Settings::setVideoReader(VideoReaderChoice reader) {
  m_videoReader = reader;
  return save();
}

bool Settings::save() {
  if (!m_writable) {
    return false;
  }
  QJsonObject settings;
  settings[kVersionKey] = kVersion;
  settings[kVideoReaderKey] =
      m_videoReader ? QString::fromStdString(videoReaderName(*m_videoReader)) : QString(kAutomatic);

  if (!QDir().mkpath(QFileInfo(m_path).absolutePath())) {
    m_problem = QString("the folder of %1 cannot be made").arg(m_path);
    return false;
  }
  QSaveFile file(m_path);
  if (!file.open(QIODevice::WriteOnly) || file.write(QJsonDocument(settings).toJson()) < 0 || !file.commit()) {
    m_problem = QString("%1 cannot be written: %2").arg(m_path, file.errorString());
    return false;
  }
  m_problem.clear();
  return true;
}
