#include "hmsmainwindow.h"
#include "./ui_hmsmainwindow.h"

/*
This is for my final year project:: Sandra Kamfwa

*/
HMSMainWindow::HMSMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::HMSMainWindow)
{
    ui->setupUi(this);
}

HMSMainWindow::~HMSMainWindow()
{
    delete ui;
}
