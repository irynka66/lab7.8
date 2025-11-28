#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    timer = new QTimer(this);
    timer->setInterval(1000);

    connect(timer, &QTimer::timeout, this, &MainWindow::updateCountdown);

    connect(ui->dateEdit, &QDateEdit::dateChanged, this, &MainWindow::setNewDate);

    ui->labelInfo->setText("Оберіть дату для відліку");

    ui->dateEdit->setDate(QDate::currentDate());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setNewDate(const QDate &date)
{
    targetDate = QDateTime(date, QTime(0, 0, 0));

    timer->start();
    updateCountdown();
}

void MainWindow::updateCountdown()
{
    if (!targetDate.isValid())
        return;

    QDateTime now = QDateTime::currentDateTime();
    qint64 secs = now.secsTo(targetDate);

    if (secs <= 0)
    {
        timer->stop();
        ui->labelInfo->setText("Час вийшов!");
        QMessageBox::information(this, "Готово", "Обрана дата настала!");
        return;
    }

    qint64 days = secs / 86400;
    qint64 hours = (secs % 86400) / 3600;
    qint64 minutes = (secs % 3600) / 60;
    qint64 seconds = secs % 60;

    ui->labelInfo->setText(
        QString("Залишилось: %1 дн, %2 год, %3 хв, %4 сек")
            .arg(days)
            .arg(hours, 2, 10, QChar('0'))
            .arg(minutes, 2, 10, QChar('0'))
            .arg(seconds, 2, 10, QChar('0'))
        );
}
