#include "MessageDialog.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

namespace {

// the width the text is wrapped to at first; the dialog can be made wider or narrower
constexpr int kTextWidth = 380;

QLabel *textLabel(const QString &text) {
  auto *label = new QLabel(text);
  label->setTextFormat(Qt::PlainText);
  label->setWordWrap(true);
  label->setTextInteractionFlags(Qt::TextSelectableByMouse);
  label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
  return label;
}

} // namespace

MessageDialog::MessageDialog(QWidget *parent, QStyle::StandardPixmap icon, const QString &headline,
                             const QString &detail)
    : QDialog(parent) {
  setWindowTitle("csImgTracker");
  setSizeGripEnabled(true);

  auto *iconLabel = new QLabel;
  iconLabel->setPixmap(style()->standardIcon(icon).pixmap(32, 32));
  iconLabel->setAlignment(Qt::AlignTop);

  auto *headlineLabel = textLabel(headline);
  QFont bold = headlineLabel->font();
  bold.setBold(true);
  headlineLabel->setFont(bold);

  auto *text = new QVBoxLayout;
  text->addWidget(headlineLabel);
  if (!detail.isEmpty()) {
    text->addWidget(textLabel(detail));
  }
  text->addStretch(1);

  auto *top = new QHBoxLayout;
  top->addWidget(iconLabel);
  top->addLayout(text, 1);

  m_buttons = new QDialogButtonBox;
  connect(m_buttons, &QDialogButtonBox::clicked, this, [this](QAbstractButton *button) {
    m_clicked = button;
    if (m_buttons->buttonRole(button) == QDialogButtonBox::RejectRole) {
      reject();
    } else {
      accept();
    }
  });

  auto *layout = new QVBoxLayout(this);
  layout->addLayout(top, 1);
  layout->addWidget(m_buttons);

  setMinimumWidth(260);
  m_firstWidth = kTextWidth + iconLabel->sizeHint().width() + 2 * layout->contentsMargins().left() + 24;
}

void MessageDialog::showEvent(QShowEvent *event) {
  QDialog::showEvent(event);
  if (!m_sized) {
    m_sized = true;
    // after the layout of the first show settled (heightForWidth is right only then)
    QTimer::singleShot(0, this, [this] {
      const int height = heightForWidth(m_firstWidth);
      setMinimumHeight(0);
      resize(m_firstWidth, height > 0 ? height : sizeHint().height());
    });
  }
}

void MessageDialog::resizeEvent(QResizeEvent *event) {
  QDialog::resizeEvent(event);
  // a word-wrapped label does not make its window taller when it is narrowed: the window does it
  const int needed = heightForWidth(width());
  if (needed > 0 && minimumHeight() != needed) {
    setMinimumHeight(needed);
  }
}

QPushButton *MessageDialog::addButton(const QString &text, QDialogButtonBox::ButtonRole role) {
  return m_buttons->addButton(text, role);
}

QPushButton *MessageDialog::addButton(QDialogButtonBox::StandardButton button) { return m_buttons->addButton(button); }

bool confirmAction(QWidget *parent, const QString &question, const QString &detail, const QString &action) {
  MessageDialog dialog(parent, QStyle::SP_MessageBoxQuestion, question, detail);
  QPushButton *accept = dialog.addButton(action, QDialogButtonBox::AcceptRole);
  QPushButton *cancel = dialog.addButton(QDialogButtonBox::Cancel);
  accept->setAutoDefault(false);
  cancel->setDefault(true);
  cancel->setFocus();
  dialog.exec();
  return dialog.clickedButton() == accept;
}

void showErrorMessage(QWidget *parent, const QString &message) {
  const qsizetype end = message.indexOf('\n');
  MessageDialog dialog(parent, QStyle::SP_MessageBoxCritical, end < 0 ? message : message.left(end),
                       end < 0 ? QString() : message.mid(end + 1));
  dialog.addButton(QDialogButtonBox::Close)->setDefault(true);
  dialog.exec();
}

QString trackedPoints(int count) { return QString(count == 1 ? "%1 tracked point" : "%1 tracked points").arg(count); }
