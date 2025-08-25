#ifndef USERMENU_H
#define USERMENU_H

#include <QDialog>
#include "connection.h"

namespace Ui {
class usermenu;
}

class usermenu : public QDialog
{
    Q_OBJECT

public:
    explicit usermenu(Connection* connection, QWidget *parent = nullptr);
    ~usermenu();

private slots:
    void on_exitButton_clicked();

    void on_shopButton_clicked();

    void on_productButton_clicked();

private:
    Ui::usermenu *ui;
    Connection *connection;
};

#endif // USERMENU_H
