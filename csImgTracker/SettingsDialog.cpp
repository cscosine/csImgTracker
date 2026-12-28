#include "SettingsDialog.h"

#include "MessageDialog.h"
#include "Settings.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <algorithm>

namespace {

// the data of the Automatic item of the list of readers (the others: their cv::VideoCaptureAPIs)
constexpr int kAutomatic = -1;

QLabel *note(const QString &text) {
  auto *label = new QLabel(text);
  label->setWordWrap(true);
  label->setTextInteractionFlags(Qt::TextSelectableByMouse);
  return label;
}

} // namespace

SettingsDialog::SettingsDialog(const Settings &settings, QWidget *parent) : QDialog(parent) {
  setWindowTitle("csImgTracker settings");

  m_reader = new QComboBox;
  m_reader->addItem("Automatic", kAutomatic);
  const std::vector<cv::VideoCaptureAPIs> available = availableVideoReaders();
  for (const cv::VideoCaptureAPIs reader : available) {
    m_reader->addItem(QString::fromStdString(videoReaderLabel(reader)), static_cast<int>(reader));
  }
  // a reader of the settings that is not on this machine stays in the list, so that Save does not change it unasked
  const VideoReaderChoice chosen = settings.videoReader();
  const bool chosenMissing = chosen && std::find(available.begin(), available.end(), *chosen) == available.end();
  if (chosenMissing) {
    m_reader->addItem(QString::fromStdString(videoReaderLabel(*chosen)) + " (not on this machine)",
                      static_cast<int>(*chosen));
  }
  m_initialReader = chosen;
  selectReader(chosen);

  auto *form = new QFormLayout;
  form->addRow("Video reader", m_reader);

  auto *layout = new QVBoxLayout(this);
  layout->addLayout(form);
  layout->addWidget(note("Automatic tries the readers of this machine in order and takes the first that decodes the "
                         "video. A reader chosen is used alone: when it cannot read a video, the error says so. On "
                         "Save, the open video is read again, at the same frame, the points kept."));
  if (chosenMissing) {
    layout->addWidget(note(QString("The reader %1 of the settings is not on this machine: choose another one.")
                               .arg(QString::fromStdString(videoReaderLabel(*chosen)))));
  }
  if (!settings.problem().isEmpty()) {
    layout->addWidget(note("Settings: " + settings.problem()));
  }
  layout->addWidget(note("Saved in " + settings.path()));

  auto *buttons =
      new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel | QDialogButtonBox::RestoreDefaults);
  connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
  connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
  connect(buttons->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked, this,
          [this] { selectReader(VideoReaderChoice()); });
  layout->addWidget(buttons);
}

VideoReaderChoice SettingsDialog::videoReader() const {
  const int value = m_reader->currentData().toInt();
  return value == kAutomatic ? VideoReaderChoice() : VideoReaderChoice(static_cast<cv::VideoCaptureAPIs>(value));
}

void SettingsDialog::reject() {
  if (videoReader() != m_initialReader &&
      !confirmAction(this, "Discard the changes?", "The changes of the settings are not saved.", "Discard")) {
    return;
  }
  QDialog::reject();
}

void SettingsDialog::selectReader(VideoReaderChoice reader) {
  const int index = reader ? m_reader->findData(static_cast<int>(*reader)) : 0;
  m_reader->setCurrentIndex(std::max(index, 0));
}
