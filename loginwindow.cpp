#include "loginwindow.h"
#include "ui_loginwindow.h"
#include <QMessageBox>
#include "registerwindow.h"
#include "mainmenu.h"
#include "usermenu.h"

loginwindow::loginwindow(Connection *connection, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::loginwindow)
    , connection(connection)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color: white;");
}

loginwindow::~loginwindow()
{
    delete ui;
}

void loginwindow::on_pushButton_clicked()
{
    QMessageBox::StandardButton exitButton = QMessageBox::question(this, "Выход", "Вы уверены, что хотите выйти?", QMessageBox::Yes | QMessageBox::No);
    if(exitButton == QMessageBox::Yes){
        QApplication::quit();
    }
}


void loginwindow::on_pushButton_2_clicked()
{
    this->close();
    registerwindow window(connection);
    window.setModal(true);
    window.exec();
}


void loginwindow::on_loginButton_clicked()
{
    try {
        QString login = ui->loginLineEdit->text();
        QString password = ui->passLineEdit->text();
        if (login.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(this, "Внимание", "Пожалуйста, заполните все поля.");
            return;
        }

        QString message = QString("check|%1|%2").arg(login).arg(password);
        connection->sendMessage(message.toStdString());

        QString result = QString::fromStdString(connection->acceptMessage());
        if (result == "Вход админа\n") {
            this->close();
            mainmenu window(connection);
            window.setModal(true);
            window.exec();
        }
        else if (result == "Вход пользователя\n") {
            this->close();
            usermenu window(connection);
            window.setModal(true);
            window.exec();
        }
        else {
            QMessageBox::information(this, "Результат", result);
        }

    }
    catch (const runtime_error& error)
    {
        QMessageBox::critical(this, "Ошибка", error.what());
    }
}

