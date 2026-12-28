#pragma once
#include "Visualizer.h"
#include <QMainWindow>
#include <csVisOpenGL/OrbitCameraController.hpp>

#include "opencv2/opencv.hpp"

#include "Common.h"
#include "Settings.h"

namespace Ui {
class Window;
}

struct VideoInfo {
  int numFrames;
  double fps;
  int width;
  int height;
};

class QTreeWidgetItem;

class Window : public QMainWindow {
  Q_OBJECT;

  std::unique_ptr<Ui::Window> ui;

  std::shared_ptr<Visualizer> vis;
  std::shared_ptr<csVisOpenGL::OrbitCameraController> m_cameraController;

  Settings m_settings;
  // --smoke: the automatic reader whatever the settings, errors printed (exit code 1) instead of shown
  bool m_smoke = false;

  std::unique_ptr<cv::VideoCapture> video;
  VideoInfo videoInfo;
  QString _videoName;
  QString _videoPath;
  // the reader of the video, and the readers tried before it that could not read it
  cv::VideoCaptureAPIs _videoReader = cv::CAP_ANY;
  QStringList _videoReaderFailures;
  std::map<int, TimestampAndPoints> _pointsPerFrame;
  std::map<int, QTreeWidgetItem *> _itemRootPerFrame;

  QImage _curimg;
  int _curFrame;
  double _curMsec;

  bool _first;
  int _rotated;

  void resetNoVideoData();

  void noVideoUpdate();
  void okVideoUpdate();
  // the controls of a video read (play, seek, view, its card), the points list kept
  void enableVideoControls();
  // the video not read by the reader of the settings: no frame shown, play, seek and view off; its points kept (list,
  // Copy, Save) until a reader of the settings reads it again
  void unreadVideoUpdate();
  // the error of a video no reader reads; with a reader chosen (not Automatic), offers the settings to choose another:
  // on Save, fileToOpen is opened (a video that could not be opened), else the open video read again
  void showReaderError(const QString &message, bool automatic, const QString &fileToOpen = QString());
  // the settings dialog; on Save of a change: fileToOpen opened if given, else the open video read again
  void editSettings(const QString &fileToOpen);

  void updateRotateCoord();
  void setSeekEnabled(bool enabled);
  void updatePlayButton(bool playing);
  void updateVideoInfoCard();
  void stopPlayback();
  void frameError(const QString &message, int shownFrame);
  void showError(const QString &message);
  // in the status bar: what is wrong in the settings (a reader not on this machine, a file not read)
  void reportSettingsProblems();
  // the video of _videoPath again, with the reader of the settings, at the same frame, the points kept; when that
  // reader cannot read it, the video stays unread (unreadVideoUpdate)
  void reopenVideo();
  // the capture opened in place of the current one, its properties read
  void useCapture(VideoOpening opening);
  void setDeleteIcon(QTreeWidgetItem *item, const QString &toolTip);
  void deleteItem(QTreeWidgetItem *item);
  int countPoints() const;

  QString trackedPoint2Text();
  Eigen::Vector2f toImageCoord(Eigen::Vector2f world);

  void closeEvent(QCloseEvent *e) override;
  bool eventFilter(QObject *obj, QEvent *e) override;

public:
  Window(QWidget *parent = 0);
  virtual ~Window();

  void on_imgDoubleClick(QMouseEvent &e);

  // open the video of filename, in place of the current one, with the reader of the settings: false when no reader
  // can read it (nothing changed; error says why)
  bool openVideo(const QString &filename, QString &error);
  // for --smoke: the automatic reader, errors printed and exit code 1
  void setSmoke();
  // the reader of the open video, and the readers skipped before it ("Motion JPEG (OpenCV), after AVFoundation: ...")
  QString videoReaderDescription() const;
  // the folder of the sample videos: data/ of the deployment, next to bin/, else the user's videos
  static QString defaultVideoDir();

public slots:

  void on_horizontalSlider_valueChanged(int n);

  void on_pushButtonRotateLeft_clicked();
  void on_pushButtonRotateRight_clicked();
  void on_pushButtonFit_clicked();

  void on_pushButtonPlay_clicked();
  void on_pushButtonPrev_clicked();
  void on_pushButtonNext_clicked();

  void on_pushButtonCopy_clicked();
  void on_pushButtonSave_clicked();

  void on_pushButtonOpen_clicked();
  void on_pushButtonAbout_clicked();
  void on_pushButtonSettings_clicked();

  void on_treeWidget_itemDoubleClicked(QTreeWidgetItem *item, int column);
  void on_treeWidget_itemClicked(QTreeWidgetItem *item, int column);
};
