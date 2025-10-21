#ifndef ADMININFO_H
#define ADMININFO_H

#include <QDialog>

namespace Ui {
class AdminInfo;
}

class AdminInfo : public QDialog
{
    Q_OBJECT

public:
    explicit AdminInfo(QWidget *parent = nullptr);
    ~AdminInfo();

private slots:

    void on_btn_adminInfo_Back_clicked();
    //function declaration adminInfo back button
    void on_btn_adminInfo_Back_clicked();
private:
    Ui::AdminInfo *ui;
};

#endif // ADMININFO_H
