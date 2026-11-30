#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "addcustomerdialog.h"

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
#include <QDialog>
#include <QtMath>
#include <QComboBox>
#include <QTableWidget>

// Constructor
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    nextComputerNumber = 1;
    nextCustomerNumber = 1;
    nextOrderNumber = 1;

    sessionTimer = new QTimer(this);

    // Configure computer table
    ui->tableComputers->setColumnCount(4);

    QStringList computerHeaders;
    computerHeaders << "Computer ID"
                    << "Status"
                    << "Customer"
                    << "Time Used";

    ui->tableComputers->setHorizontalHeaderLabels(computerHeaders);

    ui->tableComputers->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableComputers->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    ui->tableComputers->setSelectionMode(
        QAbstractItemView::SingleSelection);

    ui->tableComputers->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    ui->tableComputers->setRowCount(0);

    // Add 30 computers at startup
    for (int i = 0; i < 30; i++)
    {
        addComputer();
    }

    // Configure customer table
    ui->tableCustomers->setColumnCount(7);

    QStringList customerHeaders;
    customerHeaders << "Customer ID"
                    << "Full Name"
                    << "Phone Number"
                    << "Username"
                    << "Bank Account ID"
                    << "Balance (VND)"
                    << "Outstanding Debt (VND)";

    ui->tableCustomers->setHorizontalHeaderLabels(customerHeaders);

    ui->tableCustomers->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableCustomers->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    ui->tableCustomers->setSelectionMode(
        QAbstractItemView::SingleSelection);

    ui->tableCustomers->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    ui->tableCustomers->setRowCount(0);

    // Computer buttons
    connect(ui->btnAddComputer, &QPushButton::clicked,
            this, &MainWindow::addComputer);

    connect(ui->btnRemoveComputer, &QPushButton::clicked,
            this, &MainWindow::removeComputer);

    connect(ui->btnStartSession, &QPushButton::clicked,
            this, &MainWindow::startSession);

    connect(ui->btnEndSession, &QPushButton::clicked,
            this, &MainWindow::endSession);

    // Customer buttons
    connect(ui->btnAddCustomer, &QPushButton::clicked,
            this, &MainWindow::addCustomer);

    connect(ui->btnEditCustomer, &QPushButton::clicked,
            this, &MainWindow::editCustomer);

    connect(ui->btnDeleteCustomer, &QPushButton::clicked,
            this, &MainWindow::deleteCustomer);

    connect(ui->btnSearchCustomer, &QPushButton::clicked,
            this, &MainWindow::searchCustomers);

    connect(ui->btnShowAllCustomers, &QPushButton::clicked,
            this, &MainWindow::showAllCustomers);

    // Also search when pressing Enter
    connect(ui->txtSearchCustomer, &QLineEdit::returnPressed,
            this, &MainWindow::searchCustomers);

    // Timer
    connect(sessionTimer, &QTimer::timeout,
            this, &MainWindow::updateSessionTime);

    sessionTimer->start(1000);

    // Order method
    ui->cmbOrderMethod->addItem("Customer");
    ui->cmbOrderMethod->addItem("Computer");

    // Products table
    ui->tableProducts->setColumnCount(4);
    ui->tableProducts->setHorizontalHeaderLabels(
        {"Product ID", "Product Name", "Category", "Price (VND)"}
    );
    ui->tableProducts->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableProducts->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableProducts->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableProducts->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Current order table
    ui->tableOrder->setColumnCount(4);
    ui->tableOrder->setHorizontalHeaderLabels(
        {"Product Name", "Quantity", "Unit Price", "Subtotal"}
    );
    ui->tableOrder->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableOrder->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableOrder->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableOrder->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Sample products
    products.append({"P001", "Mineral Water", "Drink", 10000});
    products.append({"P002", "Coca Cola", "Drink", 12000});
    products.append({"P003", "Coffee", "Drink", 20000});
    products.append({"P004", "Instant Noodles", "Food", 15000});
    products.append({"P005", "Sandwich", "Food", 25000});

    connect(ui->cmbOrderTarget, &QComboBox::currentIndexChanged,
            this, [this](int index)
    {
        if (index < 0)
        {
            currentOrderCustomerId.clear();
            return;
        }

        if (ui->cmbOrderMethod->currentText() == "Customer")
        {
            currentOrderCustomerId =
                ui->cmbOrderTarget->currentData().toString();
        }
        else
        {
            int row = ui->cmbOrderTarget->currentData().toInt();

            QTableWidgetItem *customerItem =
                ui->tableComputers->item(row, 2);

            currentOrderCustomerId =
                customerItem->data(Qt::UserRole).toString();
        }
    });
    // Order history table
    ui->tableOrderHistory->setColumnCount(5);

    ui->tableOrderHistory->setHorizontalHeaderLabels(
        {"Order ID", "Customer ID", "Customer Name",
        "Items", "Total (VND)"}
    );

    ui->tableOrderHistory->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableOrderHistory->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    ui->tableOrderHistory->setSelectionMode(
        QAbstractItemView::SingleSelection);

    ui->tableOrderHistory->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    displayProducts();
    displayOrder();
    updateOrderTarget();

    // Button connections
    connect(ui->cmbOrderMethod, &QComboBox::currentTextChanged,
            this, &MainWindow::updateOrderTarget);

    connect(ui->btnAddToOrder, &QPushButton::clicked,
            this, &MainWindow::addToOrder);

    connect(ui->btnRemoveFromOrder, &QPushButton::clicked,
            this, &MainWindow::removeFromOrder);

    connect(ui->btnCheckout, &QPushButton::clicked,
            this, &MainWindow::checkout);
    connect(ui->btnViewOrderDetails, &QPushButton::clicked,
            this, &MainWindow::viewOrderDetails);
}

