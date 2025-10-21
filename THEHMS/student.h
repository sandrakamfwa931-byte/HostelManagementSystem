#ifndef STUDENT_H
#define STUDENT_H

#include <QDialog>

class student : public QDialog
{
    Q_OBJECT

public:
    explicit student(QWidget *parent = nullptr);
    ~student();
};

#endif // STUDENT_H
