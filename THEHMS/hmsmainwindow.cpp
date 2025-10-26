#include "hmsmainwindow.h"
#include "./ui_hmsmainwindow.h"
#include <QVBoxLayout>
#include "QHBoxLayout"
#include "QMessageBox"
#include "QPushButton"
#include "QLabel"
#include "QFrame"
#include <QPixmap>
#include <QPalette>

/*
 * Final Year Project: Hostel Management System
 * Author: Sandra Kamfwa
 * Institution: Lusaka Business and Technical College
 */

HMSMainWindow::HMSMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::HMSMainWindow)
{

    ui->setupUi(this);
    this->setWindowTitle("v1.0");
    pointerLogin = new Login();


    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Create a central widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);


    // Create a main layout
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);


    // Create a side navigation frame
    QFrame *sideNavFrame = new QFrame(this);
    sideNavFrame->setFrameShape(QFrame::StyledPanel);
    sideNavFrame->setFixedWidth(200); // Seting a fixed width for the side nav

    QVBoxLayout *sideNavLayout = new QVBoxLayout(sideNavFrame);

    // Create buttons for side navigation
    QPushButton *btnClose = new QPushButton("❌ Close", this);
    QPushButton *btnLogin = new QPushButton("🔐 Login",this);

    // Set styles for buttons
    btnClose->setStyleSheet("font-size: 18px; padding: 10px; background-color: rgb(81, 81, 121); border: none; border-radius: 5px;");
    btnLogin->setStyleSheet("font-size: 18px; padding: 10px; background-color: rgb(81, 81, 121); color: white; border: none; border-radius: 5px;");

    // Set cursor for buttons
    btnClose->setCursor(Qt::PointingHandCursor);
    btnLogin->setCursor(Qt::PointingHandCursor);

    // Connect the login button to the slot
    connect(btnLogin, &QPushButton::clicked, this, &HMSMainWindow::loginbutton_Clicked);
    connect(btnClose, &QPushButton::clicked, this, &HMSMainWindow::close);

    // Adding buttons to the side navigation layout
    sideNavLayout->addWidget(btnClose);
    sideNavLayout->addWidget(btnLogin);
    sideNavLayout->addStretch(); // Push buttons to the top

    //////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Creating a header
    QLabel *headingLabel = new QLabel("Lusaka Business and Technical College Hostel Management System", this);
    headingLabel->setAlignment(Qt::AlignCenter);
    headingLabel->setStyleSheet("font-size: 20px; font-weight: bold; padding: 10px; color:");
    //////////////////////////////////////////////////////////////////////////////////////////////////////////


    QLabel *BodyLabel = new QLabel(" ", this);
    BodyLabel->setStyleSheet("background-color: #2E86C1; color: white; font-size: 20px; padding: 15px;");
    sideNavFrame->setStyleSheet("background-color: #2E86C1; color: white; font-size: 20px; padding: 15px;");
    BodyLabel->setAlignment(Qt::AlignTop);
    QPixmap bodyLabelPixmap("C:/THEHMS/THEHMS/BackImage1"); // Path to background
    BodyLabel->setPixmap(bodyLabelPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
    BodyLabel->setScaledContents(true); // Ensuring the pixmap scales with the label
    BodyLabel->setAttribute(Qt::WA_TransparentForMouseEvents); // Allow mouse events to pass through

    /////////////////////////////////////////////////////////////////////////////////////////////////////
    QLabel *footer = new QLabel("© 2025 Lusaka Business and Technical College. All rights reserved. Developed by Sandra Kamfwa");
    footer->setAlignment(Qt::AlignCenter);
    footer->setStyleSheet("color: grey; font-size: 20px; font-weight: bold; padding: 10px; margin: 10px;");

    /////////////////////////////////////////////////////////////////////////////////////////////////////


    // Adding a side navigation and header to the main layout
    mainLayout->addWidget(sideNavFrame); // Side navigation on the left
    QVBoxLayout *contentLayout = new QVBoxLayout(); // Creating a layout for the content area
    contentLayout->addWidget(headingLabel);
    contentLayout->addWidget(BodyLabel);
    contentLayout->addWidget(footer);
    mainLayout->addLayout(contentLayout); // Adding content layout to the main layout

}

HMSMainWindow::~HMSMainWindow()
{
    delete ui;
}

void HMSMainWindow::loginbutton_Clicked()
{
    pointerLogin->show();
}
