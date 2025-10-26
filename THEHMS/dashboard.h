#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QDialog>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "admininfo.h"
/*
Working on the User Dashboard and

*/

namespace Ui {
class Dashboard;
}

class Dashboard : public QDialog
{
    Q_OBJECT

public:
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard();

private slots:
 void on_btn_Dashboard_NavButtons_clicked(const QString &navItems); //For Dashboard Nav Buttons

private:

    Ui::Dashboard *ui;
    AdminInfo *ptrAdminInfo;
    QLabel *headerLabel;
    QLabel *footerLabel;
    QFrame *NavFrame;
    QVBoxLayout *NavLayout;
};

#endif // DASHBOARD_H
