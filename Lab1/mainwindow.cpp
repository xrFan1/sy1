#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QDebug>
#include<math.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    digitBTNs = {{Qt::Key_0,ui->btnNum0},
                 {Qt::Key_1,ui->btnNum1},
                 {Qt::Key_2,ui->btnNum2},
                 {Qt::Key_3,ui->btnNum3},
                 {Qt::Key_4,ui->btnNum4},
                 {Qt::Key_5,ui->btnNum5},
                 {Qt::Key_6,ui->btnNum6},
                 {Qt::Key_7,ui->btnNum7},
                 {Qt::Key_8,ui->btnNum8},
                 {Qt::Key_9,ui->btnNum9},
                 };

    foreach(auto btn, digitBTNs)
        connect(btn,SIGNAL(clicked()),this,SLOT(btnNumClicked()));

    connect(ui->btnPlus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMultiple,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDivide,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));

    connect(ui->btnPercentage,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnInverse,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSquare,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSqrt,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));


}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::calculation(bool *ok)
{
    double result = 0;
    if(operands.size() == 2 && opcodes.size() >0 ){
        //取操作数
        double operand1 = operands.front().toDouble();
        operands.pop_front();
        double operand2 = operands.front().toDouble();
        operands.pop_front();

        //取操作符
        QString op = opcodes.front();
        opcodes.pop_front();

        if(op == "+"){
            result =operand1+operand2;
        }else if(op =="-"){
            result =operand1-operand2;
        }else if(op =="×"){  // 修改：使用"×"而不是"*"
            result =operand1*operand2;
        }else if(op =="/"){
            result =operand1/operand2;
        }

        operands.push_back(QString::number(result));

        ui->statusbar->showMessage(QString("calcuation is in progress: operands is %1,opcode is %2").arg(
                                                                                                        operands.size()).arg(opcodes.size()));
    }else
        ui->statusbar->showMessage(QString("operands is %1,opcode is %2").arg(operands.size()).arg(opcodes.size()));

    return QString::number(result);
}

void MainWindow::btnNumClicked()
{
    QString digit =qobject_cast<QPushButton *>(sender())->text();

    if(digit =="0" && operand == "0")
        digit = "";

    if(operand == "0" && digit !="0")
        operand ="";

    operand += digit;
    ui->display->setText(operand);
}


void MainWindow::on_btnPeriod_clicked()
{
    if(!operand.contains(".")) {
        if (operand.isEmpty())
            operand = "0";
        operand += ".";
        ui->display->setText(operand);
    }
}


void MainWindow::on_btnDel_clicked()
{
    if(!operand.isEmpty()) {
        operand = operand.left(operand.length() - 1);
        ui->display->setText(operand.isEmpty() ? "0" : operand);
    }
}


void MainWindow::on_btnClear_clicked()
{
    operand.clear();
    ui->display->setText("0");
}


void MainWindow::on_btnClearAll_clicked()
{
    operand.clear();
    operands.clear();
    opcodes.clear();
    ui->display->setText("0");
    ui->statusbar->clearMessage();
}


void MainWindow::btnBinaryOperatorClicked()
{
    QString opcode = qobject_cast<QPushButton *>(sender())->text();
    qDebug() << "Operator clicked:" << opcode;

    if(operand != ""){
        operands.push_back(operand);
        operand = "";
        opcodes.push_back(opcode);

        // 只有当有两个操作数时才进行计算
        if(operands.size() >= 2 && opcodes.size() >= 1) {
            QString result = calculation();
            ui->display->setText(result);
        } else {
            // 只有一个操作数时不清空显示，保持显示当前输入
            ui->display->setText(operands.back());
        }
    } else if (!operands.isEmpty()) {
        // 如果没有新的操作数输入，但已经有一个操作数，只更新操作符
        if (!opcodes.isEmpty()) {
            opcodes.pop_back(); // 移除旧的操作符
        }
        opcodes.push_back(opcode);
        ui->display->setText(operands.back());
    }
}

void MainWindow::btnUnaryOperatorClicked()
{
    if(operand !=""){
        double result = operand.toDouble();
        QString op =qobject_cast<QPushButton*>(sender())->text();

        if(op == "%")
            result /=100.0;
        else if(op =="1/x")
            result =1/result;
        else if(op =="x^2")
            result *=result;
        else if(op == "√")
            result =sqrt(result);

        operand = QString::number(result);  // 保持operand的值
        ui->display->setText(operand);
    }
}

void MainWindow::on_btnSign_clicked()
{
    if (!operand.isEmpty()) {
        double value = operand.toDouble();
        value = -value;
        operand = QString::number(value);
        ui->display->setText(operand);
    } else if (!operands.isEmpty()) {
        // 如果当前没有输入，对结果进行正负切换
        QString lastResult = operands.back();
        double value = lastResult.toDouble();
        value = -value;
        operands.pop_back();
        operands.push_back(QString::number(value));
        ui->display->setText(QString::number(value));
    }
}

void MainWindow::on_btnEqual_clicked()
{
    if(operand !=""){
        operands.push_back(operand);
        operand = "";
    }

    if(operands.size() >= 2 && opcodes.size() >= 1) {
        QString result = calculation();
        ui->display->setText(result);
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    foreach (auto btnKey,digitBTNs.keys())
    {
        if(event->key() == btnKey)
            digitBTNs[btnKey]->animateClick();
    }
    switch (event->key()) {
    case Qt::Key_Plus:
        ui->btnPlus->animateClick();
        break;
    case Qt::Key_Minus:
        ui->btnMinus->animateClick();
        break;
    case Qt::Key_Asterisk:
        ui->btnMultiple->animateClick();
        break;
    case Qt::Key_Slash:
        ui->btnDivide->animateClick();
        break;
    case Qt::Key_Enter:
    case Qt::Key_Return:
        ui->btnEqual->animateClick();
        break;
    case Qt::Key_Backspace:
        ui->btnDel->animateClick();
        break;
    case Qt::Key_Escape:
        ui->btnClearAll->animateClick();
        break;
    case Qt::Key_Period:
    case Qt::Key_Comma:
        ui->btnPeriod->animateClick();
        break;
    }
}