// ==============================
// COMPUTER FUNCTIONS
// ==============================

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

    // Store hourly rate
    double hourlyRate = (row < 25) ? 10000 : 50000;

    ui->tableComputers->item(row, 0)->setData(
        Qt::UserRole + 1, hourlyRate);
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

    QString status = ui->tableComputers->item(row, 1)->text();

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

    QString status = ui->tableComputers->item(row, 1)->text();

    if (status == "In Use")
    {
        QMessageBox::warning(this, "Warning",
                             "This computer is already in use!");
        return;
    }

    // Check whether customers exist
    if (customers.isEmpty())
    {
        QMessageBox::warning(this, "Warning",
                             "There are no registered customers!");
        return;
    }

    // Create customer selection list
    QStringList customerList;

    for (int i = 0; i < customers.size(); i++)
    {
        customerList << customers[i].id + " - "
                     + customers[i].fullName;
    }

    bool ok;

    QString selectedCustomer = QInputDialog::getItem(
        this,
        "Start Session",
        "Select a customer:",
        customerList,
        0,
        false,
        &ok
    );

    if (!ok)
        return;

    // Find selected customer
    int customerIndex = customerList.indexOf(selectedCustomer);

    if (customerIndex < 0)
        return;

    QString customerID = customers[customerIndex].id;
    QString customerName = customers[customerIndex].fullName;

    // Check whether customer is already using another computer
    for (int i = 0; i < ui->tableComputers->rowCount(); i++)
    {
        if (i == row)
            continue;

        QTableWidgetItem *customerItem =
            ui->tableComputers->item(i, 2);

        if (customerItem != nullptr &&
            customerItem->data(Qt::UserRole).toString() == customerID)
        {
            QMessageBox::warning(
                this,
                "Warning",
                "This customer is already using another computer!"
            );
            return;
        }
    }

    // Start session
    ui->tableComputers->item(row, 1)->setText("In Use");

    QTableWidgetItem *customerItem =
        ui->tableComputers->item(row, 2);

    customerItem->setText(customerName);

    // Store customer ID inside the table item
    customerItem->setData(Qt::UserRole, customerID);

    QTableWidgetItem *timeItem =
        ui->tableComputers->item(row, 3);

    timeItem->setData(
        Qt::UserRole,
        QDateTime::currentDateTime()
    );

    timeItem->setText("00:00:00");

    QMessageBox::information(
        this,
        "Success",
        customerName + " has started a session!"
    );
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

    QString status = ui->tableComputers->item(row, 1)->text();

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
        QDateTime::currentDateTime());

    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int remainingSeconds = seconds % 60;

    QString duration = QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
        .arg(minutes, 2, 10, QChar('0'))
        .arg(remainingSeconds, 2, 10, QChar('0'));

    // Find customer
    QTableWidgetItem *customerItem =
        ui->tableComputers->item(row, 2);

    QString customerID =
        customerItem->data(Qt::UserRole).toString();

    int customerIndex = -1;

    for (int i = 0; i < customers.size(); i++)
    {
        if (customers[i].id == customerID)
        {
            customerIndex = i;
            break;
        }
    }

    if (customerIndex < 0)
    {
        QMessageBox::critical(
            this, "Error",
            "Could not find the customer for this session!");
        return;
    }

    // Get computer hourly rate
    double hourlyRate =
        ui->tableComputers->item(row, 0)
            ->data(Qt::UserRole + 1).toDouble();

    // Calculate cost (rounded up to the nearest minute)
    double totalCost =
        qCeil(seconds / 60.0) * hourlyRate / 60.0;

    // Deduct balance
    double &balance = customers[customerIndex].balance;
    double &debt = customers[customerIndex].debt;

    double amountPaid = qMin(balance, totalCost);
    double unpaidAmount = totalCost - amountPaid;

    balance -= amountPaid;
    debt += unpaidAmount;

    // Reset computer
    ui->tableComputers->item(row, 1)->setText("Available");

    customerItem->setText("-");
    customerItem->setData(Qt::UserRole, QVariant());

    timeItem->setText(duration);
    timeItem->setData(Qt::UserRole, QVariant());

    // Refresh customer table
    displayCustomers();

    // Show billing information
    QMessageBox::information(
        this,
        "Session Ended",
        "Customer: " + customers[customerIndex].fullName +
        "\nDuration: " + duration +
        "\nHourly Rate: " + QString::number(hourlyRate, 'f', 0) +
        " VND" +
        "\nTotal Cost: " + QString::number(totalCost, 'f', 0) +
        " VND" +
        "\nAmount Paid: " + QString::number(amountPaid, 'f', 0) +
        " VND" +
        "\nUnpaid Debt: " + QString::number(unpaidAmount, 'f', 0) +
        " VND"
    );
}

