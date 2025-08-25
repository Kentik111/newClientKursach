#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include "loginwindow.h"
const int PORT = 7435;
const char* SERVER_IP = "10.241.90.219";
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , Connect(new Connection(SERVER_IP, PORT))

{
    ui->setupUi(this);
    // Устанавливаем цвет фона окна
    this->setStyleSheet("background-color: white;");
}

MainWindow::~MainWindow()
{
    delete Connect;
    delete ui;
}

void MainWindow::on_pushButton_7_clicked()
{
    QMessageBox::StandardButton exitButton = QMessageBox::question(this, "Выход", "Вы уверены, что хотите выйти?", QMessageBox::Yes | QMessageBox::No);
    if(exitButton == QMessageBox::Yes){
        QApplication::quit();
    }
}



void MainWindow::on_pushButton_clicked()
{
    hide();
    loginwindow window(Connect);
    window.setModal(true);
    window.exec();
}

