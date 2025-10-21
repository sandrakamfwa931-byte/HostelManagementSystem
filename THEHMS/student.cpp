#include "student.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

student::student(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Student Records");
    resize(600, 400);

    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *title = new QLabel("🧾 Student Records Form", this);
    title->setStyleSheet("font-size: 22px; font-weight: bold; color: #2E86C1;");
    title->setAlignment(Qt::AlignCenter);

    QPushButton *closeButton = new QPushButton("Close", this);
    closeButton->setStyleSheet("padding: 10px; font-size: 14px;");
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    layout->addWidget(title);
    layout->addStretch();
    layout->addWidget(closeButton, 0, Qt::AlignCenter);
}

student::~student()
{
}
