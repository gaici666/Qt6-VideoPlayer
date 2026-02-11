/********************************************************************************
** Form generated from reading UI file 'dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DIALOG_H
#define UI_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog
{
public:
    QGroupBox *groupBox;
    QWidget *widget_VideoContainer;
    QGroupBox *groupBox_2;
    QListWidget *listWidget_VideoList;
    QPushButton *pushButton_deleteFromVideoList;
    QPushButton *pushButton_Open;
    QPushButton *pushButton_Play;
    QSlider *horizontalSlider_Sound;
    QGroupBox *groupBox_3;
    QLabel *label_VideoName;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *label_Ratio;
    QSlider *horizontalSlider_Position;
    QPushButton *pushButton_Mute;

    void setupUi(QDialog *Dialog)
    {
        if (Dialog->objectName().isEmpty())
            Dialog->setObjectName("Dialog");
        Dialog->resize(750, 512);
        groupBox = new QGroupBox(Dialog);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(10, 10, 551, 371));
        widget_VideoContainer = new QWidget(groupBox);
        widget_VideoContainer->setObjectName("widget_VideoContainer");
        widget_VideoContainer->setGeometry(QRect(10, 40, 528, 297));
        groupBox_2 = new QGroupBox(Dialog);
        groupBox_2->setObjectName("groupBox_2");
        groupBox_2->setGeometry(QRect(570, 10, 171, 371));
        listWidget_VideoList = new QListWidget(groupBox_2);
        listWidget_VideoList->setObjectName("listWidget_VideoList");
        listWidget_VideoList->setGeometry(QRect(10, 40, 151, 297));
        pushButton_deleteFromVideoList = new QPushButton(groupBox_2);
        pushButton_deleteFromVideoList->setObjectName("pushButton_deleteFromVideoList");
        pushButton_deleteFromVideoList->setGeometry(QRect(35, 340, 100, 27));
        pushButton_Open = new QPushButton(Dialog);
        pushButton_Open->setObjectName("pushButton_Open");
        pushButton_Open->setGeometry(QRect(22, 428, 101, 31));
        pushButton_Play = new QPushButton(Dialog);
        pushButton_Play->setObjectName("pushButton_Play");
        pushButton_Play->setGeometry(QRect(129, 428, 101, 31));
        horizontalSlider_Sound = new QSlider(Dialog);
        horizontalSlider_Sound->setObjectName("horizontalSlider_Sound");
        horizontalSlider_Sound->setGeometry(QRect(345, 435, 160, 21));
        horizontalSlider_Sound->setOrientation(Qt::Orientation::Horizontal);
        groupBox_3 = new QGroupBox(Dialog);
        groupBox_3->setObjectName("groupBox_3");
        groupBox_3->setGeometry(QRect(20, 470, 721, 41));
        QFont font;
        font.setBold(true);
        groupBox_3->setFont(font);
        label_VideoName = new QLabel(groupBox_3);
        label_VideoName->setObjectName("label_VideoName");
        label_VideoName->setGeometry(QRect(10, 10, 261, 20));
        QFont font1;
        font1.setFamilies({QString::fromUtf8("\345\256\213\344\275\223")});
        font1.setPointSize(11);
        font1.setBold(true);
        font1.setItalic(false);
        font1.setUnderline(true);
        label_VideoName->setFont(font1);
        layoutWidget = new QWidget(Dialog);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(19, 390, 531, 20));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label_Ratio = new QLabel(layoutWidget);
        label_Ratio->setObjectName("label_Ratio");

        horizontalLayout->addWidget(label_Ratio);

        horizontalSlider_Position = new QSlider(layoutWidget);
        horizontalSlider_Position->setObjectName("horizontalSlider_Position");
        horizontalSlider_Position->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout->addWidget(horizontalSlider_Position);

        pushButton_Mute = new QPushButton(Dialog);
        pushButton_Mute->setObjectName("pushButton_Mute");
        pushButton_Mute->setGeometry(QRect(240, 428, 101, 31));
        groupBox_3->raise();
        groupBox_2->raise();
        pushButton_Open->raise();
        pushButton_Play->raise();
        horizontalSlider_Sound->raise();
        groupBox->raise();
        layoutWidget->raise();
        pushButton_Mute->raise();

        retranslateUi(Dialog);

        QMetaObject::connectSlotsByName(Dialog);
    } // setupUi

    void retranslateUi(QDialog *Dialog)
    {
        Dialog->setWindowTitle(QCoreApplication::translate("Dialog", "MP4\346\222\255\346\224\276\345\231\250 V1.0", nullptr));
        groupBox->setTitle(QCoreApplication::translate("Dialog", "\350\247\206\351\242\221\347\224\273\351\235\242", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("Dialog", "\350\247\206\351\242\221\346\222\255\346\224\276\345\210\227\350\241\250", nullptr));
        pushButton_deleteFromVideoList->setText(QCoreApplication::translate("Dialog", "\345\210\240\351\231\244\350\247\206\351\242\221", nullptr));
        pushButton_Open->setText(QCoreApplication::translate("Dialog", "\346\211\223\345\274\200\350\247\206\351\242\221", nullptr));
        pushButton_Play->setText(QCoreApplication::translate("Dialog", "\345\274\200\345\247\213/\346\232\202\345\201\234", nullptr));
        groupBox_3->setTitle(QString());
        label_VideoName->setText(QCoreApplication::translate("Dialog", "\350\247\206\351\242\221\345\220\215\347\247\260\357\274\232", nullptr));
        label_Ratio->setText(QCoreApplication::translate("Dialog", "00\357\274\23200/00\357\274\23200", nullptr));
        pushButton_Mute->setText(QCoreApplication::translate("Dialog", "\351\235\231\351\237\263", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog: public Ui_Dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DIALOG_H
