#include "hmsmainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    HMSMainWindow w;
    w.show();
    return a.exec();
}
