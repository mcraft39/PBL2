#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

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

private slots:
    void addComputer();
    void removeComputer();
    void startSession();
    void endSession();
    void updateSessionTime();
};

#endif // MAINWINDOW_H