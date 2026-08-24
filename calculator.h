#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QWidget>
#include <QString>

class QLineEdit;
class QLabel;

class Calculator : public QWidget
{
    Q_OBJECT

public:
    Calculator(QWidget *parent = nullptr);

private slots:
    void calcButtonThing();
    void minimizeWindow();
    void closeWindow();

private:
    QLineEdit *display;
    double calcFirst;
    QString calcSign;
    bool calcNew;
    QLabel *titleLabel;
};

#endif
