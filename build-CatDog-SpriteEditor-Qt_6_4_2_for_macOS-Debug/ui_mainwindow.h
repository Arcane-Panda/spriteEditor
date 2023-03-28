/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "canvas.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionSave;
    QAction *actionNew;
    QAction *actionOpen;
    QAction *actionSave_2;
    QWidget *centralwidget;
    QSlider *fpsSlider;
    Canvas *canvas;
    QLabel *previewCanvas;
    QPushButton *animationDisplayButton;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *brushButton;
    QPushButton *eraserButton;
    QPushButton *mirrorPenButton;
    QPushButton *colorChangeButton;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QPushButton *addFrameButton;
    QPushButton *removeFrameButton;
    QPushButton *duplicateFrameButton;
    QComboBox *frameDropdown;
    QLabel *logo;
    Canvas *onionLayer;
    QCheckBox *onionBox;
    QMenuBar *menubar;
    QMenu *menuFile;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(923, 774);
        actionSave = new QAction(MainWindow);
        actionSave->setObjectName("actionSave");
        actionNew = new QAction(MainWindow);
        actionNew->setObjectName("actionNew");
        actionOpen = new QAction(MainWindow);
        actionOpen->setObjectName("actionOpen");
        actionSave_2 = new QAction(MainWindow);
        actionSave_2->setObjectName("actionSave_2");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        fpsSlider = new QSlider(centralwidget);
        fpsSlider->setObjectName("fpsSlider");
        fpsSlider->setGeometry(QRect(750, 250, 160, 16));
        fpsSlider->setMaximum(60);
        fpsSlider->setOrientation(Qt::Horizontal);
        fpsSlider->setTickPosition(QSlider::TicksBelow);
        fpsSlider->setTickInterval(10);
        canvas = new Canvas(centralwidget);
        canvas->setObjectName("canvas");
        canvas->setGeometry(QRect(180, 100, 575, 575));
        previewCanvas = new QLabel(centralwidget);
        previewCanvas->setObjectName("previewCanvas");
        previewCanvas->setGeometry(QRect(760, 100, 151, 131));
        animationDisplayButton = new QPushButton(centralwidget);
        animationDisplayButton->setObjectName("animationDisplayButton");
        animationDisplayButton->setGeometry(QRect(750, 290, 111, 24));
        horizontalLayoutWidget = new QWidget(centralwidget);
        horizontalLayoutWidget->setObjectName("horizontalLayoutWidget");
        horizontalLayoutWidget->setGeometry(QRect(150, 10, 691, 80));
        horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        brushButton = new QPushButton(horizontalLayoutWidget);
        brushButton->setObjectName("brushButton");

        horizontalLayout->addWidget(brushButton);

        eraserButton = new QPushButton(horizontalLayoutWidget);
        eraserButton->setObjectName("eraserButton");

        horizontalLayout->addWidget(eraserButton);

        mirrorPenButton = new QPushButton(horizontalLayoutWidget);
        mirrorPenButton->setObjectName("mirrorPenButton");

        horizontalLayout->addWidget(mirrorPenButton);

        colorChangeButton = new QPushButton(horizontalLayoutWidget);
        colorChangeButton->setObjectName("colorChangeButton");

        horizontalLayout->addWidget(colorChangeButton);

        verticalLayoutWidget = new QWidget(centralwidget);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(30, 100, 130, 291));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        addFrameButton = new QPushButton(verticalLayoutWidget);
        addFrameButton->setObjectName("addFrameButton");

        verticalLayout->addWidget(addFrameButton);

        removeFrameButton = new QPushButton(verticalLayoutWidget);
        removeFrameButton->setObjectName("removeFrameButton");

        verticalLayout->addWidget(removeFrameButton);

        duplicateFrameButton = new QPushButton(verticalLayoutWidget);
        duplicateFrameButton->setObjectName("duplicateFrameButton");

        verticalLayout->addWidget(duplicateFrameButton);

        frameDropdown = new QComboBox(centralwidget);
        frameDropdown->setObjectName("frameDropdown");
        frameDropdown->setGeometry(QRect(30, 410, 111, 24));
        frameDropdown->setInsertPolicy(QComboBox::InsertAfterCurrent);
        logo = new QLabel(centralwidget);
        logo->setObjectName("logo");
        logo->setGeometry(QRect(10, -20, 151, 131));
        onionLayer = new Canvas(centralwidget);
        onionLayer->setObjectName("onionLayer");
        onionLayer->setEnabled(true);
        onionLayer->setGeometry(QRect(540, 120, 575, 575));
        onionBox = new QCheckBox(centralwidget);
        onionBox->setObjectName("onionBox");
        onionBox->setGeometry(QRect(750, 330, 78, 22));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 923, 22));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuFile->menuAction());
        menuFile->addAction(actionNew);
        menuFile->addAction(actionOpen);
        menuFile->addAction(actionSave_2);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionSave->setText(QCoreApplication::translate("MainWindow", "Save", nullptr));
        actionNew->setText(QCoreApplication::translate("MainWindow", "New", nullptr));
        actionOpen->setText(QCoreApplication::translate("MainWindow", "Open", nullptr));
        actionSave_2->setText(QCoreApplication::translate("MainWindow", "Save", nullptr));
        canvas->setText(QCoreApplication::translate("MainWindow", "Sprite will go here", nullptr));
        previewCanvas->setText(QCoreApplication::translate("MainWindow", "Animation will go here", nullptr));
        animationDisplayButton->setText(QCoreApplication::translate("MainWindow", "display animation", nullptr));
        brushButton->setText(QCoreApplication::translate("MainWindow", "Brush", nullptr));
        eraserButton->setText(QCoreApplication::translate("MainWindow", "Eraser", nullptr));
        mirrorPenButton->setText(QCoreApplication::translate("MainWindow", "Mirror Pen", nullptr));
        colorChangeButton->setText(QCoreApplication::translate("MainWindow", "Change Color", nullptr));
        addFrameButton->setText(QCoreApplication::translate("MainWindow", "Add", nullptr));
        removeFrameButton->setText(QCoreApplication::translate("MainWindow", "Remove", nullptr));
        duplicateFrameButton->setText(QCoreApplication::translate("MainWindow", "Duplicate Frame", nullptr));
        logo->setText(QCoreApplication::translate("MainWindow", "CatDog Logo (TBA)", nullptr));
        onionLayer->setText(QCoreApplication::translate("MainWindow", "Sprite will go here", nullptr));
        onionBox->setText(QCoreApplication::translate("MainWindow", "Onion!", nullptr));
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
