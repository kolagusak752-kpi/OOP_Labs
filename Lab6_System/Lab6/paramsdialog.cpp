#include "paramsdialog.h"
#include "ui_paramsdialog.h"
#include <QMessageBox>

ParamsDialog::ParamsDialog(QWidget* parent):
    QDialog(parent),
    ui(new Ui::ParamsDialog())
{
    ui->setupUi(this);
}

void ParamsDialog::on_okbutton_clicked()
{
    if(ui->minBox->value() > ui->maxBox->value()) {
        QMessageBox::warning(this, "Помилка", "Мінімальне значення не можу бути більше за максимальне");
        return;
    }
    accept();
}


void ParamsDialog::on_cancelbutton_clicked()
{
    reject();
}

MatrixParams ParamsDialog::getParams() {
    return {ui->nBox->value(), ui->minBox->value(), ui->maxBox->value()};
}