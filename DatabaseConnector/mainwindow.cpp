#include <QComboBox>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QLineEdit>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Database Connector");

    ui->dbType->clear();
    ui->dbType->addItem("PostgreSQL");
    ui->dbType->addItem("MySQL");

    ui->hostEdit->setText("localhost");
    ui->portEdit->setText("5432");
    ui->databaseEdit->setText("test_db");
    ui->userEdit->setText("postgres");

    ui->passwordEdit->setEchoMode(
        QLineEdit::Password);

    ui->queryEdit->setPlainText(
        "SELECT id AS \"№\", "
        "full_name AS \"Преподаватель\", "
        "subject AS \"Дисциплины\" "
        "FROM teachers;");

    ui->statusLabel->setText("Не подключено");

    ui->disconnectButton->setEnabled(false);
    ui->executeButton->setEnabled(false);

    ui->resultTable->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    connect(ui->connectButton,
            &QPushButton::clicked,
            this,
            &MainWindow::connectDatabase);

    connect(ui->disconnectButton,
            &QPushButton::clicked,
            this,
            &MainWindow::disconnectDatabase);

    connect(ui->executeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::executeQuery);

    connect(ui->dbType,
            &QComboBox::currentTextChanged,
            this,
            &MainWindow::changeDatabaseType);

    qDebug() << QSqlDatabase::drivers();


    // Меню "Файл"
    connect(ui->actionExit,
            &QAction::triggered,
            this,
            &QWidget::close);

    // Переключение баз данных
    QActionGroup *dbGroup = new QActionGroup(this);
    dbGroup->setExclusive(true);

    ui->actionPostgreSQL->setCheckable(true);
    ui->actionMySQL->setCheckable(true);

    dbGroup->addAction(ui->actionPostgreSQL);
    dbGroup->addAction(ui->actionMySQL);

    ui->actionPostgreSQL->setChecked(true);

    connect(ui->actionPostgreSQL,
            &QAction::triggered,
            this, [this]()
            {
                if (db.isOpen())
                    disconnectDatabase();

                ui->dbType->setCurrentText("PostgreSQL");
            });

    connect(ui->actionMySQL,
            &QAction::triggered,
            this, [this]()
            {
                if (db.isOpen())
                    disconnectDatabase();

                ui->dbType->setCurrentText("MySQL");
            });

    // Синхронизация меню и ComboBox
    connect(ui->dbType,
            &QComboBox::currentTextChanged,
            this, [this](const QString &type)
            {
                ui->actionPostgreSQL->setChecked(
                    type == "PostgreSQL");

                ui->actionMySQL->setChecked(
                    type == "MySQL");
            });

    // О программе
    connect(ui->actionAbout,
            &QAction::triggered,
            this, [this]()
            {
                QMessageBox::about(
                    this,
                    "О программе",
                    "Database Connector 1.0\n\n"
                    "Коннектор для MySQL и PostgreSQL.\n\n"
                    "Разработчик: Стручков В. М.\n"
                    "Группа: 14-134П\n"
                    "2026 год\n\n"
                    "Язык программирования: C++\n"
                    "Среда разработки: Qt Creator\n"
                    "Фреймворк: Qt " QT_VERSION_STR);
            });

    // Информация о Qt
    connect(ui->actionAboutQt,
            &QAction::triggered,
            this, [this]()
            {
                QMessageBox::aboutQt(this);
            });

    // Информация о лицензии
    connect(ui->actionLicense,
            &QAction::triggered,
            this, [this]()
            {
                QMessageBox::information(
                    this,
                    "Лицензия",
                    "Программа разработана с использованием Qt.\n\n"
                    "Qt доступен на условиях LGPL v3, "
                    "GPL и коммерческих лицензий "
                    "в зависимости от компонента.\n\n"
                    "Подробнее:\n"
                    "https://www.qt.io/licensing/");
            });

}

MainWindow::~MainWindow()
{
    db.close();
    delete ui;
}

// Изменение типа базы данных
void MainWindow::changeDatabaseType()
{
    if (ui->dbType->currentText() == "PostgreSQL")
    {
        ui->portEdit->setText("5432");
        ui->userEdit->setText("postgres");
    }
    else
    {
        ui->portEdit->setText("3306");
        ui->userEdit->setText("root");
    }
}

