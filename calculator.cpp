#include "calculator.h"

#include <QPushButton>
#include <QLineEdit>
#include <QGridLayout>

Calculator::Calculator(QWidget *parent) : QWidget(parent)
{
    calcFirst = 0;
    calcNew = true;

    setWindowTitle("Calculator");
    setStyleSheet("background-color: #e8f0f7;");

    display = new QLineEdit("0");
    display->setReadOnly(true);
    display->setStyleSheet("background-color: white; color: black;");

    QGridLayout *layout = new QGridLayout(this);
    layout->addWidget(display, 0, 0, 1, 4);

    QStringList numbers = {"7", "8", "9", "4", "5", "6", "1", "2", "3"};
    int index = 0;

    for (int row = 1; row <= 3; row++) {
        for (int column = 0; column <= 2; column++) {
            QPushButton *button = new QPushButton(numbers[index]);
            button->setStyleSheet("background-color: white; color: black;");
            layout->addWidget(button, row, column);
            connect(button, SIGNAL(clicked()), this, SLOT(calcButtonThing()));
            index++;
        }
    }

    QStringList operations = {"/", "*", "-", "+"};

    for (int row = 1; row <= 4; row++) {
        QPushButton *button = new QPushButton(operations[row - 1]);
        button->setStyleSheet("background-color: #79b8e8; color: black;");
        layout->addWidget(button, row, 3);
        connect(button, SIGNAL(clicked()), this, SLOT(calcButtonThing()));
    }

    QPushButton *clearButton = new QPushButton("C");
    QPushButton *zeroButton = new QPushButton("0");
    QPushButton *decimalButton = new QPushButton(".");
    QPushButton *equalButton = new QPushButton("=");

    clearButton->setStyleSheet("background-color: #ef8888; color: black;");
    zeroButton->setStyleSheet("background-color: white; color: black;");
    decimalButton->setStyleSheet("background-color: white; color: black;");
    equalButton->setStyleSheet("background-color: #86d68c; color: black;");

    layout->addWidget(clearButton, 4, 0);
    layout->addWidget(zeroButton, 4, 1);
    layout->addWidget(decimalButton, 4, 2);
    layout->addWidget(equalButton, 5, 0);

    connect(clearButton, SIGNAL(clicked()), this, SLOT(calcButtonThing()));
    connect(zeroButton, SIGNAL(clicked()), this, SLOT(calcButtonThing()));
    connect(decimalButton, SIGNAL(clicked()), this, SLOT(calcButtonThing()));
    connect(equalButton, SIGNAL(clicked()), this, SLOT(calcButtonThing()));
}

void Calculator::calcButtonThing()
{
    QPushButton *calcButton = qobject_cast<QPushButton *>(sender());
    QString calcText = calcButton->text();

    if (calcText == "C") {
        display->setText("0");
        calcFirst = 0;
        calcSign = "";
        calcNew = true;
        return;
    }

    if (calcText == "+" || calcText == "-" || calcText == "*" || calcText == "/") {
        calcFirst = display->text().toDouble();
        calcSign = calcText;
        calcNew = true;
        return;
    }

    if (calcText == "=") {
        double calcSecond = display->text().toDouble();
        double calcAnswer = 0;

        if (calcSign == "+") calcAnswer = calcFirst + calcSecond;
        if (calcSign == "-") calcAnswer = calcFirst - calcSecond;
        if (calcSign == "*") calcAnswer = calcFirst * calcSecond;
        if (calcSign == "/" && calcSecond != 0) calcAnswer = calcFirst / calcSecond;

        if (calcSign == "/" && calcSecond == 0) display->setText("Error");
        else display->setText(QString::number(calcAnswer));

        calcNew = true;
        calcSign = "";
        return;
    }

    if (calcText == "." && display->text().contains(".")) return;

    if (calcNew) {
        if (calcText == ".") display->setText("0.");
        else display->setText(calcText);
        calcNew = false;
    } else {
        display->setText(display->text() + calcText);
    }
}
