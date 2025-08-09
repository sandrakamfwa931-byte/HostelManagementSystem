#include "login.h"
#include <QCryptographicHash>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include "mydb.h"

Login::Login(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Login");
    setFixedSize(300, 150);
    setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);

    QLabel *labelUsername = new QLabel("Username:", this);
    labelUsername->setGeometry(20, 20, 80, 25);

    lineEditUsername = new QLineEdit(this);
    lineEditUsername->setGeometry(110, 20, 160, 25);

    QLabel *labelPassword = new QLabel("Password:", this);
    labelPassword->setGeometry(20, 60, 80, 25);

    lineEditPassword = new QLineEdit(this);
    lineEditPassword->setGeometry(110, 60, 160, 25);
    lineEditPassword->setEchoMode(QLineEdit::Password);

    QPushButton *btnLogin = new QPushButton("Login", this);
    btnLogin->setGeometry(110, 100, 160, 30);

    connect(btnLogin, &QPushButton::clicked, this, &Login::on_btn_submit_login_clicked);


}

Login::~Login()
{
    delete pointerDashboard;
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Login::on_btn_submit_login_clicked()
{
    QString username = lineEditUsername->text();
    QString password = lineEditPassword->text();

   // QByteArray hashedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();

    QSqlQuery GetUser(MyDB::getInstance()->getDBInstance());
    GetUser.prepare("SELECT * FROM Login_Admin WHERE username = :username AND password = :password");
    GetUser.bindValue(":username", username);
    GetUser.bindValue(":password", password);

    if (GetUser.exec()) {
        int UserFindCount = 0;
        while (GetUser.next()) {
            UserFindCount++;
        }
        if (UserFindCount == 1) {
            pointerDashboard = new Dashboard();
            pointerDashboard->show();
            this->hide();
        } else {
            QMessageBox::warning(this, "Warning!", "Invalid Username or Password.");
        }
    } else {
        QMessageBox::critical(this, "Database Error", "Failed to execute query: " + GetUser.lastError().text());
    }
}
