#pragma once

#include <QMainWindow>
#include <windows.h>
#include "QTableWidget"

struct MatrixParams {
    int n;
    int min;
    int max;
};

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    bool nativeEvent(const QByteArray& eventType, void* message, qintptr* result) override;
    void generateStringMatrix(int n, int min, int max);

private:
    Ui::MainWindow *ui;
    QTableWidget* tableWidget;

};

