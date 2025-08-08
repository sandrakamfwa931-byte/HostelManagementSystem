#include "hmsmainwindow.h"
#include "./ui_hmsmainwindow.h"
#include "QPushButton"

/*
This is for my final year project:: Sandra Kamfwa

*/
HMSMainWindow::HMSMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::HMSMainWindow)
{
    ui->setupUi(this);
    pointerLogin = new Login();

    setWindowTitle("v1.0");


    /////////////////////////////////////////

    //creating Test buttons for my login page
    QPushButton *btnLogin = new QPushButton("login button",this);

    //add Styling to my button

    btnLogin->setStyleSheet("font-size:13px; padding: 10px; background-color:blue; color:white; border-radius:6px;");

    //connect my button to the slot
    connect(btnLogin, &QPushButton::clicked, this, &HMSMainWindow::loginbutton_Clicked);

}

HMSMainWindow::~HMSMainWindow()
{
    delete ui;
}
void HMSMainWindow::loginbutton_Clicked(){
    pointerLogin->show();
}
