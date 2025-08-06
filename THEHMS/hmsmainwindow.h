#ifndef HMSMAINWINDOW_H
#define HMSMAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class HMSMainWindow;
}
QT_END_NAMESPACE

class HMSMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    HMSMainWindow(QWidget *parent = nullptr);
    ~HMSMainWindow();

private:
    Ui::HMSMainWindow *ui;
};
#endif // HMSMAINWINDOW_H
