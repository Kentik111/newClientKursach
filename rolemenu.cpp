#include "rolemenu.h"
#include "ui_rolemenu.h"
#include "mainmenu.h"
#include <QMessageBox>

rolemenu::rolemenu(Connection *connection, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::rolemenu)
    , connection(connection)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color: white;");
}

rolemenu::~rolemenu()
{
    delete ui;
}

void rolemenu::on_exitButton_clicked()
{
    this->close();
    mainmenu window(connection);
    window.setModal(true);
    window.exec();
}


void rolemenu::on_roleButton_clicked()
{
    try {
        QString login = ui->loginLineEdit->text();
        QString role = ui->roleLineEdit->text();
        if (login.isEmpty() || role.isEmpty()) {
            QMessageBox::warning(this, "Внимание", "Пожалуйста, заполните все поля.");
            return;
        }
        if (login == "Admin1"){
            QMessageBox::warning(this, "Внимание", "Нельзя изменять роль главного администратора");
            return;
        }

        if (role == "Администратор" || role == "Пользователь"){
            QString message = QString("change|%1|%2").arg(login).arg(role);
            connection->sendMessage(message.toStdString());

            QString result = QString::fromStdString(connection->acceptMessage());
            QMessageBox::information(this, "Результат", result);
        }
        else {
            QMessageBox::warning(this, "Внимание", "Некорректный ввод роли. Пожалуйста, введите Администратор или Пользователь.");
            return;
        }

    }
    catch (const runtime_error& error)
    {
        QMessageBox::critical(this, "Ошибка", error.what());
    }
}

