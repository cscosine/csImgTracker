#pragma once

#include <QDialog>
#include <QDialogButtonBox>
#include <QStyle>

class QAbstractButton;

// A message of the application, in place of QMessageBox (fixed size, its own line breaks): resizable, the headline in
// bold over the detail, both wrapped to the width of the dialog and selectable (e.g. a path), then the buttons.
class MessageDialog : public QDialog {
  Q_OBJECT

public:
  MessageDialog(QWidget *parent, QStyle::StandardPixmap icon, const QString &headline, const QString &detail);

  // a button; a reject role button closes the dialog as Esc does
  QPushButton *addButton(const QString &text, QDialogButtonBox::ButtonRole role);
  QPushButton *addButton(QDialogButtonBox::StandardButton button);
  // the button clicked (nullptr: closed by Esc or the window)
  QAbstractButton *clickedButton() const { return m_clicked; }

protected:
  // the height follows the width: the wrapped text always shown whole
  void resizeEvent(QResizeEvent *event) override;
  // the first size, once the style and fonts it is drawn with are applied: the text wrapped at kTextWidth
  void showEvent(QShowEvent *event) override;

private:
  QDialogButtonBox *m_buttons = nullptr;
  QAbstractButton *m_clicked = nullptr;
  bool m_sized = false;
  int m_firstWidth = 0;
};

// A question before an action that loses something: the question, what it loses, the action (e.g. "Quit") and Cancel,
// the default (Enter and Esc cancel). true: the action chosen.
bool confirmAction(QWidget *parent, const QString &question, const QString &detail, const QString &action);

// An error: the first line of message as the headline, the other lines as the detail; Close.
void showErrorMessage(QWidget *parent, const QString &message);

// "1 tracked point", "3 tracked points"
QString trackedPoints(int count);
