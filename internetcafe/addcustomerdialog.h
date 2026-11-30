#ifndef ADDCUSTOMERDIALOG_H
#define ADDCUSTOMERDIALOG_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class AddCustomerDialog;
}
QT_END_NAMESPACE

class AddCustomerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddCustomerDialog(const QString &customerID,
                               QWidget *parent = nullptr);

    ~AddCustomerDialog();

    void setCustomerDetails(const QString &name,
                            const QString &phone,
                            const QString &username,
                            const QString &bankAccount,
                            double balance);

    QString getFullName() const;
    QString getPhone() const;
    QString getUsername() const;
    QString getBankAccount() const;
    double getBalance() const;

private:
    Ui::AddCustomerDialog *ui;
};

#endif // ADDCUSTOMERDIALOG_H