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
    // 采样控制：每30帧处理1次
    if (++m_frameCounter % 30 != 0) return;

    QVideoFrame cloneFrame(frame);
    if (!cloneFrame.map(QAbstractVideoBuffer::ReadOnly)) {
        qWarning() << "视频帧获取失败";
        return;
    }

    // 获取帧的尺寸
    int width = cloneFrame.width();
    int height = cloneFrame.height();

    QVideoFrame::PixelFormat pixelFormat = cloneFrame.pixelFormat();
    qDebug() << "视频帧格式:" << pixelFormat << "尺寸:" << width << "x" << height;

    // 创建目标图像
    QImage image(width, height, QImage::Format_RGB32);
    const uchar* frameData = cloneFrame.bits();

    // YUYV转RGB转换
    for (int y = 0; y < height; ++y) {
        const uchar* yuyvLine = frameData + y * cloneFrame.bytesPerLine();
        QRgb* rgbLine = reinterpret_cast<QRgb*>(image.scanLine(y));

        for (int x = 0; x < width; x += 2) {
            // 读取YUYV格式的4个字节 (Y0 U0 Y1 V0)
            int y0 = yuyvLine[x * 2];
            int u = yuyvLine[x * 2 + 1];
            int y1 = yuyvLine[x * 2 + 2];
            int v = yuyvLine[x * 2 + 3];

            // YUV转RGB公式
            auto yuvToRgb = [](int y, int u, int v) -> QRgb {
                int c = y - 16;
                int d = u - 128;
                int e = v - 128;

                int r = qBound(0, (298 * c + 409 * e + 128) >> 8, 255);
                int g = qBound(0, (298 * c - 100 * d - 208 * e + 128) >> 8, 255);
                int b = qBound(0, (298 * c + 516 * d + 128) >> 8, 255);

                return qRgb(r, g, b);
            };

            // 转换两个像素点
            rgbLine[x] = yuvToRgb(y0, u, v);
            if (x + 1 < width) {
                rgbLine[x + 1] = yuvToRgb(y1, u, v);
            }
        }
    }

    // 解锁视频帧
    cloneFrame.unmap();
    if(image.isNull())qDebug()<<"图片为空";
    // 镜像处理并发送信号
    emit frameProcessed(image);
}

