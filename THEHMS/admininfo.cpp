#include "admininfo.h"
#include "ui_admininfo.h"
#include <QPixmap>
#include <QSpacerItem>
#include <QSizePolicy>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "mydb.h"
#include <QCryptographicHash>
#include <QGuiApplication>
#include <QShowEvent>
#include <QMessageBox>
AdminInfo::AdminInfo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AdminInfo)
{
    setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);

    setWindowTitle("v1.0");
    ui->setupUi(this);
    //setFixedSize(1056, 641);

    // Background
    this->setStyleSheet("QDialog {"
                        "background-image: url('C:/THEHMS/THEHMS/BackImage1.jpg');"
                        "background-repeat: no-repeat;"
                        "background-position: center;"
                        "background-size: cover;"
                        "}");

    // Styling
    ui->btn_adminInfo_Back->setStyleSheet("font-size: 10px; color:white; padding: 10px; background-color: rgb(81, 81, 121); border: none; border-radius: 5px;");
    ui->Header->setStyleSheet("font-size: 20px; padding: 15px; background-color:#2E86C1; color: white;");
    ui->tableWidget->setStyleSheet("QTableWidget { background-color: #2c2c2c; color: white; }");

    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Header
    mainLayout->addWidget(ui->Header);

    // Back button aligned right
    QHBoxLayout *backLayout = new QHBoxLayout;
    backLayout->addStretch();
    backLayout->addWidget(ui->btn_adminInfo_Back);
    mainLayout->addLayout(backLayout);


    // Action buttons row (tight spacing, left-aligned under tableWidget)
    QHBoxLayout *actionLayout = new QHBoxLayout;
    actionLayout->setSpacing(5); // Minimal space between buttons
    actionLayout->setContentsMargins(0, 0, 0, 0); // Remove extra margins

    ui->btn_view_data->setMaximumWidth(93);
    ui->btn_update->setMaximumWidth(93);
    ui->btn_delete->setMaximumWidth(93);
    ui->lineEdit_ID->setMaximumWidth(120);
    ui->lineEdit_ID->setPlaceholderText("Enter ID");

    actionLayout->addWidget(ui->btn_view_data);
    actionLayout->addWidget(ui->btn_update);
    actionLayout->addWidget(ui->lineEdit_ID);
    actionLayout->addWidget(ui->btn_delete);

    // Wrap in a container aligned to the left
    QWidget *actionContainer = new QWidget;
    actionContainer->setLayout(actionLayout);
    actionContainer->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);

    mainLayout->addWidget(actionContainer, 0, Qt::AlignLeft);


    // Main content area: table on left, account section on right
    QHBoxLayout *contentLayout = new QHBoxLayout;

    // Left: Table
    contentLayout->addWidget(ui->tableWidget, 2);

    // Right: Account section
    QVBoxLayout *accountLayout = new QVBoxLayout;

    // Center icon between username and password
    QHBoxLayout *iconCenterLayout = new QHBoxLayout;
    iconCenterLayout->addStretch();
    iconCenterLayout->addWidget(ui->btn_Account_Icon);
    iconCenterLayout->addStretch();
    accountLayout->addLayout(iconCenterLayout);

    accountLayout->addSpacing(10);
    accountLayout->addWidget(ui->lineEdit_username);
    accountLayout->addWidget(ui->lineEdit_password);

    // Compact buttons
    ui->btn_submit->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    ui->btn_reset->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    ui->btn_submit->setMaximumWidth(73);
    ui->btn_reset->setMaximumWidth(73);

    QHBoxLayout *submitLayout = new QHBoxLayout;
    submitLayout->addWidget(ui->btn_submit);
    submitLayout->addWidget(ui->btn_reset);
    accountLayout->addLayout(submitLayout);

    contentLayout->addLayout(accountLayout, 1);

    mainLayout->addLayout(contentLayout);

    // Apply layout
    setLayout(mainLayout);
}




AdminInfo::~AdminInfo()
{
    delete ui;
}

void AdminInfo::on_btn_adminInfo_Back_clicked(){
    this->close();

}


