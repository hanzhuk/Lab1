#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <math.h>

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

    opBTNs = {
        {Qt::Key_Plus, ui->btnPlus},
        {Qt::Key_Minus, ui->btnMinus},
        {Qt::Key_Asterisk, ui->btnMultiple}, // '*' 键
        {Qt::Key_Slash, ui->btnDivide}       // '/' 键
    };

    foreach(auto btn,digitBTNs )
        connect(btn,SIGNAL(clicked()),this,SLOT(btnNumClicked()));

    connect(ui->btnMultiple,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnPlus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDivide,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));

    connect(ui->btnPercentage,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnInverse,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSquare,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSqrt,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSign,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::calculation(bool *ok)
{
    double result=0;
    if(operands.size()==2 && opcodes.size() > 0 )
    {
        //取操作数
        double operand1 = operands.front().toDouble();
        operands.pop_front();
        double operand2 = operands.front().toDouble();
        operands.pop_front();

        //取操作符
        QString op = opcodes.front();
        opcodes.pop_front();

        if(op == "+"){
            result = operand1 + operand2;
        }else if(op == "-"){
            result = operand1 - operand2;
        }
        else if(op == "×"){
            result = operand1 * operand2;
        }
        else if(op == "/"){
            result = operand1 / operand2;
        }

        operands.push_back(QString::number(result));



        ui->statusbar->showMessage(QString("calculation is in progress: operands is %1, opcode is %2").arg(operands.size()).arg(
                                            opcodes.size()));
    }
    else
        ui->statusbar->showMessage(QString("operands is %1, opcode is %2").arg(operands.size()).arg(
                                            opcodes.size()));


    return QString::number(result);
}

void MainWindow::btnNumClicked()
{
    QString digit = qobject_cast<QPushButton*>(sender())->text();

    if(digit == "0" && operand =="0")
        digit = "";

    if(operand == "0" && digit !="0")
        operand ="";

    operand += digit;

    ui->display->setText(operand);

}



void MainWindow::on_btnPeriod_clicked()
{
    if(!operand.contains("."))
        operand += qobject_cast<QPushButton*>(sender())->text();
    ui->display->setText(operand);

}


void MainWindow::on_btnDel_clicked()
{
    operand = operand.left(operand.length()-1);
    ui->display->setText(operand);
}


void MainWindow::on_btnClear_clicked()
{
    operand.clear();
    ui->display->setText(operand);
}

void MainWindow::btnBinaryOperatorClicked()
{
    QString opcode = qobject_cast<QPushButton*>(sender())->text();
    qDebug() << "Clicked operator:" << opcode;

    ui->statusbar->showMessage("last operand " + operand);

    // 情况1：当前有输入的数字
    if (!operand.isEmpty()) {
        operands.push_back(operand);
        operand.clear();
    }

    // 情况2：上一次计算后已有结果，且现在按了新的运算符
    if (operands.size() == 1 && opcodes.isEmpty()) {
        opcodes.push_back(opcode);
        return; // 等待下一次数字输入
    }

    // 情况3：已有两个操作数并且已有运算符，执行计算
    if (operands.size() == 2 && !opcodes.isEmpty()) {
        QString result = calculation();
        ui->display->setText(result);

        operands.clear();
        opcodes.clear();

        // 将结果作为新的第一个操作数
        operands.push_back(result);
        opcodes.push_back(opcode); // 保留当前新的操作符
    }
}


void MainWindow::btnUnaryOperatorClicked()
{
    // 先确定要操作的来源：当前输入 operand 或 上一次的结果 operands.front()
    QString source;
    bool sourceIsOperand = false;

    if (!operand.isEmpty()) {
        source = operand;
        sourceIsOperand = true;
    } else if (!operands.isEmpty()) {
        // 如果 operand 为空但已有上次结果，则对上次结果进行单目运算
        source = operands.front();
        sourceIsOperand = false;
    } else {
        // 两者都没有，使用 0 作为默认值
        source = "0";
        sourceIsOperand = true; // 将结果放回 operand
    }

    double value = source.toDouble();
    double result = value;

    QString op = qobject_cast<QPushButton*>(sender())->text();

    if (op == "%") {
        result = value / 100.0;
    } else if (op == "1/x") {
        if (value == 0.0) {
            ui->statusbar->showMessage("Error: divide by zero");
            return;
        }
        result = 1.0 / value;
    } else if (op == "x^2") {
        result = value * value;
    } else if (op == "√") {
        if (value < 0.0) {
            ui->statusbar->showMessage("Error: sqrt of negative");
            return;
        }
        result = sqrt(value);
    } else if (op == "±") {
        result = -value;
    }

    QString resultStr = QString::number(result);

    // 将结果写回到合适的位置以便后续操作和显示行为一致：
    if (sourceIsOperand) {
        // 如果原先是 operand，保留为当前输入（便于继续编辑），不要清空
        operand = resultStr;
    } else {
        // 如果原先用了 operands.front()（上次结果），则把 operands 更新为新的结果
        operands.clear();
        operands.push_back(resultStr);
    }

    ui->display->setText(resultStr);
}

void MainWindow::on_btnEqual_clicked()
{
    if (!operand.isEmpty())
    {
        operands.push_back(operand);
        operand.clear();
    }

    QString result = calculation();
    ui->display->setText(result);

    // 保留结果以便连续运算
    operands.clear();
    opcodes.clear();
    operands.push_back(result);
}



void MainWindow::keyPressEvent(QKeyEvent *event)
{
    foreach (auto btnKey, digitBTNs.keys())
    {
        if (event->key() == btnKey)
        {
            digitBTNs[btnKey]->animateClick();
            return;
        }
    }

    foreach (auto btnKey, opBTNs.keys())
    {
        if (event->key() == btnKey)
        {
            opBTNs[btnKey]->animateClick();
            return;
        }
    }

    if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
    {
        ui->btnEqual->animateClick();
        return;
    }

    if (event->key() == Qt::Key_Equal)
    {
        ui->btnEqual->animateClick();
        return;
    }
}


void MainWindow::on_btnClearAll_clicked()
{
    // 清除所有操作状态
    operand.clear();
    operands.clear();
    opcodes.clear();

    // 重置显示
    ui->display->setText("0");

    ui->statusbar->showMessage("All cleared");
}
