/********************************************************************************
** Form generated from reading UI file 'lbeeprom.ui'
**
** Created by: Qt User Interface Compiler version 5.1.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LBEEPROM_H
#define UI_LBEEPROM_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionExit;
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout_4;
    QVBoxLayout *mainLayout;
    QHBoxLayout *topHLayout;
    QGroupBox *sessionGroupBox;
    QWidget *formLayoutWidget;
    QFormLayout *sessionLayout;
    QLabel *testerNameLabel;
    QLineEdit *testerNameLineEdit;
    QLabel *testerOSLabel;
    QLineEdit *testerOSLineEdit;
    QLabel *programFileNameLabel;
    QLineEdit *programFileNameLineEdit;
    QHBoxLayout *bottomHLayout;
    QGroupBox *loadboardGroupBox;
    QWidget *formLayoutWidget_2;
    QFormLayout *loadboardFormLayout;
    QLabel *loadboardPrefixLabel;
    QLineEdit *loadboardPrefixLineEdit;
    QLabel *loadboardPartNumberLabel;
    QLineEdit *loadboardPartNumberLineEdit;
    QLabel *loadbaordRevisionLabel;
    QLineEdit *loadbaordRevisionLineEdit;
    QVBoxLayout *verticalLayout;
    QPushButton *closeButton;
    QMenuBar *menubar;
    QMenu *menuFIle;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QStringLiteral("MainWindow"));
        MainWindow->resize(660, 476);
        MainWindow->setUnifiedTitleAndToolBarOnMac(true);
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName(QStringLiteral("actionExit"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QStringLiteral("centralwidget"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(1);
        sizePolicy.setVerticalStretch(1);
        sizePolicy.setHeightForWidth(centralwidget->sizePolicy().hasHeightForWidth());
        centralwidget->setSizePolicy(sizePolicy);
        horizontalLayout_4 = new QHBoxLayout(centralwidget);
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        mainLayout = new QVBoxLayout();
        mainLayout->setObjectName(QStringLiteral("mainLayout"));
        topHLayout = new QHBoxLayout();
        topHLayout->setObjectName(QStringLiteral("topHLayout"));
        sessionGroupBox = new QGroupBox(centralwidget);
        sessionGroupBox->setObjectName(QStringLiteral("sessionGroupBox"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(sessionGroupBox->sizePolicy().hasHeightForWidth());
        sessionGroupBox->setSizePolicy(sizePolicy1);
        formLayoutWidget = new QWidget(sessionGroupBox);
        formLayoutWidget->setObjectName(QStringLiteral("formLayoutWidget"));
        formLayoutWidget->setGeometry(QRect(10, 30, 601, 121));
        sessionLayout = new QFormLayout(formLayoutWidget);
        sessionLayout->setObjectName(QStringLiteral("sessionLayout"));
        sessionLayout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
        sessionLayout->setHorizontalSpacing(6);
        sessionLayout->setContentsMargins(0, 0, 0, 0);
        testerNameLabel = new QLabel(formLayoutWidget);
        testerNameLabel->setObjectName(QStringLiteral("testerNameLabel"));

        sessionLayout->setWidget(0, QFormLayout::LabelRole, testerNameLabel);

        testerNameLineEdit = new QLineEdit(formLayoutWidget);
        testerNameLineEdit->setObjectName(QStringLiteral("testerNameLineEdit"));

        sessionLayout->setWidget(0, QFormLayout::FieldRole, testerNameLineEdit);

        testerOSLabel = new QLabel(formLayoutWidget);
        testerOSLabel->setObjectName(QStringLiteral("testerOSLabel"));

        sessionLayout->setWidget(1, QFormLayout::LabelRole, testerOSLabel);

        testerOSLineEdit = new QLineEdit(formLayoutWidget);
        testerOSLineEdit->setObjectName(QStringLiteral("testerOSLineEdit"));

        sessionLayout->setWidget(1, QFormLayout::FieldRole, testerOSLineEdit);

        programFileNameLabel = new QLabel(formLayoutWidget);
        programFileNameLabel->setObjectName(QStringLiteral("programFileNameLabel"));

        sessionLayout->setWidget(2, QFormLayout::LabelRole, programFileNameLabel);

        programFileNameLineEdit = new QLineEdit(formLayoutWidget);
        programFileNameLineEdit->setObjectName(QStringLiteral("programFileNameLineEdit"));

        sessionLayout->setWidget(2, QFormLayout::FieldRole, programFileNameLineEdit);


        topHLayout->addWidget(sessionGroupBox);


        mainLayout->addLayout(topHLayout);

        bottomHLayout = new QHBoxLayout();
        bottomHLayout->setObjectName(QStringLiteral("bottomHLayout"));
        loadboardGroupBox = new QGroupBox(centralwidget);
        loadboardGroupBox->setObjectName(QStringLiteral("loadboardGroupBox"));
        sizePolicy1.setHeightForWidth(loadboardGroupBox->sizePolicy().hasHeightForWidth());
        loadboardGroupBox->setSizePolicy(sizePolicy1);
        formLayoutWidget_2 = new QWidget(loadboardGroupBox);
        formLayoutWidget_2->setObjectName(QStringLiteral("formLayoutWidget_2"));
        formLayoutWidget_2->setGeometry(QRect(10, 30, 611, 131));
        loadboardFormLayout = new QFormLayout(formLayoutWidget_2);
        loadboardFormLayout->setObjectName(QStringLiteral("loadboardFormLayout"));
        loadboardFormLayout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
        loadboardFormLayout->setLabelAlignment(Qt::AlignCenter);
        loadboardFormLayout->setContentsMargins(0, 0, 0, 0);
        loadboardPrefixLabel = new QLabel(formLayoutWidget_2);
        loadboardPrefixLabel->setObjectName(QStringLiteral("loadboardPrefixLabel"));

        loadboardFormLayout->setWidget(0, QFormLayout::LabelRole, loadboardPrefixLabel);

        loadboardPrefixLineEdit = new QLineEdit(formLayoutWidget_2);
        loadboardPrefixLineEdit->setObjectName(QStringLiteral("loadboardPrefixLineEdit"));

        loadboardFormLayout->setWidget(0, QFormLayout::FieldRole, loadboardPrefixLineEdit);

        loadboardPartNumberLabel = new QLabel(formLayoutWidget_2);
        loadboardPartNumberLabel->setObjectName(QStringLiteral("loadboardPartNumberLabel"));

        loadboardFormLayout->setWidget(1, QFormLayout::LabelRole, loadboardPartNumberLabel);

        loadboardPartNumberLineEdit = new QLineEdit(formLayoutWidget_2);
        loadboardPartNumberLineEdit->setObjectName(QStringLiteral("loadboardPartNumberLineEdit"));

        loadboardFormLayout->setWidget(1, QFormLayout::FieldRole, loadboardPartNumberLineEdit);

        loadbaordRevisionLabel = new QLabel(formLayoutWidget_2);
        loadbaordRevisionLabel->setObjectName(QStringLiteral("loadbaordRevisionLabel"));

        loadboardFormLayout->setWidget(2, QFormLayout::LabelRole, loadbaordRevisionLabel);

        loadbaordRevisionLineEdit = new QLineEdit(formLayoutWidget_2);
        loadbaordRevisionLineEdit->setObjectName(QStringLiteral("loadbaordRevisionLineEdit"));

        loadboardFormLayout->setWidget(2, QFormLayout::FieldRole, loadbaordRevisionLineEdit);


        bottomHLayout->addWidget(loadboardGroupBox);


        mainLayout->addLayout(bottomHLayout);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        closeButton = new QPushButton(centralwidget);
        closeButton->setObjectName(QStringLiteral("closeButton"));

        verticalLayout->addWidget(closeButton, 0, Qt::AlignHCenter);


        mainLayout->addLayout(verticalLayout);


        horizontalLayout_4->addLayout(mainLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QStringLiteral("menubar"));
        menubar->setGeometry(QRect(0, 0, 660, 25));
        menuFIle = new QMenu(menubar);
        menuFIle->setObjectName(QStringLiteral("menuFIle"));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QStringLiteral("statusbar"));
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuFIle->menuAction());
        menuFIle->addAction(actionExit);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "Loadboard EEPROM example", 0));
        actionExit->setText(QApplication::translate("MainWindow", "Exit", 0));
        sessionGroupBox->setTitle(QApplication::translate("MainWindow", "Session Information (simulator or hardware):", 0));
        testerNameLabel->setText(QApplication::translate("MainWindow", "Tester Name:", 0));
        testerOSLabel->setText(QApplication::translate("MainWindow", "Tester OS:", 0));
        programFileNameLabel->setText(QApplication::translate("MainWindow", "Program File Name:", 0));
        loadboardGroupBox->setTitle(QApplication::translate("MainWindow", "Loadboard Information (hardware only):", 0));
        loadboardPrefixLabel->setText(QApplication::translate("MainWindow", "Loadboard Prefix:", 0));
        loadboardPartNumberLabel->setText(QApplication::translate("MainWindow", "Loadboard Part Number:", 0));
        loadbaordRevisionLabel->setText(QApplication::translate("MainWindow", "Loadbaord Revision:", 0));
        closeButton->setText(QApplication::translate("MainWindow", "Close", 0));
        menuFIle->setTitle(QApplication::translate("MainWindow", "FIle", 0));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LBEEPROM_H
