#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    uiAndControls_Style();  //设置背景和控件优化
    controls_pixcture(); //按键图标
    initPlayer();  //初始化变量
    VideoSliderChange();  //视频同步进度条
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::initPlayer()
{
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    videoWidget = new QVideoWidget(ui->widget_VideoContainer);
    videoWidget->resize(ui->widget_VideoContainer->size());

    //音频输出
    audioOutput->setVolume(0.5);
    ui->horizontalSlider_Sound->setValue(50);
    player->setAudioOutput(audioOutput);
    videoWidget->show();

    //视频输出
    player->setVideoOutput(videoWidget);
}



void Dialog::controls_pixcture(){


}





void Dialog::on_pushButton_Open_clicked()
{
    QString strCurrentPath = QDir::homePath();  //获取系统当前目录
    QString strDlogTitle = "请选择MP4视频文件";//打开文件对话框标题名称
    QString strFilter = "MP4 Files(*.mp4);;All File(*.*)"; //打开视频文件过滤器
    QString strAllFiles = QFileDialog::getOpenFileName(this,strDlogTitle,strCurrentPath,strFilter);


    if(strAllFiles.isEmpty()){
        QMessageBox::critical(this,"提示","打开MP4视频文件失败，请重新检查!",QMessageBox::Yes);
        return;
    }
    else
    {
        // 先检查是否重复
        bool isDuplicate = false;
        if (videoSet.contains(strAllFiles)) {
            QMessageBox::information(this,"提示","重复添加");
            return;
        }

        //根据检查结果处理
        videoSet.insert(strAllFiles);
        QFileInfo FileInfo(strAllFiles);
        addVideoList(strAllFiles, FileInfo.fileName());
        ui->label_VideoName->setText(FileInfo.fileName());


    }


    //视频加载
    player->setSource(QUrl::fromLocalFile(strAllFiles));
    videoWidget->show();
    player->play();
}









void Dialog::on_pushButton_Play_clicked()
{
    if(videoList.isEmpty()) QMessageBox::information(this,"提示","播放列表无视频",QMessageBox::Yes);
    if (player->playbackState() == QMediaPlayer::PlayingState) {
        player->pause();  // 如果正在播放，则暂停
    } else {
        player->play();   // 否则开始播放
    }
}





void Dialog::on_pushButton_Mute_clicked()
{
    QAudioOutput *audioOutput = player->audioOutput();
    if (!audioOutput) return;

    audioOutput->setMuted(!audioOutput->isMuted());

}


void Dialog::on_horizontalSlider_Sound_sliderMoved(int volume)
{
    float volume_f = static_cast<float>(volume);
    audioOutput->setVolume(volume_f/=100);

}




static QString formatTime(qint64 ms)
{
    int seconds = ms / 1000;
    int minutes = seconds / 60;
    int hours   = minutes / 60;

    seconds %= 60;
    minutes %= 60;

    if (hours > 0)
        return QString("%1:%2:%3")
            .arg(hours, 2, 10, QChar('0'))
            .arg(minutes, 2, 10, QChar('0'))
            .arg(seconds, 2, 10, QChar('0'));
    else
        return QString("%1:%2")
            .arg(minutes, 2, 10, QChar('0'))
            .arg(seconds, 2, 10, QChar('0'));
}
void Dialog::VideoSliderChange(){
    // 视频总时长 → slider 范围
    connect(player, &QMediaPlayer::durationChanged,
            this, [this](qint64 duration) {
                ui->horizontalSlider_Position->setRange(0, duration);


                //更新成员时间变量
                durationTime = formatTime(duration);
            });

    // 播放进度 → slider 跟随
    connect(player, &QMediaPlayer::positionChanged,
            this, [this](qint64 position) {
                if (!ui->horizontalSlider_Position->isSliderDown()) {
                    ui->horizontalSlider_Position->setValue(position);
                }

                //更新成员时间变量
                positionTime = formatTime(position);
                ui->label_Ratio->setText(positionTime + " / " + durationTime);
            });

    // slider 拖动 → 播放进度
    connect(ui->horizontalSlider_Position, &QSlider::sliderReleased,
            this, [this]() {
                player->setPosition(ui->horizontalSlider_Position->value());
            });
}


