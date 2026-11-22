#pragma once

#include <QDialog>


struct MatrixParams {
    int n;
    int min;
    int max;
};

namespace Ui {
class ParamsDialog;
}

class ParamsDialog : public QDialog
{
Q_OBJECT
public:
    ParamsDialog(QWidget* parent);
    MatrixParams getParams();
private slots:

    void on_okbutton_clicked();
    void on_cancelbutton_clicked();

private:
    Ui::ParamsDialog* ui;

};
