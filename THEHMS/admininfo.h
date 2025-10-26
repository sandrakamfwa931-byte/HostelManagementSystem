#ifndef ADMININFO_H
#define ADMININFO_H
#include"mydb.h"
#include <QDialog>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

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

    void on_btn_submit_clicked();

    void on_btn_reset_clicked();

    void on_btn_view_data_clicked();

    void on_btn_update_clicked();

    void on_btn_delete_clicked();

private:
    //QSqlDatabase Object
    QSqlDatabase db;
    Ui::AdminInfo *ui;
    QLabel *headerLabel;
};

#endif // ADMININFO_H
