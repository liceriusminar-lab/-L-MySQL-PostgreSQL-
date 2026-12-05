#include "mainwindow.h"
#include "ui_mainwindow.h"

namespace
{
const QString kConnectionName = QStringLiteral("DatabaseConnector");

const QString kPostgreSql = QStringLiteral("PostgreSQL");
const QString kMySql      = QStringLiteral("MySQL");

QString driverHelp(const QString &driver)
{
    QString text = QStringLiteral(
                       "Драйвер Qt «%1» не загружен.\n"
                       "Доступные драйверы: %2.\n\n")
                       .arg(driver, QSqlDatabase::drivers().join(", "));

    if (driver == QLatin1String("QMYSQL"))
    {
        text += QStringLiteral(
            "Плагин qsqlmysql не входит в стандартную сборку Qt. "
            "Его нужно собрать под вашу версию Qt и компилятор и положить "
            "в папку sqldrivers рядом с программой. Кроме того, рядом с "
            "программой (или в PATH) должна лежать клиентская библиотека "
            "MySQL — libmysql.dll (или libmariadb.dll).");
    }
    else
    {
        text += QStringLiteral(
            "Проверьте, что плагин qsqlpsql находится в папке sqldrivers, "
            "а клиентская библиотека PostgreSQL (libpq.dll) доступна "
            "программе (рядом с ней или в PATH).");
    }
    return text;
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Database Connector");

    ui->dbType->addItem(kPostgreSql);
    ui->dbType->addItem(kMySql);

    ui->hostEdit->setText("localhost");
    ui->databaseEdit->setText("test_db");
    ui->passwordEdit->setEchoMode(QLineEdit::Password);

    ui->queryEdit->setPlainText(
        "SELECT id AS \"№\", "
        "full_name AS \"Преподаватель\", "
        "subject AS \"Дисциплины\" "
        "FROM teachers;");

    ui->resultTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->resultTable->setAlternatingRowColors(true);
    ui->resultTable->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    connect(ui->connectButton, &QPushButton::clicked,
            this, &MainWindow::connectDatabase);
    connect(ui->disconnectButton, &QPushButton::clicked,
            this, &MainWindow::disconnectDatabase);
    connect(ui->executeButton, &QPushButton::clicked,
            this, &MainWindow::executeQuery);

    connect(ui->dbType, &QComboBox::currentTextChanged,
            this, &MainWindow::changeDatabaseType);

    connect(ui->actionExit, &QAction::triggered, this, &QWidget::close);

    auto *dbGroup = new QActionGroup(this);
    dbGroup->setExclusive(true);

    ui->actionPostgreSQL->setCheckable(true);
    ui->actionMySQL->setCheckable(true);

    dbGroup->addAction(ui->actionPostgreSQL);
    dbGroup->addAction(ui->actionMySQL);

    connect(ui->actionPostgreSQL, &QAction::triggered, this,
            [this] { selectDatabaseType(kPostgreSql); });
    connect(ui->actionMySQL, &QAction::triggered, this,
            [this] { selectDatabaseType(kMySql); });

    connect(ui->actionAbout, &QAction::triggered, this, [this]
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

    connect(ui->actionAboutQt, &QAction::triggered, this,
            [this] { QMessageBox::aboutQt(this); });

    connect(ui->actionLicense, &QAction::triggered, this, [this]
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

    changeDatabaseType();
    setConnectedState(false);
}

MainWindow::~MainWindow()
{
    closeConnection();
    delete ui;
}

bool MainWindow::isPostgreSql() const
{
    return ui->dbType->currentText() == kPostgreSql;
}

bool MainWindow::isConnected() const
{
    if (!QSqlDatabase::contains(kConnectionName))
        return false;

    return QSqlDatabase::database(kConnectionName, false).isOpen();
}

void MainWindow::closeConnection()
{
    if (!QSqlDatabase::contains(kConnectionName))
        return;

    {
        QSqlDatabase db = QSqlDatabase::database(kConnectionName, false);
        if (db.isOpen())
            db.close();
    }
    QSqlDatabase::removeDatabase(kConnectionName);
}

void MainWindow::setConnectedState(bool connected)
{
    if (connected)
    {
        ui->statusLabel->setText(
            "Подключено к " + ui->dbType->currentText());
        ui->statusLabel->setStyleSheet("color: green;");
    }
    else
    {
        ui->statusLabel->setText("Не подключено");
        ui->statusLabel->setStyleSheet("color: red;");
    }

    ui->connectButton->setEnabled(!connected);
    ui->disconnectButton->setEnabled(connected);
    ui->executeButton->setEnabled(connected);
    ui->dbType->setEnabled(!connected);
}

void MainWindow::clearResults()
{
    ui->resultTable->setRowCount(0);
    ui->resultTable->setColumnCount(0);
}

void MainWindow::selectDatabaseType(const QString &type)
{
    if (ui->dbType->currentText() == type)
        return;

    if (isConnected())
        disconnectDatabase();

    ui->dbType->setCurrentText(type);
}

void MainWindow::changeDatabaseType()
{
    const bool postgres = isPostgreSql();

    ui->portEdit->setText(postgres ? "5432" : "3306");
    ui->userEdit->setText(postgres ? "postgres" : "root");

    (postgres ? ui->actionPostgreSQL : ui->actionMySQL)->setChecked(true);
}

void MainWindow::connectDatabase()
{
    const bool postgres = isPostgreSql();

    const QString driver = postgres ? "QPSQL" : "QMYSQL";

    if (!QSqlDatabase::isDriverAvailable(driver))
    {
        QMessageBox::critical(this, "Ошибка подключения",
                              driverHelp(driver));
        return;
    }

    bool ok = false;
    const int port = ui->portEdit->text().trimmed().toInt(&ok);

    if (!ok || port < 1 || port > 65535)
    {
        QMessageBox::warning(this, "Ошибка", "Некорректный порт");
        return;
    }

    closeConnection();

    bool opened = false;
    bool driverLoaded = true;
    QString errorText;

    QApplication::setOverrideCursor(Qt::WaitCursor);
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(driver, kConnectionName);
        driverLoaded = db.isValid();

        if (driverLoaded)
        {
            db.setHostName(ui->hostEdit->text().trimmed());
            db.setPort(port);
            db.setDatabaseName(ui->databaseEdit->text().trimmed());
            db.setUserName(ui->userEdit->text().trimmed());
            db.setPassword(ui->passwordEdit->text());

            db.setConnectOptions(postgres
                                     ? "connect_timeout=5"
                                     : "MYSQL_OPT_CONNECT_TIMEOUT=5");

            opened = db.open();
            if (!opened)
                errorText = db.lastError().text();
        }
    }
    QApplication::restoreOverrideCursor();

    if (!opened)
    {
        QSqlDatabase::removeDatabase(kConnectionName);

        QMessageBox::critical(
            this, "Ошибка подключения",
            driverLoaded ? errorText : driverHelp(driver));
        return;
    }

    setConnectedState(true);
    statusBar()->showMessage("Подключение выполнено", 5000);
}

void MainWindow::disconnectDatabase()
{
    closeConnection();
    clearResults();
    setConnectedState(false);
    statusBar()->showMessage("Отключено от базы данных", 5000);
}

void MainWindow::executeQuery()
{
    if (!isConnected())
        return;

    const QString sql = ui->queryEdit->toPlainText().trimmed();

    if (sql.isEmpty())
    {
        QMessageBox::warning(this, "Ошибка", "Введите SQL-запрос");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database(kConnectionName, false);
    QSqlQuery query(db);

    QElapsedTimer timer;
    timer.start();

    if (!query.exec(sql))
    {
        QMessageBox::critical(this, "Ошибка SQL", query.lastError().text());
        return;
    }

    clearResults();

    if (!query.isSelect())
    {
        statusBar()->showMessage(
            QString("Запрос выполнен. Затронуто строк: %1")
                .arg(query.numRowsAffected()));
        return;
    }

    const QSqlRecord record = query.record();
    const int columns = record.count();

    QStringList headers;
    for (int i = 0; i < columns; ++i)
        headers << record.fieldName(i);

    QTableWidget *table = ui->resultTable;

    table->setUpdatesEnabled(false);
    table->setColumnCount(columns);
    table->setHorizontalHeaderLabels(headers);

    int row = 0;
    while (query.next())
    {
        table->insertRow(row);

        for (int col = 0; col < columns; ++col)
        {
            const QVariant value = query.value(col);

            table->setItem(
                row, col,
                new QTableWidgetItem(
                    value.isNull() ? QStringLiteral("NULL")
                                   : value.toString()));
        }
        ++row;
    }

    table->setUpdatesEnabled(true);

    statusBar()->showMessage(
        QString("Получено строк: %1 (%2 мс)")
            .arg(row)
            .arg(timer.elapsed()));
}
