#ifndef REGISTERWINDOW_H
#define REGISTERWINDOW_H

#include <QDialog>
#include "connection.h"

namespace Ui {
class registerwindow;
}

class registerwindow : public QDialog
{
    Q_OBJECT

public:
    explicit registerwindow(Connection* connection, QWidget *parent = nullptr);
    ~registerwindow();

private slots:
    void on_exitButton_clicked();

    void on_registerButton_clicked();

private:
    Ui::registerwindow *ui;
    Connection *connection;
};

#endif // REGISTERWINDOW_H
