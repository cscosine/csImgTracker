#pragma once

#include "VideoReader.h"

#include <QDialog>

class QComboBox;
class Settings;

// The settings of csImgTracker, edited in the dialog only: Save closes it accepted (videoReader() is the choice),
// Cancel (or Esc, or closing the window) discards the changes, after asking when there are some; Restore Defaults puts
// the defaults in the dialog (saved by Save only). The dialog never writes the settings: the window does, on Save.
class SettingsDialog : public QDialog {
  Q_OBJECT

public:
  explicit SettingsDialog(const Settings &settings, QWidget *parent = nullptr);

  // the reader chosen in the dialog
  VideoReaderChoice videoReader() const;

  // asks before discarding changes
  void reject() override;

private:
  void selectReader(VideoReaderChoice reader);

  QComboBox *m_reader = nullptr;
  // the reader of the settings, when the dialog opened
  VideoReaderChoice m_initialReader;
};
