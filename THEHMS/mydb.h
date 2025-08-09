#ifndef MYDB_H
#define MYDB_H
#include <QSql>
#include <QSqlDatabase>
#include <QSqlDriverPlugin>
#include <QSqlDriver>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlResult>
#include <QDebug>
#include <QFile>
#include <QBuffer>
#include <QByteArray>
#include <QFileInfo>
#include <QSqlQueryModel>
#include <QTableWidget>
#include <QObject>
#include <QFileDialog>
#include <QtPrintSupport/QPrinter>
#include <QtPrintSupport/QPrintEngine>
#include <QDialog>
class MyDB
{
private:
    MyDB();
    static MyDB *instance;
    void init();
    QSqlDatabase db;
public:
    static MyDB* getInstance();
    static void ResetInstance();
    QSqlDatabase getDBInstance();
~MyDB();
};

#endif // MYDB_H
