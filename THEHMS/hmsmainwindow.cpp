#include "hmsmainwindow.h"
#include "./ui_hmsmainwindow.h"
#include <QPushButton>
#include <QLabel>
#include <QPixmap>
#include <QHBoxLayout>
#include <QVBoxLayout>

/*
 * Final Year Project: Hostel Management System
 * Author: Sandra Kamfwa
 * Institution: Lusaka Business and Technical College
 */

HMSMainWindow::HMSMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::HMSMainWindow)
{
    setWindowTitle("v1.0");
    ui->setupUi(this);
    pointerLogin = new Login();

    setWindowTitle("Hostel Management System v1.0");

    // Central widget and main layout
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Side Navigation Panel
    QVBoxLayout *sideNavLayout = new QVBoxLayout();
    QPushButton *btnClose = new QPushButton("❌ Close");
    QPushButton *btnLogin = new QPushButton("🔐 Login");
    QPushButton *btnInfo = new QPushButton("ℹ️ Info");

    // Styling buttons for a modern look
    QString buttonStyle = "QPushButton { padding: 10px; font-weight: bold; border-radius: 5px; }";
    btnClose->setStyleSheet(buttonStyle + " QPushButton { background-color: #e74c3c; color: white; }");
    btnLogin->setStyleSheet(buttonStyle + " QPushButton { background-color: #3498db; color: white; }");
    btnInfo->setStyleSheet(buttonStyle + " QPushButton { background-color: #95a5a6; color: white; }");

    sideNavLayout->addWidget(btnLogin);
    sideNavLayout->addWidget(btnInfo);
    sideNavLayout->addStretch();
    sideNavLayout->addWidget(btnClose);

    // Center Content Area
    QVBoxLayout *centerLayout = new QVBoxLayout();
    QLabel *header = new QLabel("Welcome to Lusaka Business and Technical College\nHostel Management System");
    QLabel *imageLabel = new QLabel();
    QLabel *footer = new QLabel("© 2025 Lusaka Business and Technical College. All rights reserved.");

    header->setAlignment(Qt::AlignCenter);
    header->setStyleSheet("font-size: 18px; font-weight: bold; margin: 20px;");

    imageLabel->setPixmap(QPixmap("C:/THEHMS/THEHMS/BackImage1").scaled(400, 250, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);

    footer->setAlignment(Qt::AlignCenter);
    footer->setStyleSheet("color: gray; font-size: 12px; margin: 10px;");

    centerLayout->addWidget(header);
    centerLayout->addWidget(imageLabel);
    centerLayout->addStretch();
    centerLayout->addWidget(footer);

    // Assemble layouts
    mainLayout->addLayout(centerLayout, 3);
    mainLayout->addLayout(sideNavLayout, 1);

    setCentralWidget(centralWidget);

    // Connect button signals to slots
    connect(btnLogin, &QPushButton::clicked, this, &HMSMainWindow::loginbutton_Clicked);
    connect(btnClose, &QPushButton::clicked, this, &QMainWindow::close);
}

HMSMainWindow::~HMSMainWindow()
{
    delete ui;
}

void HMSMainWindow::loginbutton_Clicked()
{
    pointerLogin->show();
}
