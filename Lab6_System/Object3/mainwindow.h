#pragma once

#include <QMainWindow>
#include <QLabel>
#include <vector>
#include <windows.h>

#define WM_READ_CLIPBOARD (WM_USER + 1)

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool nativeEvent(const QByteArray &eventType, void *message, qintptr *result) override;

private:
    Ui::MainWindow *ui;
    QLabel* resultLabel;

    void processMatrixFromClipboard();
    double calculateDeterminant(std::vector<std::vector<double>> a);
};
