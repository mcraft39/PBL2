#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QVector>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct Customer
{
    QString id;
    QString fullName;
    QString phone;
    QString username;
    QString bankAccount;
    double balance;
    double debt = 0;
};

struct Product
{
    QString id;
    QString name;
    QString category;
    double price;
};

struct OrderItem
{
    Product product;
    int quantity;
};

struct Order
{
    QString orderId;
    QString customerId;
    QString customerName;
    QVector<OrderItem> items;
    double total;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QTimer *sessionTimer;
    int nextComputerNumber;
    int nextCustomerNumber;

    QVector<Customer> customers;
    QVector<Product> products;
    QVector<OrderItem> currentOrder;
    QVector<Order> orderHistory;
    QString currentOrderCustomerId;

    void displayCustomers();
    void searchCustomers();

    void displayProducts();
    void displayOrder();
    void updateOrderTotal();
    void updateOrderTarget();

    int nextOrderNumber;
    void displayOrderHistory();

private slots:
    void addComputer();
    void removeComputer();
    void startSession();
    void endSession();
    void updateSessionTime();

    void addCustomer();
    void editCustomer();
    void deleteCustomer();
    void showAllCustomers();

    void addToOrder();
    void removeFromOrder();
    void checkout();
    void viewOrderDetails();
};

#endif // MAINWINDOW_H