/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *action;
    QAction *actionExit;
    QAction *actionPostgreSQL;
    QAction *actionMySQL;
    QAction *actionAbout;
    QAction *actionAboutQt;
    QAction *actionLicense;
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QLabel *statusLabel;
    QLineEdit *passwordEdit;
    QLineEdit *hostEdit;
    QComboBox *dbType;
    QPushButton *executeButton;
    QPlainTextEdit *queryEdit;
    QLineEdit *userEdit;
    QLineEdit *databaseEdit;
    QPushButton *disconnectButton;
    QLineEdit *portEdit;
    QPushButton *connectButton;
    QTableWidget *resultTable;
    QMenuBar *menubar;
    QMenu *menu;
    QMenu *menu_2;
    QMenu *menu_3;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        action = new QAction(MainWindow);
        action->setObjectName("action");
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        actionPostgreSQL = new QAction(MainWindow);
        actionPostgreSQL->setObjectName("actionPostgreSQL");
        actionMySQL = new QAction(MainWindow);
        actionMySQL->setObjectName("actionMySQL");
        actionAbout = new QAction(MainWindow);
        actionAbout->setObjectName("actionAbout");
        actionAboutQt = new QAction(MainWindow);
        actionAboutQt->setObjectName("actionAboutQt");
        actionLicense = new QAction(MainWindow);
        actionLicense->setObjectName("actionLicense");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        statusLabel = new QLabel(centralwidget);
        statusLabel->setObjectName("statusLabel");

        gridLayout->addWidget(statusLabel, 0, 0, 1, 1);

        passwordEdit = new QLineEdit(centralwidget);
        passwordEdit->setObjectName("passwordEdit");
        passwordEdit->setEchoMode(QLineEdit::EchoMode::Password);

        gridLayout->addWidget(passwordEdit, 9, 0, 1, 1);

        hostEdit = new QLineEdit(centralwidget);
        hostEdit->setObjectName("hostEdit");

        gridLayout->addWidget(hostEdit, 5, 0, 1, 1);

        dbType = new QComboBox(centralwidget);
        dbType->setObjectName("dbType");

        gridLayout->addWidget(dbType, 4, 0, 1, 1);

        executeButton = new QPushButton(centralwidget);
        executeButton->setObjectName("executeButton");

        gridLayout->addWidget(executeButton, 12, 0, 1, 1);

        queryEdit = new QPlainTextEdit(centralwidget);
        queryEdit->setObjectName("queryEdit");

        gridLayout->addWidget(queryEdit, 3, 0, 1, 1);

        userEdit = new QLineEdit(centralwidget);
        userEdit->setObjectName("userEdit");

        gridLayout->addWidget(userEdit, 8, 0, 1, 1);

        databaseEdit = new QLineEdit(centralwidget);
        databaseEdit->setObjectName("databaseEdit");

        gridLayout->addWidget(databaseEdit, 7, 0, 1, 1);

        disconnectButton = new QPushButton(centralwidget);
        disconnectButton->setObjectName("disconnectButton");

        gridLayout->addWidget(disconnectButton, 10, 0, 1, 1);

        portEdit = new QLineEdit(centralwidget);
        portEdit->setObjectName("portEdit");

        gridLayout->addWidget(portEdit, 6, 0, 1, 1);

        connectButton = new QPushButton(centralwidget);
        connectButton->setObjectName("connectButton");

        gridLayout->addWidget(connectButton, 11, 0, 1, 1);

        resultTable = new QTableWidget(centralwidget);
        resultTable->setObjectName("resultTable");

        gridLayout->addWidget(resultTable, 2, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 21));
        menu = new QMenu(menubar);
        menu->setObjectName("menu");
        menu_2 = new QMenu(menubar);
        menu_2->setObjectName("menu_2");
        menu_3 = new QMenu(menubar);
        menu_3->setObjectName("menu_3");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menu->menuAction());
        menubar->addAction(menu_2->menuAction());
        menubar->addAction(menu_3->menuAction());
        menu->addAction(action);
        menu->addAction(actionExit);
        menu_2->addAction(actionAbout);
        menu_2->addAction(actionAboutQt);
        menu_2->addAction(actionLicense);
        menu_3->addAction(actionPostgreSQL);
        menu_3->addAction(actionMySQL);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        action->setText(QCoreApplication::translate("MainWindow", "\320\242\321\213 \320\264\321\203\320\274\320\260\320\273 \320\267\320\264\320\265\321\201\321\214 \321\207\321\202\320\276-\321\202\320\276 \320\261\321\203\320\264\320\265\321\202 \320\264\320\260?", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\271\320\264\320\270 \320\276\321\202 \321\201\321\216\320\264\320\260 \321\200\320\276\320\267\320\261\320\270\320\271\320\275\320\270\320\272", nullptr));
        actionPostgreSQL->setText(QCoreApplication::translate("MainWindow", "PostgreSQL", nullptr));
        actionMySQL->setText(QCoreApplication::translate("MainWindow", "MySQL", nullptr));
        actionAbout->setText(QCoreApplication::translate("MainWindow", "\320\236 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\265", nullptr));
        actionAboutQt->setText(QCoreApplication::translate("MainWindow", "\320\236 Qt", nullptr));
        actionLicense->setText(QCoreApplication::translate("MainWindow", "\320\233\320\270\321\206\320\265\320\275\320\267\320\270\321\217", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "\320\235\320\265 \320\277\320\276\320\264\320\272\320\273\321\216\321\207\320\265\320\275\320\276", nullptr));
        passwordEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\260\321\200\320\276\320\273\321\214 \320\255", nullptr));
        hostEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\220\320\264\321\200\320\265\321\201 \321\201\320\265\321\200\320\262\320\265\321\200\320\260", nullptr));
        executeButton->setText(QCoreApplication::translate("MainWindow", "	\320\222\321\213\320\277\320\276\320\273\320\275\320\270\321\202\321\214 \320\267\320\260\320\277\321\200\320\276\321\201", nullptr));
        queryEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 SQL-\320\267\320\260\320\277\321\200\320\276\321\201", nullptr));
        userEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\273\321\214\320\267\320\276\320\262\320\260\321\202\320\265\320\273\321\214(\320\222\321\213! \320\220 \320\275\320\265 \320\260\320\264\320\274\320\270\320\275)", nullptr));
        databaseEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\221\320\224", nullptr));
        disconnectButton->setText(QCoreApplication::translate("MainWindow", "\320\236\321\202\320\272\320\273\321\216\321\207\320\270\321\202\321\214\321\201\321\217", nullptr));
        portEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\321\200\321\202", nullptr));
        connectButton->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\264\320\272\320\273\321\216\321\207\320\270\321\202\321\214\321\201\321\217", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\271\320\273", nullptr));
        menu_2->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\272\320\260", nullptr));
        menu_3->setTitle(QCoreApplication::translate("MainWindow", "\320\221\320\260\320\267\320\260 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
