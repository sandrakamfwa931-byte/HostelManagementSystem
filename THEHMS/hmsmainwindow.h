#ifndef HMSMAINWINDOW_H
#define HMSMAINWINDOW_H

#include <QMainWindow>
#include "login.h"
#include "dashboard.h"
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
private slots:

    void loginbutton_Clicked();

private:
    Ui::HMSMainWindow *ui;
    Login *pointerLogin;

};
#endif // HMSMAINWINDOW_H
