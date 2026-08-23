#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QWidget>
#include <QString>

class QLineEdit;

class Calculator : public QWidget
{
    Q_OBJECT

public:
    Calculator(QWidget *parent = nullptr);

private slots:
    void calcButtonThing();

private:
    QLineEdit *display;
    double calcFirst;
    QString calcSign;
    bool calcNew;
};

#endif
