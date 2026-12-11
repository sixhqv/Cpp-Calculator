#include "calculatorwindow.h"

#include <QGridLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>
#include <QFont>
#include <cmath>

CalculatorWindow::CalculatorWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Calculator");
    setFixedSize(350, 500);

    auto *central = new QWidget(this);
    central->setObjectName("central");

    auto *layout = new QGridLayout(central);
    layout->setContentsMargins(18, 18, 18, 18);
    layout->setSpacing(10);

    display = new QLineEdit("0", central);
    display->setReadOnly(true);
    display->setFocusPolicy(Qt::NoFocus);
    display->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display->setObjectName("display");
    display->setMinimumHeight(82);
    display->setFont(QFont("Arial", 30, QFont::DemiBold));
    layout->addWidget(display, 0, 0, 1, 4);

    const QString keys[5][4] = {
        {"AC", "⌫", "%", "÷"},
        {"7", "8", "9", "×"},
        {"4", "5", "6", "−"},
        {"1", "2", "3", "+"},
        {"±", "0", ".", "="}
    };

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 4; ++col) {
            const QString key = keys[row][col];
            auto *button = new QPushButton(key, central);

            button->setMinimumHeight(62);
            button->setCursor(Qt::PointingHandCursor);
            button->setFocusPolicy(Qt::NoFocus);
            button->setFont(QFont("Arial", 17, QFont::DemiBold));

            QString kind = "digit";
            if (key == "=") kind = "equals";
            else if (QString("÷×−+").contains(key)) kind = "operator";
            else if (QString("AC⌫%±").contains(key)) kind = "utility";

            button->setProperty("kind", kind);
            layout->addWidget(button, row + 1, col);

            connect(button, &QPushButton::clicked, this, [this, key]() {
                if (key == "AC") clearAll();
                else if (key == "⌫") backspace();
                else if (key == ".") inputDecimal();
                else if (key == "±" || key == "%") applyUnary(key);
                else if (key == "=") calculate();
                else if (QString("÷×−+").contains(key)) chooseOperator(key);
                else inputDigit(key);
            });
        }
    }

    setCentralWidget(central);

    setStyleSheet(R"(
        QMainWindow, QWidget#central {
            background: #101b19;
        }
        QLineEdit#display {
            background: #1b2b27;
            color: #f0f7f3;
            border: 0;
            border-radius: 14px;
            padding: 12px;
        }
        QPushButton {
            border: 0;
            border-radius: 14px;
            color: #eaf3ee;
            background: #263a34;
        }
        QPushButton:hover {
            background: #355047;
        }
        QPushButton:pressed {
            background: #49675b;
        }
        QPushButton[kind="operator"] {
            background: #315d4d;
            color: #baf2d4;
        }
        QPushButton[kind="utility"] {
            background: #34443e;
            color: #b9c9c0;
        }
        QPushButton[kind="equals"] {
            background: #36a879;
            color: #071b13;
        }
        QPushButton[kind="equals"]:hover {
            background: #54c391;
        }
    )");
}

void CalculatorWindow::inputDigit(const QString &digit)
{
    if (errorState)
        clearAll();

    if (startNewNumber || display->text() == "0") {
        display->setText(digit);
        startNewNumber = false;
    } else if (display->text().size() < 16) {
        display->setText(display->text() + digit);
    }
}

void CalculatorWindow::inputDecimal()
{
    if (errorState)
        clearAll();

    if (startNewNumber) {
        display->setText("0.");
        startNewNumber = false;
    } else if (!display->text().contains('.')) {
        display->setText(display->text() + ".");
    }
}

void CalculatorWindow::chooseOperator(const QString &op)
{
    if (errorState)
        return;

    if (!pendingOperator.isEmpty() && !startNewNumber)
        calculate();

    bool ok = false;
    storedValue = display->text().toDouble(&ok);

    if (!ok) {
        showError("Error");
        return;
    }

    pendingOperator = op;
    startNewNumber = true;
}

void CalculatorWindow::calculate()
{
    if (pendingOperator.isEmpty() || errorState)
        return;

    bool ok = false;
    const double current = display->text().toDouble(&ok);

    if (!ok) {
        showError("Error");
        return;
    }

    double result = 0.0;

    if (pendingOperator == "+")
        result = storedValue + current;
    else if (pendingOperator == "−")
        result = storedValue - current;
    else if (pendingOperator == "×")
        result = storedValue * current;
    else if (pendingOperator == "÷") {
        if (std::abs(current) < 1e-12) {
            showError("Cannot divide by 0");
            return;
        }
        result = storedValue / current;
    }

    if (!std::isfinite(result)) {
        showError("Overflow");
        return;
    }

    pendingOperator.clear();
    updateDisplay(result);
    startNewNumber = true;
}

void CalculatorWindow::applyUnary(const QString &operation)
{
    if (errorState)
        return;

    bool ok = false;
    double value = display->text().toDouble(&ok);

    if (!ok)
        return;

    if (operation == "±")
        value = -value;
    else if (operation == "%")
        value /= 100.0;

    updateDisplay(value);
}

void CalculatorWindow::updateDisplay(double value)
{
    if (std::abs(value) < 1e-12)
        value = 0.0;

    display->setText(QString::number(value, 'g', 12));
}

void CalculatorWindow::showError(const QString &message)
{
    display->setText(message);
    pendingOperator.clear();
    startNewNumber = true;
    errorState = true;
}

void CalculatorWindow::clearAll()
{
    display->setText("0");
    storedValue = 0.0;
    pendingOperator.clear();
    startNewNumber = true;
    errorState = false;
}

void CalculatorWindow::backspace()
{
    if (errorState) {
        clearAll();
        return;
    }

    if (startNewNumber)
        return;

    QString value = display->text();
    value.chop(1);

    if (value.isEmpty() || value == "-")
        value = "0";

    display->setText(value);
}
