
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QTableWidgetItem>
#include <QInputDialog>
#include <QMessageBox>
#include <QDateTime>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QLineEdit>
#include <QPushButton>
#include <QVariant>
#include <QStringList>

// Constructor
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    nextComputerNumber = 1;

    sessionTimer = new QTimer(this);

    // Configure computer table
    ui->tableComputers->setColumnCount(4);

    QStringList headers;
    headers << "Computer ID"
            << "Status"
            << "Customer"
            << "Time Used";

    ui->tableComputers->setHorizontalHeaderLabels(headers);

    ui->tableComputers->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableComputers->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    ui->tableComputers->setSelectionMode(
        QAbstractItemView::SingleSelection);

    ui->tableComputers->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    // Clear any rows created in Qt Designer
    ui->tableComputers->setRowCount(0);

    // Add 10 computers at startup
    for (int i = 0; i < 10; i++)
    {
        addComputer();
    }

    // Connect buttons
    connect(ui->btnAddComputer, &QPushButton::clicked,
            this, &MainWindow::addComputer);

    connect(ui->btnRemoveComputer, &QPushButton::clicked,
            this, &MainWindow::removeComputer);

    connect(ui->btnStartSession, &QPushButton::clicked,
            this, &MainWindow::startSession);

    connect(ui->btnEndSession, &QPushButton::clicked,
            this, &MainWindow::endSession);

    // Timer
    connect(sessionTimer, &QTimer::timeout,
            this, &MainWindow::updateSessionTime);

    sessionTimer->start(1000);
}

// Add Computer
void MainWindow::addComputer()
{
    int row = ui->tableComputers->rowCount();

    ui->tableComputers->insertRow(row);

    QString pcID = QString("PC%1").arg(
        nextComputerNumber++, 2, 10, QChar('0'));

    ui->tableComputers->setItem(
        row, 0, new QTableWidgetItem(pcID));

    ui->tableComputers->setItem(
        row, 1, new QTableWidgetItem("Available"));

    ui->tableComputers->setItem(
        row, 2, new QTableWidgetItem("-"));

    ui->tableComputers->setItem(
        row, 3, new QTableWidgetItem("-"));
}

// Remove Computer
void MainWindow::removeComputer()
{
    int row = ui->tableComputers->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a computer first!");
        return;
    }

    QString status = ui->tableComputers
                         ->item(row, 1)->text();

    if (status == "In Use")
    {
        QMessageBox::warning(this, "Warning",
                             "Cannot remove a computer currently in use!");
        return;
    }

    QMessageBox::StandardButton reply;

    reply = QMessageBox::question(
        this, "Confirm",
        "Are you sure you want to remove this computer?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes)
    {
        ui->tableComputers->removeRow(row);
    }
}

// Start Session
void MainWindow::startSession()
{
    int row = ui->tableComputers->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a computer first!");
        return;
    }

    QString status = ui->tableComputers
                         ->item(row, 1)->text();

    if (status == "In Use")
    {
        QMessageBox::warning(this, "Warning",
                             "This computer is already in use!");
        return;
    }

    bool ok;

    QString customer = QInputDialog::getText(
        this,
        "Start Session",
        "Enter customer name:",
        QLineEdit::Normal,
        "",
        &ok
    );

    if (!ok)
        return;

    if (customer.trimmed().isEmpty())
    {
        QMessageBox::warning(this, "Warning",
                             "Customer name cannot be empty!");
        return;
    }

    ui->tableComputers->item(row, 1)->setText("In Use");

    ui->tableComputers->item(row, 2)->setText(customer);

    QTableWidgetItem *timeItem =
        ui->tableComputers->item(row, 3);

    timeItem->setData(
        Qt::UserRole,
        QDateTime::currentDateTime()
    );

    timeItem->setText("00:00:00");
}

// End Session
void MainWindow::endSession()
{
    int row = ui->tableComputers->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a computer first!");
        return;
    }

    QString status = ui->tableComputers
                         ->item(row, 1)->text();

    if (status != "In Use")
    {
        QMessageBox::warning(this, "Warning",
                             "This computer is not currently in use!");
        return;
    }

    QTableWidgetItem *timeItem =
        ui->tableComputers->item(row, 3);

    QDateTime startTime =
        timeItem->data(Qt::UserRole).toDateTime();

    qint64 seconds = startTime.secsTo(
        QDateTime::currentDateTime()
    );

    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int remainingSeconds = seconds % 60;

    QString duration = QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
        .arg(minutes, 2, 10, QChar('0'))
        .arg(remainingSeconds, 2, 10, QChar('0'));

    ui->tableComputers->item(row, 1)->setText("Available");

    ui->tableComputers->item(row, 2)->setText("-");

    timeItem->setText(duration);

    timeItem->setData(Qt::UserRole, QVariant());
}

// Update Session Time
void MainWindow::updateSessionTime()
{
    for (int row = 0; row < ui->tableComputers->rowCount(); row++)
    {
        QTableWidgetItem *statusItem = ui->tableComputers->item(row, 1);
        QTableWidgetItem *timeItem = ui->tableComputers->item(row, 3);

        // Skip rows with missing cells
        if (statusItem == nullptr || timeItem == nullptr)
            continue;

        if (statusItem->text() == "In Use")
        {
            QDateTime startTime = timeItem->data(Qt::UserRole).toDateTime();

            if (!startTime.isValid())
                continue;

            int seconds = startTime.secsTo(QDateTime::currentDateTime());

            int hours = seconds / 3600;
            int minutes = (seconds % 3600) / 60;
            int remainingSeconds = seconds % 60;

            timeItem->setText(
                QString("%1:%2:%3")
                    .arg(hours, 2, 10, QChar('0'))
                    .arg(minutes, 2, 10, QChar('0'))
                    .arg(remainingSeconds, 2, 10, QChar('0'))
            );
        }
    }
}

// Destructor
MainWindow::~MainWindow()
{
    delete ui;
}
