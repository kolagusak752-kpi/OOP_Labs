#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QClipboard>
#include <QApplication>
#include <cmath>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Object3");
    resultLabel = new QLabel("Очікування даних...", this);
    resultLabel->setAlignment(Qt::AlignCenter);

    QFont font = resultLabel->font();
    font.setPointSize(16);
    font.setBold(true);
    resultLabel->setFont(font);
    resultLabel->setStyleSheet("background-color: white; color: #1e1e1e;");
    this->setCentralWidget(resultLabel);
}

MainWindow::~MainWindow()
{
    delete ui;
}


bool MainWindow::nativeEvent(const QByteArray &eventType, void *message, qintptr *result)
{
    if (eventType == "windows_generic_MSG") {
        MSG *msg = static_cast<MSG*>(message);
        if (msg->message == WM_READ_CLIPBOARD) {
            processMatrixFromClipboard();

            this->showNormal();
            this->raise();
            this->activateWindow();

            if (result) *result = 1;
            return true;
        }
    }
    return QMainWindow::nativeEvent(eventType, message, result);
}

void MainWindow::processMatrixFromClipboard() {
    QClipboard* clipboard = QApplication::clipboard();
    QString textMatrix = clipboard->text();
    if(textMatrix.isEmpty()) {
        resultLabel->setText("Буфер обміну порожній");
        return;
    }
    QStringList rowsList = textMatrix.split("\n", Qt::SkipEmptyParts);
    std::vector<std::vector<double>> matrix;
    for(QString& strRow : rowsList) {
        QStringList rowValuesList = strRow.trimmed().split("\t");
        std::vector<double> row;
        for(QString& strValue : rowValuesList) {
            row.push_back(strValue.toDouble());
        }
        matrix.push_back(std::move(row));
    }
    if(matrix.empty()) return;

    double det = calculateDeterminant(matrix);
    QString stringDet = QString::number(std::round(det));
    resultLabel->setText("Детермінант: " + stringDet);
    return;

}

double MainWindow::calculateDeterminant(std::vector<std::vector<double>> a) {
    int n = a.size();
    double det = 1;
    if(n == 1) {
        det = a[0][0];
        return det;
    }
    for(int i = 0; i < n - 1; i++) {
        if(a[i][i] == 0) {
            for(int y = i + 1; y < n; y++) {
                if(a[y][i] != 0) {
                    std::swap(a[i], a[y]);
                    det = -det;
                    break;
                }
                if(y == n - 1) {
                    det = 0;
                    return det;
                }
            }
        }
        for(int j = i + 1; j < n; j++) {
            double k = a[j][i] / a[i][i];
            for(int x = i; x < n; x++) {
                double newVal = a[j][x] - k * a[i][x];
                a[j][x] = newVal;
            }
        }
    }
    if(a[n - 1][n - 1] == 0) {
        det = 0;
        return det;
    }

    for(int i = 0; i < n; i++) {
        det *= a[i][i];
    }

    return det;
}


















