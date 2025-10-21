#include "dashboard.h"
#include "student.h"  // lowercase include name
#include <QPixmap>
#include <QSpacerItem>
#include <QSizePolicy>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>

Dashboard::Dashboard(QWidget *parent)
    : QDialog(parent)
{
    // 🔹 Allow full screen
   //this->showFullScreen();
    setWindowTitle("v1.0");


    // 🔹 Set background image
    this->setStyleSheet("QDialog {"
                        "background-image: url('C:/THEHMS/THEHMS/BackImage1.jpg');"
                        "background-repeat: no-repeat;"
                        "background-position: center;"
                        "background-size: cover;"
                        "}");


    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 🔹 Header layout with Exit button
    QHBoxLayout *headerLayout = new QHBoxLayout();
    headerLayout->setContentsMargins(0, 0, 0, 0);

    headerLabel = new QLabel("Lusaka Business and Technical College - Hostel Management System", this);
    headerLabel->setStyleSheet("background-color: #2E86C1; color: white; font-size: 20px; padding: 15px;");
    headerLabel->setAlignment(Qt::AlignCenter);

    //removed closing button here
    ///
    /// //
    headerLayout->addWidget(headerLabel);
    //exit button removed
    mainLayout->addLayout(headerLayout);

    // 🔹 Center layout
    QHBoxLayout *centerLayout = new QHBoxLayout();

    rightNavFrame = new QFrame(this);
    rightNavFrame->setFixedWidth(250);
    rightNavFrame->setStyleSheet("background-color: rgba(255, 255, 255, 0.8); border-radius: 10px;");
    rightNavLayout = new QVBoxLayout(rightNavFrame);

    QStringList navItems = {
        "🏠 Home",
        "📝 Student Records",
        "🛏️ Room Allocation",
        "📅 Check in/Check out",
        "📅 Payment status",
        "⚙️ AdminInfo",
        "⬅️ Back"
    };

    for (const QString &item : navItems) {
        QPushButton *btn = new QPushButton(item, this);
        btn->setStyleSheet("padding: 15px; font-size: 16px;");
        rightNavLayout->addWidget(btn);

        // ✅ Add functionality for Student Records
        if (item.contains("Student Records")) {
            connect(btn, &QPushButton::clicked, this, [this]() {
                student *studentForm = new student(this); // lowercase class name
                studentForm->setModal(true);
                studentForm->exec();
            });
        }
        else if (item.contains("Back")) {
            connect(btn, &QPushButton::clicked, this, &Dashboard::close);
        }
    }

    rightNavLayout->addStretch();
    centerLayout->addStretch();
    centerLayout->addWidget(rightNavFrame);
    mainLayout->addLayout(centerLayout);

    // 🔹 Footer
    footerLabel = new QLabel("© 2025 LBTC Hostel Management System. All rights reserved.", this);
    footerLabel->setStyleSheet("background-color: #2E86C1; color: white; font-size: 14px; padding: 10px;");
    footerLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(footerLabel);
}

Dashboard::~Dashboard()
{
}
