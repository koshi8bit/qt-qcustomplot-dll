#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->plot->addGraph();
    ui->plot->graph(0)->addData(0, 0);
    ui->plot->graph(0)->addData(2, 1);
    ui->plot->graph(0)->addData(1, 2);
    ui->plot->replot();

    ui->plot->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}
