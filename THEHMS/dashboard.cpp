#include "dashboard.h"
#include "student.h"  // lowercase include name
#include <QPixmap>
#include <QSpacerItem>
#include <QSizePolicy>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
//ui header
#include "ui_dashboard.h"

Dashboard::Dashboard(QWidget *parent)
    : QDialog(parent)
    // adding ui  , ui(new Ui::Dashboard)
    , ui(new Ui::Dashboard)
{
    ///ui setup  ui->setupUi(this);
    ui->setupUi(this);
    ptrAdminInfo =new AdminInfo();
    this->showFullScreen();
    //setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);
    setWindowTitle("v1.0");


    //Set background image
    this->setStyleSheet("QDialog {"
                        "background-image: url('C:/THEHMS/THEHMS/BackImage1.jpg');"
                        "background-repeat: no-repeat;"
                        "background-position: center;"
                        "background-size: cover;"
                        "}");


    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    //Header layout with Exit button
    QHBoxLayout *headerLayout = new QHBoxLayout();
    headerLayout->setContentsMargins(0, 0, 0, 0);

    headerLabel = new QLabel("Lusaka Business and Technical College - Hostel Management System", this);
    headerLabel->setStyleSheet("background-color: #2E86C1; color: white; font-size: 20px; padding: 15px;");
    headerLabel->setAlignment(Qt::AlignCenter);
    headerLayout->addWidget(headerLabel);


    mainLayout->addLayout(headerLayout);

    // Center layout
    QHBoxLayout *centerLayout = new QHBoxLayout();

    NavFrame = new QFrame(this);
    NavFrame->setFixedWidth(250);
    NavFrame->setStyleSheet("background-color: rgba(255, 255, 255, 0.8); border-radius: 10px;");
    NavLayout = new QVBoxLayout(NavFrame);

    QStringList navItems = {
        "🏠Home",
        "📝Student Records",
        "🛏️Room Allocation",
        "📅Checkin/Checkout",
        "📅Payment status",
        "⚙️AdminInfo",
        "⬅️Back"
    };

    for (const QString &name :  navItems) {
        QPushButton *button = new QPushButton(name, this);
        button->setStyleSheet("font-size: 18px; padding: 10px; margin: 5px;");
        NavLayout->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, name]() { on_btn_Dashboard_NavButtons_clicked(name); });
    }

    NavLayout->addStretch();
    centerLayout->addStretch();
    centerLayout->addWidget(NavFrame);
    mainLayout->addLayout(centerLayout);

    //Footer
    footerLabel = new QLabel("© 2025 LBTC Hostel Management System. All rights reserved.", this);
    footerLabel->setStyleSheet("background-color: #2E86C1; color: white; font-size: 14px; padding: 10px;");
    footerLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(footerLabel);
}

Dashboard::~Dashboard()
{
    delete ui;
    delete ptrAdminInfo;
}
void Dashboard::on_btn_Dashboard_NavButtons_clicked(const QString &navItems) {
    if (navItems == "🏠Home") {
        ///
    } else if(navItems == "📝Student Records"){
        //
    }

    else if (navItems == "🛏️Room Allocation") {
        ///
    } else if (navItems == "📅Checkin/Checkout") {
        ///
    } else if (navItems == "📅Payment status") {
        //////
    } else if (navItems == "⚙️AdminInfo") {
        ptrAdminInfo->show();
    } else if (navItems == "⬅️Back") {
        this->close();
    }
}
