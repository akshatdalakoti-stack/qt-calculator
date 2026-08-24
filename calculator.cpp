#include "calculator.h"

#include <QPushButton>
#include <QLineEdit>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>

Calculator::Calculator(QWidget *parent) : QWidget(parent), titleLabel(nullptr)
{
    calcFirst = 0;
    calcNew = true;

    setWindowTitle("Calculator");
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setFixedSize(400, 470);
    setStyleSheet("background-color: #f3f3f3;");

    QVBoxLayout *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 10);
    rootLayout->setSpacing(8);

    QWidget *titleBar = new QWidget(this);
    titleBar->setObjectName("titleBar");
    titleBar->setFixedHeight(42);
    titleBar->setFixedWidth(400);
    titleBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    titleBar->setStyleSheet("#titleBar { background-color: #f3f3f3; }");
    QHBoxLayout *titleLayout = new QHBoxLayout(titleBar);
    titleLayout->setContentsMargins(16, 0, 0, 0);
    titleLayout->setSpacing(0);

    titleLabel = new QLabel("Calculator", titleBar);
    titleLabel->setStyleSheet("color: #1b1b1b; font: 600 10pt 'Segoe UI';");
    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();

    QPushButton *minimizeButton = new QPushButton("−", titleBar);
    QPushButton *closeButton = new QPushButton("×", titleBar);
    for (QPushButton *button : {minimizeButton, closeButton}) {
        button->setFixedSize(46, 42);
        button->setCursor(Qt::PointingHandCursor);
        button->setStyleSheet("QPushButton { border: none; background: transparent; color: #1b1b1b; font: 16pt 'Segoe UI'; } QPushButton:hover { background: #e5e5e5; }");
        titleLayout->addWidget(button);
    }
    closeButton->setStyleSheet("QPushButton { border: none; background: transparent; color: #1b1b1b; font: 16pt 'Segoe UI'; } QPushButton:hover { background: #c42b1c; color: white; }");
    connect(minimizeButton, &QPushButton::clicked, this, &Calculator::minimizeWindow);
    connect(closeButton, &QPushButton::clicked, this, &Calculator::closeWindow);

    display = new QLineEdit("0");
    display->setReadOnly(true);
    display->setStyleSheet("background-color: white; color: black;");

    QGridLayout *layout = new QGridLayout;
    layout->setContentsMargins(12, 0, 12, 0);
    layout->setSpacing(7);
    layout->addWidget(display, 0, 0, 1, 4);
    rootLayout->addLayout(layout);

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

void Calculator::minimizeWindow()
{
    showMinimized();
}

void Calculator::closeWindow()
{
    close();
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
