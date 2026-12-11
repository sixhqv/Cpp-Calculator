#pragma once

#include <QMainWindow>
#include <QString>

class QLineEdit;

class CalculatorWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit CalculatorWindow(QWidget *parent = nullptr);

private:
    QLineEdit *display;
    double storedValue = 0.0;
    QString pendingOperator;
    bool startNewNumber = true;
    bool errorState = false;

    void inputDigit(const QString &digit);
    void inputDecimal();
    void chooseOperator(const QString &op);
    void calculate();
    void applyUnary(const QString &operation);
    void clearAll();
    void backspace();
    void updateDisplay(double value);
    void showError(const QString &message);
};
