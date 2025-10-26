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
    //this->showFullScreen();
    setWindowTitle("v1.0");
    ui->setupUi(this);
    setFixedSize(1056, 641);




    //Set background image
    this->setStyleSheet("QDialog {"
                        "background-image: url('C:/THEHMS/THEHMS/BackImage1.jpg');"
                        "background-repeat: no-repeat;"
                        "background-position: center;"
                        "background-size: cover;"
                        "}");

    ui->btn_adminInfo_Back->setStyleSheet("font-size: 10px; color:white; padding:"
                                          " 10px; background-color: rgb(81, 81, 121); "
                                          "border: none; border-radius: 5px;");

    // Style header button
    ui->Header->setStyleSheet("font-size: 20px; padding: 15px; background-color:#2E86C1; color: white;");


    ui->Header->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    // Create main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
     ui->Header->setContentsMargins(0, 0, 0, 0);

    // Add header
    mainLayout->addWidget(ui->Header);
    ui->Header->setGeometry(0,0,1056,641);


    //Add Back Button
    ui->btn_adminInfo_Back->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->btn_adminInfo_Back->setGeometry(970,70,80,41);
    mainLayout->addWidget(ui->btn_adminInfo_Back);


    //Heading
     ui->AdmininfoHeading->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->AdmininfoHeading->setGeometry(180,160,571,41);
    mainLayout->addWidget(ui->AdmininfoHeading);


     // Buttons
    ui->btn_view_data->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->btn_view_data->setGeometry(180,223,101,41);
    mainLayout->addWidget(ui->btn_view_data);

    ui->btn_update->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->btn_update->setGeometry(330,223,111,41);
    mainLayout->addWidget(ui->btn_update);

    ui->lineEdit_ID->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->lineEdit_ID->setGeometry(490,220,131,41);
    mainLayout->addWidget(ui->lineEdit_ID);


    ui->btn_delete->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->btn_delete->setGeometry(640,220,111,41);
    mainLayout->addWidget(ui->btn_delete);

    //Account
    ui->btn_Account_Icon->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->btn_Account_Icon->setGeometry(840,200,111,71);
    mainLayout->addWidget(ui->btn_Account_Icon);


    ui->lineEdit_username->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->lineEdit_username->setGeometry(760,310,271,51);
    mainLayout->addWidget(ui->lineEdit_username);

    ui->lineEdit_password->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->lineEdit_password->setGeometry(760,390,271,51);
    mainLayout->addWidget(ui->lineEdit_password);


    ui->btn_submit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->btn_submit->setGeometry(760,480,101,41);
    mainLayout->addWidget(ui->btn_submit);

    ui->btn_reset->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->btn_reset->setGeometry(930,480,101,41);
    mainLayout->addWidget(ui->btn_reset);


    // Table widget
    ui->tableWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    ui->tableWidget->setGeometry(180,270,571,251);
    mainLayout->addWidget(ui->tableWidget);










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

