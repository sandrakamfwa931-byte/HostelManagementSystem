#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QDialog>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class Dashboard : public QDialog
{
    Q_OBJECT

public:
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard();

private:
    QLabel *headerLabel;
    QLabel *footerLabel;
    QFrame *rightNavFrame;
    QVBoxLayout *rightNavLayout;
};

#endif // DASHBOARD_H
