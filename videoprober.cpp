#include "videoprober.h"

videoprober::videoprober(QObject *parent) : QObject(parent), m_probe(new QVideoProbe(this))//构造函数变量QVideoProbe
{
    connect(m_probe, &QVideoProbe::videoFrameProbed,
                this, &videoprober::handleFrame);//视频帧可用时触发，触发频率和视频帧率相同可以用作视频帧处理

}
bool videoprober::attachToSource(QMediaObject *source) {
    if (!m_probe->setSource(source)) {
        qDebug() << "视频探针绑定失败";
        return false;
    }else{
    qDebug() << "视频探帧绑定成功";
    return true;
    }
}
void videoprober::handleFrame(const QVideoFrame &frame) {
    // 采样控制：每3帧处理1次（可调节）
    if (++m_frameCounter % 6 != 0) return;

    QVideoFrame cloneFrame(frame);
    if (!cloneFrame.map(QAbstractVideoBuffer::ReadOnly)) {
        qWarning() << "视频帧获取失败";
        return;
    }//

    // 自动检测并转换格式
    QImage::Format format = QVideoFrame::imageFormatFromPixelFormat(
        cloneFrame.pixelFormat());

    if (format == QImage::Format_Invalid) {
        // 不支持的格式转换为RGB32
        format = QImage::Format_RGB32;
        qDebug() << "Unsupported format, converting to RGB32";
    }

    // 创建图像（不复制数据）
    QImage image(
        cloneFrame.bits(),
        cloneFrame.width(),
        cloneFrame.height(),
        cloneFrame.bytesPerLine(),
        format
    );

    // 必须复制图像数据（原始数据会在unmap后失效）
    QImage processedImage =  image.copy();
    cloneFrame.unmap();
    // 镜像处理（相机原始帧通常是镜像的）
    emit frameProcessed( processedImage.mirrored(false, true));
}
