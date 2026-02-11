​前言
Qt 提供了强大的多媒体模块 Qt Multimedia，通过 QMediaPlayer + QVideoWidget / QGraphicsVideoItem 可以快速搭建跨平台的音视频播放应用。
本文分享一个轻量级视频播放器的实现，包含以下功能：
代码基于 Qt 6 编写，全部源码可直接编译运行（需在 .pro 中添加 multimedia 模块）。
 界面预览
主窗口为 QDialog，顶部是视频显示区（QVideoWidget 嵌入容器 widget_VideoContainer），下方为播放控制栏（播放/暂停、静音、音量滑动条、进度滑动条），右侧为播放列表（QListWidget）。
核心代码逐段解析
void Dialog::initPlayer()
{
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    videoWidget = new QVideoWidget(ui->widget_VideoContainer);
    videoWidget->resize(ui->widget_VideoContainer->size());

    audioOutput->setVolume(0.5);
    ui->horizontalSlider_Sound->setValue(50);
    player->setAudioOutput(audioOutput);
    player->setVideoOutput(videoWidget);
    videoWidget->show();
}
2. 打开文件、去重、添加到列表
void Dialog::on_pushButton_Open_clicked()
{
    QString strAllFiles = QFileDialog::getOpenFileName(this, ...);
    if (strAllFiles.isEmpty()) { /* 错误提示 */ }

    if (videoSet.contains(strAllFiles)) {
        QMessageBox::information(this, "提示", "重复添加");
        return;
    }

    videoSet.insert(strAllFiles);
    QFileInfo FileInfo(strAllFiles);
    addVideoList(strAllFiles, FileInfo.fileName());
    ui->label_VideoName->setText(FileInfo.fileName());

    player->setSource(QUrl::fromLocalFile(strAllFiles));
    player->play();
}
void Dialog::addVideoList(QString strAllFiles, QString FileInfo)
{
    videoList.append(strAllFiles);
    QListWidgetItem *item = new QListWidgetItem(FileInfo);
    item->setData(Qt::UserRole, strAllFiles);
    ui->listWidget_VideoList->addItem(item);
}

3. 播放/暂停、静音、音量控制
void Dialog::on_pushButton_Player_clicked()
{
    if (videoList.isEmpty()) {
        QMessageBox::information(this, "提示", "播放列表无视频");
        return;
    }
    if (player->playbackState() == QMediaPlayer::PlayingState)
        player->pause();
    else
        player->play();
}

void Dialog::on_pushButton_Mute_clicked()
{
    QAudioOutput *ao = player->audioOutput();
    if (ao) ao->setMuted(!ao->isMuted());
}

void Dialog::on_horizontalSlider_Sound_sliderMoved(int volume)
{
    audioOutput->setVolume(volume / 100.0f);
}

4. 视频进度条同步与拖动定位
static QString formatTime(qint64 ms) { /* 转换 mm:ss 或 hh:mm:ss */ }

void Dialog::VideoSliderChange()
{
    // 总时长 → 滑块范围
    connect(player, &QMediaPlayer::durationChanged,
            this, [this](qint64 duration) {
        ui->horizontalSlider_Position->setRange(0, duration);
        durationTime = formatTime(duration);
    });

    // 播放进度 → 滑块位置 & 时间标签
    connect(player, &QMediaPlayer::positionChanged,
            this, [this](qint64 position) {
        if (!ui->horizontalSlider_Position->isSliderDown()) {
            ui->horizontalSlider_Position->setValue(position);
        }
        positionTime = formatTime(position);
        ui->label_Ratio->setText(positionTime + " / " + durationTime);
    });

    // 滑块释放 → 设置播放位置
    connect(ui->horizontalSlider_Position, &QSlider::sliderReleased,
            this, [this]() {
        player->setPosition(ui->horizontalSlider_Position->value());
    });
}

5. 播放列表管理（删除、自动播放下一个）
删除当前选中视频：

void Dialog::on_pushButton_deleteFromVideoList_clicked()
{
    QListWidgetItem *item = ui->listWidget_VideoList->currentItem();
    if (!item) { /* 提示 */ return; }

    QString filePath = item->data(Qt::UserRole).toString();
    QString currentPath = player->source().toLocalFile();

    int removeIndex = videoList.indexOf(filePath);

    // 若删除的正是当前播放的视频，则停止并清空 source
    if (filePath == currentPath) {
        player->stop();
        player->setSource(QUrl());
    }

    videoList.removeAll(filePath);
    videoSet.remove(filePath);
    delete ui->listWidget_VideoList->takeItem(
        ui->listWidget_VideoList->row(item));

    // 如果删除的是当前播放的视频且列表非空，自动播放下一个
    if (filePath == currentPath && !videoList.isEmpty()) {
        int nextIndex = qMin(removeIndex, videoList.size() - 1);
        QString nextVideo = videoList.at(nextIndex);
        player->setSource(QUrl::fromLocalFile(nextVideo));
        player->play();
        ui->listWidget_VideoList->setCurrentRow(nextIndex);
        ui->label_VideoName->setText(QFileInfo(nextVideo).fileName());
    }

    if (videoList.isEmpty()) {
        ui->horizontalSlider_Position->setValue(0);
        ui->label_Ratio->setText("00:00 / 00:00");
    }
}

双击播放：

void Dialog::on_listWidget_VideoList_itemDoubleClicked(QListWidgetItem *item)
{
    QString videoPath = item->data(Qt::UserRole).toString();
    if (!videoPath.isEmpty()) {
        player->setSource(QUrl::fromLocalFile(videoPath));
        player->play();
    }
}

直接从 UserRole 取出完整路径，无需再拼接。

6. 界面美化 QSS
在 uiAndControls_Style() 中为各个控件设置了样式表，典型如：

this->setStyleSheet(R"(
QDialog {
    background-image: url(:/Background/grass.png);
    background-repeat: no-repeat;
    background-position: center;
}

QListWidget {
    background: rgba(255, 255, 255, 120);
    border: none;
    border-radius: 12px;
    padding: 6px;
}

QListWidget::item:hover {
    background: rgba(100, 180, 255, 120);
}
...
)");

 总结
本文实现了一个麻雀虽小五脏俱全的视频播放器，涉及了 Qt Multimedia 模块的常用类以及 QSet、QVector 的数据管理技巧。代码结构清晰，适合作为 Qt 多媒体编程的入门练习。你也可以在此基础上添加网络流播放、视频滤镜等进阶功能。

希望这篇文章对你有帮助！如果你也在学习 Qt，欢迎在评论区交流讨论。

​