void AdminInfo::on_btn_submit_clicked()
{
    QSqlQuery InsertRecord(MyDB::getInstance()->getDBInstance());

    QSqlDatabase::database().transaction();


    // Hash the password before inserting

    QByteArray hashedPassword = QCryptographicHash::hash(ui->lineEdit_password->text().toUtf8(), QCryptographicHash::Sha256).toHex();


    InsertRecord.prepare("INSERT INTO Login_Admin(username,password) VALUES(:username,:password)");

    InsertRecord.bindValue(":username", ui->lineEdit_username->text());

    InsertRecord.bindValue(":password", hashedPassword); // Use the hashed password


    if (InsertRecord.exec())

    {

        QSqlDatabase::database().commit();

    }

    else

    {

        qDebug() << "Insert error:" << InsertRecord.lastError();

        QMessageBox::information(this, "Sorry!", "Enter UNIQUE Username and Password");

        QSqlDatabase::database().rollback();

    }


    QSqlDatabase::database().close();

    foreach(QLineEdit *widget, this->findChildren<QLineEdit*>()){widget->clear();}
    // Refresh the user table
    on_btn_view_data_clicked();
}


void AdminInfo::on_btn_reset_clicked()
{
foreach(QLineEdit *widget, this->findChildren<QLineEdit*>()){widget->clear();}
}


void AdminInfo::on_btn_view_data_clicked()
{
    QSqlQuery QueryLoadData(MyDB::getInstance()->getDBInstance());
    QSqlDatabase::database().transaction();
    QueryLoadData.prepare("SELECT * FROM Login_Admin");

    int NumberOFRowsToDisplay = 10;

    if (QueryLoadData.exec())
    {
        ui->tableWidget->setRowCount(NumberOFRowsToDisplay);
        int RowNumber = 0;
        QBrush whiteBrush(Qt::white);

        while (QueryLoadData.next())
        {
            QTableWidgetItem *item0 = new QTableWidgetItem(QueryLoadData.value("ID").toString());
            item0->setForeground(whiteBrush);
            ui->tableWidget->setItem(RowNumber, 0, item0);

            QTableWidgetItem *item1 = new QTableWidgetItem(QueryLoadData.value("username").toString());
            item1->setForeground(whiteBrush);
            ui->tableWidget->setItem(RowNumber, 1, item1);

            QTableWidgetItem *item2 = new QTableWidgetItem(QueryLoadData.value("password").toString());
            item2->setForeground(whiteBrush);
            ui->tableWidget->setItem(RowNumber, 2, item2);

            RowNumber++;
        }
    }

    QSqlDatabase::database().commit();
    QSqlDatabase::database().close();

    // Optional: Set dark background and white text globally
     ui->tableWidget->setStyleSheet("QTableWidget { background-color: #2c2c2c; color: white; }");
}


void AdminInfo::on_btn_update_clicked()
{

    QSqlQuery QueryUpdateData(MyDB::getInstance()->getDBInstance());

    QSqlDatabase::database().transaction();

    // Hash the password before inserting

    QByteArray hashedPassword = QCryptographicHash::hash(ui->lineEdit_password->text().toUtf8(), QCryptographicHash::Sha256).toHex();

    QueryUpdateData.prepare("UPDATE Login_Admin SET username=:username, password=:password WHERE ID=:ID");

    QueryUpdateData.bindValue(":ID", ui->lineEdit_ID->text());

    QueryUpdateData.bindValue(":username", ui->lineEdit_username->text());

    QueryUpdateData.bindValue(":password", hashedPassword); // Use hashedPassword


    if (QueryUpdateData.exec()) {

        QSqlDatabase::database().commit();

    } else {

        qDebug() << "Update error:" << QueryUpdateData.lastError();
        QMessageBox::information(this, "Sorry!", "Enter UNIQUE Username and Password");

        QSqlDatabase::database().rollback();
    }
    QSqlDatabase::database().close();

    // Clear input fields
    foreach(QLineEdit *widget, this->findChildren<QLineEdit*>()) {

        widget->clear();
    }


    // Refresh the user table

    on_btn_view_data_clicked();
}


void AdminInfo::on_btn_delete_clicked()
{
    QSqlQuery Query_Delete_Data(MyDB::getInstance()->getDBInstance());

    QSqlDatabase::database().transaction();
    Query_Delete_Data.prepare("DELETE FROM Admin_login WHERE ID="+ ui->lineEdit_ID->text() +"");

    if (Query_Delete_Data.exec()) {

        QSqlDatabase::database().commit();

    } else {

        qDebug() << "Delete error:" << Query_Delete_Data.lastError();


        QSqlDatabase::database().rollback();

    }


    QSqlDatabase::database().close();


    // Clear input fields

    foreach(QLineEdit *widget, this->findChildren<QLineEdit*>()) {

        widget->clear();

    }

    // Refresh the user table
    on_btn_view_data_clicked();
}

