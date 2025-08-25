#include "usermenu.h"
#include "ui_usermenu.h"
#include "loginwindow.h"
#include "findproductwindow.h"
#include "findshopwindow.h"
#include <QMessageBox>
#include <QPixmap>

usermenu::usermenu(Connection *connection, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::usermenu)
    , connection(connection)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color: white;");
    QPixmap pix(":/mg/img/search.png");
    int w = ui->imageLabel->width();
    int h = ui->imageLabel->height();
    ui->imageLabel->setPixmap(pix.scaled(w, h, Qt::KeepAspectRatio));
}

usermenu::~usermenu()
{
    delete ui;
}

void usermenu::on_exitButton_clicked()
{
    QMessageBox::StandardButton exitButton = QMessageBox::question(this, "Выход", "Вы уверены, что хотите выйти из аккаунта?", QMessageBox::Yes | QMessageBox::No);
    if(exitButton == QMessageBox::Yes){
        this->close();
        loginwindow window(connection);
        window.setModal(true);
        window.exec();
    }
}


void usermenu::on_shopButton_clicked()
{
    this->close();
    findshopwindow window(connection, "user");
    window.setModal(true);
    window.exec();
}




void usermenu::on_productButton_clicked()
{
    this->close();
    findproductwindow window(connection, "user");
    window.setModal(true);
    window.exec();
}

