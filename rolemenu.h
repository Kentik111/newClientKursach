#ifndef ROLEMENU_H
#define ROLEMENU_H

#include <QDialog>
#include "connection.h"

namespace Ui {
class rolemenu;
}

class rolemenu : public QDialog
{
    Q_OBJECT

public:
    explicit rolemenu(Connection *connection, QWidget *parent = nullptr);
    ~rolemenu();

private slots:
    void on_exitButton_clicked();

    void on_roleButton_clicked();

private:
    Ui::rolemenu *ui;
    Connection *connection;
};

#endif // ROLEMENU_H
