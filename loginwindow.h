#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include "connection.h"

namespace Ui {
class loginwindow;
}

class loginwindow : public QDialog
{
    Q_OBJECT

public:
    explicit loginwindow(Connection* connection, QWidget *parent = nullptr);
    ~loginwindow();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_loginButton_clicked();

private:
    Ui::loginwindow *ui;
    Connection *connection;
};

#endif // LOGINWINDOW_H