void Dialog::addVideoList(QString strAllFiles,QString FileInfo){
    videoList.append(strAllFiles);
    // 创建一个QListWidgetItem
    QListWidgetItem *item = new QListWidgetItem(FileInfo);

    // 将完整路径存储在UserRole中
    item->setData(Qt::UserRole, strAllFiles);

    // 添加到列表
    ui->listWidget_VideoList->addItem(item);

}

void Dialog::on_pushButton_deleteFromVideoList_clicked()
{
    QListWidgetItem *item = ui->listWidget_VideoList->currentItem();
    if (!item) {
        QMessageBox::information(this, "提示", "请先选择要删除的视频");
        return;
    }

    QString filePath = item->data(Qt::UserRole).toString();
    QString currentPath = player->source().toLocalFile();

    //当前视频索引
    int removeIndex = videoList.indexOf(filePath);

    //如果删除的是当前正在播放的视频
    if (filePath == currentPath) {
        player->stop();                 //停止播放
        player->setSource(QUrl());      //清空 source
    }

    //从容器中移除
    videoList.removeAll(filePath);
    videoSet.remove(filePath);

    //从 UI 列表移除
    delete ui->listWidget_VideoList->takeItem(
        ui->listWidget_VideoList->row(item)
        );

    //决定是否播放下一个
    if (filePath == currentPath && !videoList.isEmpty()) {

        int nextIndex = qMin(removeIndex, videoList.size() - 1);
        QString nextVideo = videoList.at(nextIndex);

        player->setSource(QUrl::fromLocalFile(nextVideo));
        player->play();

        ui->listWidget_VideoList->setCurrentRow(nextIndex);
        ui->label_VideoName->setText(QFileInfo(nextVideo).fileName());
    }

    //如果列表已空 → UI 复位
    if (videoList.isEmpty()) {
        ui->horizontalSlider_Position->setValue(0);
        ui->label_Ratio->setText("00:00 / 00:00");
    }
}





void Dialog::on_listWidget_VideoList_itemDoubleClicked(QListWidgetItem *item)
{
    if (item) {
        // 直接从item获取存储的路径
        QString videoPath = item->data(Qt::UserRole).toString();

        // 播放视频
        if (!videoPath.isEmpty()) {
            player->setSource(QUrl::fromLocalFile(videoPath));
            player->play();
        }
    }

}


void Dialog::uiAndControls_Style(){
    ui->listWidget_VideoList->setStyleSheet(R"(
QListWidget {
    background: rgba(255, 255, 255, 120);   /* 半透明 */
    border: none;
    border-radius: 12px;
    padding: 6px;
    color: #1e2a38;
    font-size: 14px;
}

QListWidget::item {
    background: transparent;
    padding: 8px 10px;
    margin: 4px 2px;
    border-radius: 8px;
}

QListWidget::item:hover {
    background: rgba(100, 180, 255, 120);
}

QListWidget::item:selected {
    background: rgba(70, 160, 240, 180);
    color: white;
}
)");

    this->setStyleSheet(R"(
QDialog {
    background-image: url(:/Background/grass.png);
    background-repeat: no-repeat;
    background-position: center;
    background-attachment: fixed;
}

QPushButton {
    background-color: rgba(255,255,255,180);
    border-radius: 8px;
    padding: 6px 12px;
}

QPushButton:hover {
    background-color: rgba(255,255,255,220);
}

QSlider::groove:horizontal {
    height: 6px;
    background: rgba(255,255,255,120);
    border-radius: 3px;
}

QSlider::handle:horizontal {
    width: 14px;
    background: white;
    margin: -4px 0;
    border-radius: 7px;
}
)");

}





