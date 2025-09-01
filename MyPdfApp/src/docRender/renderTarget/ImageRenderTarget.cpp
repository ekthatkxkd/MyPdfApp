#include "include/docRender/renderTarget/ImageRenderTarget.h"
#include <QDebug>
#include <string>

ImageRenderTarget::ImageRenderTarget(QImage::Format format)
    : RenderTarget() {
    initDefaultImage(format);

    initPainter();
}

ImageRenderTarget::~ImageRenderTarget() {
    if (painter && painter->isActive()) {
        painter->end();
    }
}

void ImageRenderTarget::initDefaultImage(QImage::Format format) {
    image = std::make_shared<QImage>(pageSettings.pxImageSize, format);
    image->fill(Qt::white);

    // DPI 정보 설정 (QPainter 스케일링 정확성을 위해)
    double dotsPerMeter = pageSettings.resolution * 39.3701; // 1인치 = 39.3701 dots/meter
    image->setDotsPerMeterX(qRound(dotsPerMeter));
    image->setDotsPerMeterY(qRound(dotsPerMeter));

    previewImages.append(image);
}

void ImageRenderTarget::initPainter() {
    static int nNum = 0;
    nNum++;
    std::string sNum = std::to_string(nNum);

    if (image != nullptr) {
        if (painter != nullptr) {
            painter->begin(image.get());
        } else {
            painter = std::make_unique<QPainter>(image.get());
        }

        painter->setRenderHint(QPainter::Antialiasing);

        qDebug() << "[LLDDSS] image->width() : " << image->width();
        qDebug() << "[LLDDSS] image->height() : " << image->height();
        qDebug() << "[LLDDSS] image x : " << (image->width()/2);
        qDebug() << "[LLDDSS] image y : " << (image->height()-10);

        painter->drawText(image->width()/2, image->height()-10, QString::fromStdString(sNum));


        painter->translate(pageSettings.pxMargins, pageSettings.pxMargins);
    }
}

void ImageRenderTarget::newPage() {
    painter->end();

    initDefaultImage();

    initPainter();
}

void ImageRenderTarget::finalize() {
    // previewImages.clear();

    if (painter && painter->isActive()) {
        painter->end();
    }
}

bool ImageRenderTarget::saveImage(const QString& filename, const char* format) {
    if (!image) return false;
    return image->save(filename, format);
}