// Update Session Time
void MainWindow::updateSessionTime()
{
    for (int row = 0; row < ui->tableComputers->rowCount(); row++)
    {
        QTableWidgetItem *statusItem =
            ui->tableComputers->item(row, 1);

        QTableWidgetItem *timeItem =
            ui->tableComputers->item(row, 3);

        if (statusItem == nullptr || timeItem == nullptr)
            continue;

        if (statusItem->text() == "In Use")
        {
            QDateTime startTime =
                timeItem->data(Qt::UserRole).toDateTime();

            if (!startTime.isValid())
                continue;

            int seconds = startTime.secsTo(
                QDateTime::currentDateTime());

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

// ==============================
// CUSTOMER FUNCTIONS
// ==============================

// Display all customers
void MainWindow::displayCustomers()
{
    ui->tableCustomers->setRowCount(0);

    for (int i = 0; i < customers.size(); i++)
    {
        int row = ui->tableCustomers->rowCount();

        ui->tableCustomers->insertRow(row);

        ui->tableCustomers->setItem(
            row, 0, new QTableWidgetItem(customers[i].id));

        ui->tableCustomers->setItem(
            row, 1, new QTableWidgetItem(customers[i].fullName));

        ui->tableCustomers->setItem(
            row, 2, new QTableWidgetItem(customers[i].phone));

        ui->tableCustomers->setItem(
            row, 3, new QTableWidgetItem(customers[i].username));

        ui->tableCustomers->setItem(
            row, 4, new QTableWidgetItem(customers[i].bankAccount));

        ui->tableCustomers->setItem(
            row, 5, new QTableWidgetItem(
                QString::number(customers[i].balance, 'f', 0)));

        ui->tableCustomers->setItem(
            row, 6, new QTableWidgetItem(
                QString::number(customers[i].debt, 'f', 0)));
    }
}

// Add Customer
void MainWindow::addCustomer()
{
    QString customerID = QString("KH%1").arg(
        nextCustomerNumber, 3, 10, QChar('0'));

    AddCustomerDialog dialog(customerID, this);

    if (dialog.exec() == QDialog::Accepted)
    {
        Customer customer;

        customer.id = customerID;
        customer.fullName = dialog.getFullName();
        customer.phone = dialog.getPhone();
        customer.username = dialog.getUsername();
        customer.bankAccount = dialog.getBankAccount();
        customer.balance = dialog.getBalance();

        customers.append(customer);

        nextCustomerNumber++;

        displayCustomers();

        QMessageBox::information(
            this, "Success",
            "Customer added successfully!");
    }
}

// Edit Customer
void MainWindow::editCustomer()
{
    int row = ui->tableCustomers->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a customer first!");
        return;
    }

    QString customerID =
        ui->tableCustomers->item(row, 0)->text();

    int index = -1;

    for (int i = 0; i < customers.size(); i++)
    {
        if (customers[i].id == customerID)
        {
            index = i;
            break;
        }
    }

    if (index < 0)
        return;

    AddCustomerDialog dialog(customerID, this);

    dialog.setWindowTitle("Edit Customer");

    dialog.setCustomerDetails(
        customers[index].fullName,
        customers[index].phone,
        customers[index].username,
        customers[index].bankAccount,
        customers[index].balance
    );

    if (dialog.exec() == QDialog::Accepted)
    {
        customers[index].fullName = dialog.getFullName();
        customers[index].phone = dialog.getPhone();
        customers[index].username = dialog.getUsername();
        customers[index].bankAccount = dialog.getBankAccount();
        customers[index].balance = dialog.getBalance();

        displayCustomers();

        QMessageBox::information(
            this, "Success",
            "Customer updated successfully!");
    }
}

// Delete Customer
void MainWindow::deleteCustomer()
{
    int row = ui->tableCustomers->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a customer first!");
        return;
    }

    QString customerID =
        ui->tableCustomers->item(row, 0)->text();
    // Check whether customer is currently using a computer
    for (int i = 0; i < ui->tableComputers->rowCount(); i++)
    {
        QTableWidgetItem *customerItem =
            ui->tableComputers->item(i, 2);

        if (customerItem != nullptr &&
            customerItem->data(Qt::UserRole).toString() == customerID)
        {
            QMessageBox::warning(
                this,
                "Warning",
                "Cannot delete a customer who is currently using a computer!"
            );
            return;
        }
    }
    QMessageBox::StandardButton reply;

    reply = QMessageBox::question(
        this, "Confirm",
        "Are you sure you want to delete customer "
            + customerID + "?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes)
    {
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].id == customerID)
            {
                customers.removeAt(i);
                break;
            }
        }

        displayCustomers();
    }
}

