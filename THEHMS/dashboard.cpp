#include "dashboard.h"
#include <QPixmap>
#include <QSpacerItem>
#include <QSizePolicy>

Dashboard::Dashboard(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("LBTC Hostel Management System");
   setFixedSize(800, 600);
    //this->showFullScreen();
    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Header
    headerLabel = new QLabel("Lusaka Business and Technical College - Hostel Management System", this);
    headerLabel->setStyleSheet("background-color: #2E86C1; color: white; font-size: 18px; padding: 10px;");
    headerLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(headerLabel);

    // Center layout
    QHBoxLayout *centerLayout = new QHBoxLayout();

    // Center image
    centerImage = new QLabel(this);
    centerImage->setPixmap(QPixmap("C:/THEHMS/THEHMS/BackImage1").scaled(400, 400, Qt::KeepAspectRatio));
    centerImage->setAlignment(Qt::AlignCenter);
    centerLayout->addWidget(centerImage);


    // Right-side navigation
    rightNavFrame = new QFrame(this);
    rightNavFrame->setFixedWidth(200);
    rightNavFrame->setStyleSheet("background-color: #F2F3F4;");

    rightNavLayout = new QVBoxLayout(rightNavFrame);

    QStringList navItems = {
        "🏠 Dashboard",
        "📝 Student Records",
        "🛏️ Room Allocation",
        "📅 Booking Calendar",
        "💳 Payments",
        "⚙️ Settings",
        "Back"
    };

    for (const QString &item : navItems) {
        QPushButton *btn = new QPushButton(item, this);
        btn->setStyleSheet("padding: 10px; font-size: 14px;");
        rightNavLayout->addWidget(btn);
    }

    rightNavLayout->addStretch();
    centerLayout->addWidget(rightNavFrame);

    mainLayout->addLayout(centerLayout);

    // Footer
    footerLabel = new QLabel("© 2025 LBTC Hostel Management System. All rights reserved.", this);
    footerLabel->setStyleSheet("background-color: #2E86C1; color: white; font-size: 12px; padding: 5px;");
    footerLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(footerLabel);
}

Dashboard::~Dashboard()
{

    // No UI pointer to delete since we built it manually
}
