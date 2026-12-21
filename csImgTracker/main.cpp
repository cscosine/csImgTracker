#include "Style.h"
#include "Window.h"
#include <QApplication>
#include <QIcon>
#include <QMessageBox>
#include <QOpenGLContext>
#include <QOpenGLWidget>
#include <QTimer>

#include <cstdlib>
#include <iostream>

// --smoke: start, open the sample video of the deployment (data/, as a user
// does from the dialog), then after a while check that every OpenGL view got
// its context and end (exit code 0), else exit code 1; for the automatic runs
// of the deployed application (CI, a machine without the build). The process
// ends right after the check (std::_Exit, the output flushed): no teardown,
// which the software OpenGL of Mesa on Windows can hang at the unload of its
// threads, and nothing left to check.
static void checkAndQuit(const Window &window) {
  const auto views = window.findChildren<QOpenGLWidget *>();
  for (const QOpenGLWidget *view : views) {
    if (!view->isValid() || view->context() == nullptr) {
      std::cerr << "smoke: failed, no OpenGL context for " << view->objectName().toStdString() << std::endl;
      std::_Exit(1);
    }
  }
  const QSurfaceFormat format = views.isEmpty() ? QSurfaceFormat() : views.front()->format();
  std::cout << "smoke: ok, platform " << QApplication::platformName().toStdString() << ", " << views.size()
            << " OpenGL view(s), OpenGL " << format.majorVersion() << "." << format.minorVersion() << std::endl;
  std::_Exit(0);
}

int main(int argc, char *argv[]) {
  Q_INIT_RESOURCE(vis);
  Q_INIT_RESOURCE(icon);

  QApplication app(argc, argv);
  QApplication::setApplicationName("csImgTracker");
  QApplication::setApplicationVersion(CSIMGTRACKER_VERSION);
  applyAppStyle(app);

  // the icon of the windows (title bar, taskbar, macOS Dock), all its sizes
  QIcon icon;
  for (int size : {16, 24, 32, 48, 64, 128, 256}) {
    icon.addFile(QString(":/icon/csImgTracker-%1.png").arg(size), QSize(size, size));
  }
  QApplication::setWindowIcon(icon);

  Window window(nullptr);
  if (QApplication::arguments().contains("--smoke")) {
    window.setSmoke();
    // the video cs_deployment ships in data/ (CMakeLists.txt), opened from the
    // event loop, as from the dialog
    QTimer::singleShot(0, &app, [&app, &window] {
      const QString video = Window::defaultVideoDir() + "/big_buck_bunny_2m12s-2m22s.avi";
      std::cout << "smoke: opening the video " << video.toStdString() << std::endl;
      QString error;
      if (!window.openVideo(video, error)) {
        std::cerr << "smoke: failed, " << error.toStdString() << std::endl;
        std::_Exit(1);
      }
      std::cout << "smoke: the video opened by " << window.videoReaderDescription().toStdString() << std::endl;
      QTimer::singleShot(2000, &app, [&window] { checkAndQuit(window); });
    });
  }
  return app.exec();
}
