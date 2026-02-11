#ifndef DIALOG_H
#define DIALOG_H


#pragma execution_character_set("utf_8")
#include <QDialog>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QGraphicsVideoItem>
#include <QFileDialog>
#include <QGraphicsScene>
#include <QMessageBox>
#include <QAudioOutput>
#include <QString>
#include <QVector>
#include <QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();
    void uiAndControls_Style();



signals:



private slots:
    void initPlayer();
    void controls_pixcture();
    void on_pushButton_Open_clicked();
    void on_pushButton_Play_clicked();
    void on_pushButton_Mute_clicked();
    void on_horizontalSlider_Sound_sliderMoved(int position);
    void VideoSliderChange();
    void addVideoList(QString strAllFiles,QString FileInfo);
    void on_listWidget_VideoList_itemDoubleClicked(QListWidgetItem *item);
    void on_pushButton_deleteFromVideoList_clicked();



private:
    Ui::Dialog *ui;

    QMediaPlayer *player;
    QSet<QString> videoSet;  //相当于查重器
    QVector<QString> videoList;
    QGraphicsVideoItem *videoItem;
    QString durationTime,positionTime;
    QAudioOutput *audioOutput;
    QVideoWidget *videoWidget;
    float volume() const;



};
#endif // DIALOG_H
