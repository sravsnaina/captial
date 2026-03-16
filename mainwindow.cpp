#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"QTimer"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // 1️⃣ Create socket
        socket = new QTcpSocket(this);

        // 2️⃣ Connect signals
        connect(socket, &QTcpSocket::connected,
                this, &MainWindow::onConnected);

        connect(socket, &QTcpSocket::readyRead,
                this, &MainWindow::onReadyRead);

        connect(socket,
                SIGNAL(error(QAbstractSocket::SocketError)),
                this,
                SLOT(onSocketError(QAbstractSocket::SocketError)));


        // 3️⃣ Connect to server
        socket->connectToHost("127.0.0.1", 12345);
}


void MainWindow::onConnected()
{
    qDebug() << "Connected to server";
}
void MainWindow::onReadyRead()
{
    QByteArray data = socket->readAll();
        QString receivedText = QString::fromUtf8(data);

        // Clear old table data
        ui->tableWidget->clearContents();
        ui->tableWidget->setRowCount(0);

        // Set headers (same as server)
        ui->tableWidget->setColumnCount(4);
        ui->tableWidget->setHorizontalHeaderLabels(
            {"Product Name", "Volume", "Market Capital", "Credit Rating"}
        );

        QStringList rows = receivedText.split("\n", QString::SkipEmptyParts);

        int rowIndex = 0;
        for (const QString &row : rows)
        {
            QStringList columns = row.split(",");

            ui->tableWidget->insertRow(rowIndex);

            for (int col = 0; col < columns.size(); col++)
            {
                QTableWidgetItem *item = new QTableWidgetItem(columns[col]);
                if (col == 1 || col == 3)
                {
                     item->setData(Qt::DisplayRole, QVariant());
                }

                            ui->tableWidget->setItem(rowIndex, col, item);
            }
            rowIndex++;
        }

        qDebug() << "Table data received and displayed";



}

void MainWindow::onSocketError(QAbstractSocket::SocketError)
{
    qDebug() << "Connection failed. Retrying...";
    QTimer::singleShot(2000, this, &MainWindow::tryReconnect);
}

void MainWindow::tryReconnect()
{
    if (socket->state() == QAbstractSocket::UnconnectedState)
    {
        socket->connectToHost("127.0.0.1", 12345);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