// Search Customers
void MainWindow::searchCustomers()
{
    QString keyword =
        ui->txtSearchCustomer->text().trimmed();

    for (int row = 0;
         row < ui->tableCustomers->rowCount();
         row++)
    {
        bool match = false;

        for (int column = 0; column < 5; column++)
        {
            QTableWidgetItem *item =
                ui->tableCustomers->item(row, column);

            if (item != nullptr &&
                item->text().contains(
                    keyword, Qt::CaseInsensitive))
            {
                match = true;
                break;
            }
        }

        ui->tableCustomers->setRowHidden(row, !match);
    }
}

// Show All Customers
void MainWindow::showAllCustomers()
{
    ui->txtSearchCustomer->clear();

    for (int row = 0;
         row < ui->tableCustomers->rowCount();
         row++)
    {
        ui->tableCustomers->setRowHidden(row, false);
    }
}

// Display Products
void MainWindow::displayProducts()
{
    ui->tableProducts->setRowCount(0);

    for (int i = 0; i < products.size(); i++)
    {
        int row = ui->tableProducts->rowCount();
        ui->tableProducts->insertRow(row);

        ui->tableProducts->setItem(
            row, 0, new QTableWidgetItem(products[i].id));

        ui->tableProducts->setItem(
            row, 1, new QTableWidgetItem(products[i].name));

        ui->tableProducts->setItem(
            row, 2, new QTableWidgetItem(products[i].category));

        ui->tableProducts->setItem(
            row, 3, new QTableWidgetItem(
                QString::number(products[i].price, 'f', 0)));
    }
}

