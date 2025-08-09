#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

class Dashboard : public QDialog
{
    Q_OBJECT

public:
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard();

private:
    QLabel *headerLabel;
    QLabel *footerLabel;
    QLabel *centerImage;
    QVBoxLayout *rightNavLayout;
    QFrame *rightNavFrame;
};

#endif // DASHBOARD_H
