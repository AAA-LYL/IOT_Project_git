#ifndef VIDEOPROBER_H
#define VIDEOPROBER_H
#include <QCamera>
#include <QObject>
#include <QVideoProbe>

class videoprober : public QObject
{
    Q_OBJECT
public:
    explicit videoprober(QObject *parent = nullptr);

        // 绑定视频源（相机/播放器/录制器）
        bool attachToSource(QMediaObject *source);
        // 视频帧处理函数
        void handleFrame(const QVideoFrame &frame);
    signals:
        // 帧处理完成信号
        void frameProcessed(const QImage &frame);




    private:
        QVideoProbe *m_probe;  // 视频探头核心对象
        int m_frameCounter = 0;// 帧计数器（用于采样控制）

};

#endif // VIDEOPROBER_H