// Display Current Order
void MainWindow::displayOrder()
{
    ui->tableOrder->setRowCount(0);

    for (int i = 0; i < currentOrder.size(); i++)
    {
        int row = ui->tableOrder->rowCount();
        ui->tableOrder->insertRow(row);

        double subtotal =
            currentOrder[i].product.price * currentOrder[i].quantity;

        ui->tableOrder->setItem(
            row, 0, new QTableWidgetItem(currentOrder[i].product.name));

        ui->tableOrder->setItem(
            row, 1, new QTableWidgetItem(
                QString::number(currentOrder[i].quantity)));

        ui->tableOrder->setItem(
            row, 2, new QTableWidgetItem(
                QString::number(currentOrder[i].product.price, 'f', 0)));

        ui->tableOrder->setItem(
            row, 3, new QTableWidgetItem(
                QString::number(subtotal, 'f', 0)));
    }

    updateOrderTotal();
}

// Update Order Total
void MainWindow::updateOrderTotal()
{
    double total = 0;

    for (int i = 0; i < currentOrder.size(); i++)
    {
        total += currentOrder[i].product.price
                 * currentOrder[i].quantity;
    }

    ui->lblTotal->setText(
        "Total: " + QString::number(total, 'f', 0) + " VND");
}

void MainWindow::updateOrderTarget()
{
    ui->cmbOrderTarget->clear();
    currentOrderCustomerId.clear();

    if (ui->cmbOrderMethod->currentText() == "Customer")
    {
        for (int i = 0; i < customers.size(); i++)
        {
            ui->cmbOrderTarget->addItem(
                customers[i].id + " - " + customers[i].fullName,
                customers[i].id);
        }

        if (ui->cmbOrderTarget->count() > 0)
            currentOrderCustomerId =
                ui->cmbOrderTarget->currentData().toString();
    }
    else
    {
        for (int i = 0; i < ui->tableComputers->rowCount(); i++)
        {
            if (ui->tableComputers->item(i, 1)->text() == "In Use")
            {
                QString pcID =
                    ui->tableComputers->item(i, 0)->text();

                QString customerID =
                    ui->tableComputers->item(i, 2)
                        ->data(Qt::UserRole).toString();

                if (!customerID.isEmpty())
                {
                    ui->cmbOrderTarget->addItem(pcID, i);
                }
            }
        }

        if (ui->cmbOrderTarget->count() > 0)
        {
            int row = ui->cmbOrderTarget->currentData().toInt();

            currentOrderCustomerId =
                ui->tableComputers->item(row, 2)
                    ->data(Qt::UserRole).toString();
        }
    }
}

// Add to Order
void MainWindow::addToOrder()
{
    int row = ui->tableProducts->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(
            this, "Warning",
            "Please select a product first!");
        return;
    }

    int quantity = 1;

    bool ok;
    quantity = QInputDialog::getInt(
        this,
        "Product Quantity",
        "Enter quantity:",
        1,
        1,
        100,
        1,
        &ok
    );

    if (!ok)
        return;

    Product selectedProduct = products[row];

    // Check whether product is already in the cart
    for (int i = 0; i < currentOrder.size(); i++)
    {
        if (currentOrder[i].product.id == selectedProduct.id)
        {
            currentOrder[i].quantity += quantity;
            displayOrder();
            return;
        }
    }

    // Add new product to cart
    OrderItem item;
    item.product = selectedProduct;
    item.quantity = quantity;

    currentOrder.append(item);

    displayOrder();
}

// Remove from Order
void MainWindow::removeFromOrder()
{
    int row = ui->tableOrder->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(
            this, "Warning",
            "Please select an item to remove!");
        return;
    }

    currentOrder.removeAt(row);

    displayOrder();
}

