#include "registerwindow.h"
#include "ui_registerwindow.h"
#include "loginwindow.h"
#include <QMessageBox>

registerwindow::registerwindow(Connection *connection, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::registerwindow)
    , connection(connection)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color: white;");
}

registerwindow::~registerwindow()
{
    delete ui;
}

void registerwindow::on_exitButton_clicked()
{
    this->close();
    loginwindow window(connection);
    window.setModal(true);
    window.exec();
}



void registerwindow::on_registerButton_clicked()
{
    try {
        QString login = ui->loginLineEdit->text();
        QString password = ui->passLineEdit->text();
        if (login.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(this, "Внимание", "Пожалуйста, заполните все поля.");
            return;
        }

        QString message = QString("register|%1|%2").arg(login).arg(password);
        connection->sendMessage(message.toStdString());

        QString result = QString::fromStdString(connection->acceptMessage());
        QMessageBox::information(this, "Результат", result);
    }
    catch (const runtime_error& error)
    {
        QMessageBox::critical(this, "Ошибка", error.what());
    }
}

