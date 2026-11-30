#include "addcustomerdialog.h"
#include "ui_addcustomerdialog.h"

#include <QMessageBox>
#include <QPushButton>

AddCustomerDialog::AddCustomerDialog(const QString &customerID,
                                     QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddCustomerDialog)
{
    ui->setupUi(this);

    ui->txtCustomerID->setText(customerID);
    ui->txtCustomerID->setReadOnly(true);

    connect(ui->btnSave, &QPushButton::clicked, this, [this]()
    {
        if (ui->txtFullName->text().trimmed().isEmpty())
        {
            QMessageBox::warning(this, "Warning",
                                 "Full name cannot be empty!");
            return;
        }

        if (ui->txtPhone->text().trimmed().isEmpty())
        {
            QMessageBox::warning(this, "Warning",
                                 "Phone number cannot be empty!");
            return;
        }

        accept();
    });

    connect(ui->btnCancel, &QPushButton::clicked,
            this, &QDialog::reject);
}

AddCustomerDialog::~AddCustomerDialog()
{
    delete ui;
}

void AddCustomerDialog::setCustomerDetails(
    const QString &name,
    const QString &phone,
    const QString &username,
    const QString &bankAccount,
    double balance)
{
    ui->txtFullName->setText(name);
    ui->txtPhone->setText(phone);
    ui->txtUsername->setText(username);
    ui->txtBankAccount->setText(bankAccount);
    ui->spnBalance->setValue(balance);
}

QString AddCustomerDialog::getFullName() const
{
    return ui->txtFullName->text().trimmed();
}

QString AddCustomerDialog::getPhone() const
{
    return ui->txtPhone->text().trimmed();
}

QString AddCustomerDialog::getUsername() const
{
    return ui->txtUsername->text().trimmed();
}

QString AddCustomerDialog::getBankAccount() const
{
    return ui->txtBankAccount->text().trimmed();
}

double AddCustomerDialog::getBalance() const
{
    return ui->spnBalance->value();
}