// Checkout
void MainWindow::checkout()
{
    if (currentOrder.isEmpty())
    {
        QMessageBox::warning(
            this, "Warning",
            "Your order is empty!");
        return;
    }

    if (currentOrderCustomerId.isEmpty())
    {
        QMessageBox::warning(
            this, "Warning",
            "Please select a customer or computer first!");
        return;
    }

    // Find customer
    int customerIndex = -1;

    for (int i = 0; i < customers.size(); i++)
    {
        if (customers[i].id == currentOrderCustomerId)
        {
            customerIndex = i;
            break;
        }
    }

    if (customerIndex < 0)
    {
        QMessageBox::warning(
            this, "Error",
            "Customer not found!");
        return;
    }

    // Calculate total
    double total = 0;

    for (int i = 0; i < currentOrder.size(); i++)
    {
        total += currentOrder[i].product.price
                 * currentOrder[i].quantity;
    }

    // Deduct balance and add remaining amount to debt
    double &balance = customers[customerIndex].balance;
    double &debt = customers[customerIndex].debt;

    double amountPaid = qMin(balance, total);
    double unpaidAmount = total - amountPaid;

    balance -= amountPaid;
    debt += unpaidAmount;

    // Save order history
    Order completedOrder;

    completedOrder.orderId = QString("ORD%1").arg(
        nextOrderNumber++, 3, 10, QChar('0'));

    completedOrder.customerId = currentOrderCustomerId;

    completedOrder.customerName =
        customers[customerIndex].fullName;

    completedOrder.items = currentOrder;
    completedOrder.total = total;

    orderHistory.append(completedOrder);

    displayOrderHistory();

    // Clear cart
    currentOrder.clear();
    currentOrderCustomerId.clear();

    displayOrder();
    displayCustomers();
    updateOrderTarget();

    QMessageBox::information(
        this,
        "Checkout Successful",
        "Customer: " + customers[customerIndex].fullName +
        "\nTotal: " + QString::number(total, 'f', 0) + " VND" +
        "\nAmount Paid: " + QString::number(amountPaid, 'f', 0) + " VND" +
        "\nUnpaid Debt: " + QString::number(unpaidAmount, 'f', 0) + " VND"
    );
}

// Display Order History
void MainWindow::displayOrderHistory()
{
    ui->tableOrderHistory->setRowCount(0);

    for (int i = 0; i < orderHistory.size(); i++)
    {
        int row = ui->tableOrderHistory->rowCount();
        ui->tableOrderHistory->insertRow(row);

        int totalItems = 0;

        for (int j = 0; j < orderHistory[i].items.size(); j++)
        {
            totalItems += orderHistory[i].items[j].quantity;
        }

        ui->tableOrderHistory->setItem(
            row, 0,
            new QTableWidgetItem(orderHistory[i].orderId));

        ui->tableOrderHistory->setItem(
            row, 1,
            new QTableWidgetItem(orderHistory[i].customerId));

        ui->tableOrderHistory->setItem(
            row, 2,
            new QTableWidgetItem(orderHistory[i].customerName));

        ui->tableOrderHistory->setItem(
            row, 3,
            new QTableWidgetItem(QString::number(totalItems)));

        ui->tableOrderHistory->setItem(
            row, 4,
            new QTableWidgetItem(
                QString::number(orderHistory[i].total, 'f', 0)));
    }
}

// View Order Details
void MainWindow::viewOrderDetails()
{
    int row = ui->tableOrderHistory->currentRow();

    if (row < 0 || row >= orderHistory.size())
    {
        QMessageBox::warning(
            this, "Warning",
            "Please select an order first!");
        return;
    }

    const Order &order = orderHistory[row];

    QString details;

    details += "Order ID: " + order.orderId + "\n";
    details += "Customer: " + order.customerName + "\n";
    details += "Customer ID: " + order.customerId + "\n\n";
    details += "Purchased Items:\n";

    for (int i = 0; i < order.items.size(); i++)
    {
        const OrderItem &item = order.items[i];

        double subtotal =
            item.product.price * item.quantity;

        details += item.product.name
            + " x " + QString::number(item.quantity)
            + " = " + QString::number(subtotal, 'f', 0)
            + " VND\n";
    }

    details += "\nTotal: "
        + QString::number(order.total, 'f', 0)
        + " VND";

    QMessageBox::information(
        this, "Order Details", details);
}

// Destructor
MainWindow::~MainWindow()
{
    delete ui;
}