// Подключение к базе данных

void MainWindow::connectDatabase()
{
    bool isPostgreSQL =
        ui->dbType->currentText() == "PostgreSQL";

    QString driver = isPostgreSQL
                         ? "QPSQL" : "QODBC";

    bool ok;
    int port = ui->portEdit->text().toInt(&ok);

    if (!ok || port < 1 || port > 65535)
    {
        QMessageBox::warning(
            this, "Ошибка", "Некорректный порт");
        return;
    }

    db.close();
    db = QSqlDatabase();

    if (QSqlDatabase::contains("connection"))
        QSqlDatabase::removeDatabase("connection");

    db = QSqlDatabase::addDatabase(
        driver, "connection");

    if (isPostgreSQL)
    {
        db.setHostName(ui->hostEdit->text());
        db.setPort(port);
        db.setDatabaseName(ui->databaseEdit->text());
        db.setUserName(ui->userEdit->text());
        db.setPassword(ui->passwordEdit->text());
    }
    else
    {
        // Экранирование значений для ODBC
        auto escape = [](QString value)
        {
            value.replace("}", "}}");
            return "{" + value + "}";
        };

        QString connectionString =
            "DRIVER={MySQL ODBC 26.10 Unicode Driver};"
            "SERVER=" + escape(ui->hostEdit->text()) + ";"
                                             "PORT=" + QString::number(port) + ";"
                                      "DATABASE=" + escape(ui->databaseEdit->text()) + ";"
                                                 "UID=" + escape(ui->userEdit->text()) + ";"
                                             "PWD=" + escape(ui->passwordEdit->text()) + ";";

        db.setDatabaseName(connectionString);
    }

    if (db.open())
    {
        ui->statusLabel->setText(
            "Подключено к " + ui->dbType->currentText());

        ui->statusLabel->setStyleSheet(
            "color: green;");

        ui->connectButton->setEnabled(false);
        ui->disconnectButton->setEnabled(true);
        ui->executeButton->setEnabled(true);
        ui->dbType->setEnabled(false);

        QMessageBox::information(
            this, "Успех",
            "Подключение к БД выполнено!");
    }
    else
    {
        QMessageBox::critical(
            this, "Ошибка подключения",
            db.lastError().text());
    }
}

// Отключение от базы данных
void MainWindow::disconnectDatabase()
{
    db.close();

    ui->statusLabel->setText("Не подключено");
    ui->statusLabel->setStyleSheet("color: red;");

    ui->connectButton->setEnabled(true);
    ui->disconnectButton->setEnabled(false);
    ui->executeButton->setEnabled(false);
    ui->dbType->setEnabled(true);

    ui->resultTable->clear();
    ui->resultTable->setRowCount(0);
    ui->resultTable->setColumnCount(0);
}

// Выполнение SQL-запроса
void MainWindow::executeQuery()
{
    if (!db.isOpen())
        return;

    QString sql = ui->queryEdit->toPlainText();

    if (sql.trimmed().isEmpty())
    {
        QMessageBox::warning(
            this, "Ошибка", "Введите SQL-запрос");
        return;
    }

    QSqlQuery query(db);

    if (!query.exec(sql))
    {
        QMessageBox::critical(
            this, "Ошибка SQL",
            query.lastError().text());
        return;
    }

    ui->resultTable->clear();
    ui->resultTable->setRowCount(0);
    ui->resultTable->setColumnCount(0);

    if (!query.isSelect())
    {
        QMessageBox::information(
            this, "Успех",
            "Запрос успешно выполнен");
        return;
    }

    QSqlRecord record = query.record();

    int columns = record.count();

    ui->resultTable->setColumnCount(columns);

    for (int i = 0; i < columns; i++)
    {
        ui->resultTable->setHorizontalHeaderItem(
            i, new QTableWidgetItem(
                record.fieldName(i)));
    }

    int row = 0;

    while (query.next())
    {
        ui->resultTable->insertRow(row);

        for (int col = 0; col < columns; col++)
        {
            ui->resultTable->setItem(
                row, col,
                new QTableWidgetItem(
                    query.value(col).toString()));
        }

        row++;
    }

    ui->statusLabel->setText(
        "Получено строк: " + QString::number(row));
}
