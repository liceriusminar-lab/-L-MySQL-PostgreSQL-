#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QAbstractItemView>
#include <QActionGroup>
#include <QApplication>
#include <QElapsedTimer>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QStatusBar>
#include <QTableWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void connectDatabase();
    void disconnectDatabase();
    void executeQuery();
    void changeDatabaseType();

private:
    bool isPostgreSql() const;
    bool isConnected() const;
    void selectDatabaseType(const QString &type);
    void setConnectedState(bool connected);
    void clearResults();
    void closeConnection();

    Ui::MainWindow *ui;
};

#endif
