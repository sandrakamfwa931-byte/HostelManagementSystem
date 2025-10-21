#include "admininfo.h"
#include "ui_admininfo.h"

AdminInfo::AdminInfo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AdminInfo)
{
    ui->setupUi(this);
}

AdminInfo::~AdminInfo()
{
    delete ui;
}

void AdminInfo::on_btn_adminInfo_Back_clicked(){

}

