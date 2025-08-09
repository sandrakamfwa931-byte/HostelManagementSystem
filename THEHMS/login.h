#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "dashboard.h"

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

private slots:
    void on_btn_submit_login_clicked();

private:
    QLineEdit *lineEditUsername;
    QLineEdit *lineEditPassword;
    Dashboard *pointerDashboard;
};

#endif // LOGIN_H
