#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QRandomGenerator>
#include <QClipboard>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Object2");
    this->tableWidget = new QTableWidget();
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    this->setCentralWidget(tableWidget);
    this->setStyleSheet(
        "QTableWidget { background-color: white; color: #1e1e1e; gridline-color: #cccccc; }"
        "QHeaderView::section { background-color: #f0f0f0; color: #1e1e1e; }"
        "QTableCornerButton::section { background-color: #f0f0f0; }"
        );
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::nativeEvent(const QByteArray& eventType, void* message, qintptr* result) {
    if(eventType == "windows_generic_MSG") {
        MSG* msg = static_cast<MSG*>(message);
        if(msg->message == WM_COPYDATA) {
            this->showNormal();
            COPYDATASTRUCT* cds = reinterpret_cast<COPYDATASTRUCT*>(msg->lParam);
            if(cds && cds->dwData == 1 && cds->cbData == sizeof(MatrixParams)) {
                MatrixParams params;
                memcpy(&params, cds->lpData, cds->cbData);
                generateStringMatrix(params.n, params.min, params.max);
                if(result) *result = 1;
                return true;
            }
        }
    }
    return QMainWindow::nativeEvent(eventType, message, result);
}

void MainWindow::generateStringMatrix(int n, int minVal, int maxVal)
{
    if (n <= 0) return ;
    if (minVal > maxVal) std::swap(minVal, maxVal);

    tableWidget->clear();
    tableWidget->setRowCount(n);
    tableWidget->setColumnCount(n);

    QString clipboardText;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int val = QRandomGenerator::global()->bounded(minVal, maxVal + 1);

            QTableWidgetItem* item = new QTableWidgetItem(QString::number(val));
            item->setTextAlignment(Qt::AlignCenter);
            tableWidget->setItem(i, j, item);

            clipboardText += QString::number(val);
            if (j < n - 1) clipboardText += "\t";
        }
        if (i < n - 1) clipboardText += "\n";
    }

    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setText(clipboardText);
}