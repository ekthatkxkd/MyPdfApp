#include "include/docRender/renderTarget/PdfRenderTarget.h"
#include <QDebug>

// PdfRenderTarget 구현
PdfRenderTarget::PdfRenderTarget(const QString& filename) : RenderTarget() {
    initDefaultPdf(filename);

    painter = std::make_unique<QPainter>(pdfWriter.get());

    //////// [1]
    // pdfWriter->setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);
    nPageNum++;
    std::string sNum = std::to_string(nPageNum);
    // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-10, QString::fromStdString(sNum));
    // pdfWriter->setPageMargins(pageSettings.mmMargins, QPageLayout::Millimeter);
    //////// [2]
    // painter->save();  // 현재 상태 저장
    // pdfWriter->setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);

    // // QFont font = painter->font();
    // // font.setPointSize(10);
    // // painter->setFont(font);

    // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-10, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-20, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-30, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-40, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-50, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-60, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-70, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-80, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-90, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-100, QString::fromStdString(sNum));


    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+10, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+20, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+30, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+40, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+50, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+60, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+70, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+80, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+90, QString::fromStdString(sNum));
    // // painter->drawText(pdfWriter->width()/2, pdfWriter->height()+100, QString::fromStdString(sNum));

    // painter->restore();  // 이전 상태 복원
    // pdfWriter->setPageMargins(pageSettings.mmMargins, QPageLayout::Millimeter);
    ////////[3]
    // 현재 마진 상태에서 절대 좌표로 페이지 번호 그리기
    // 폰트 설정
    QFont font = painter->font();
    font.setPointSize(10);
    painter->setFont(font);

    // 현재 마진 정보 가져오기
    QMarginsF margins = pageSettings.mmMargins;
    qreal mmToPixel = pdfWriter->resolution() / 25.4;

    // 페이지 하단 중앙에 그리기 (마진 영역에)
    painter->save();
    painter->resetTransform();  // 변환 행렬 초기화

    // 절대 좌표 계산
    qreal pageWidthPx = (297 * mmToPixel);  // A4 width in pixels
    qreal pageHeightPx = (210 * mmToPixel); // A4 height in pixels
    qreal x = pageWidthPx / 2 - 20; // 중앙에서 약간 왼쪽
    qreal y = pageHeightPx - (margins.bottom() * mmToPixel / 2);

    // painter->drawText(x, y, QString::fromStdString(sNum));
    painter->drawText(1240, 3498, QString::fromStdString(sNum));
    painter->restore();
    ////////
}

PdfRenderTarget::~PdfRenderTarget() {
    if (painter && painter->isActive()) {
        painter->end();
    }
}

void PdfRenderTarget::initDefaultPdf(const QString& filename) {
    pdfWriter = std::make_unique<QPdfWriter>(filename);
    // pdfWriter->setPageSize(QPageSize(pageSize, QPageSize::Point));
    pdfWriter->setPageSize(QPageSize(QPageSize::A4));
    pdfWriter->setPageMargins(pageSettings.mmMargins, QPageLayout::Millimeter);
    // pdfWriter->setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);
    pdfWriter->setResolution(pageSettings.resolution);
}

void PdfRenderTarget::newPage() {
    if (pdfWriter) {
        nPageNum++;
        std::string sNum = std::to_string(nPageNum);


        pdfWriter->newPage();

        //////// [1]
        // pdfWriter->setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);

        // qDebug() << "[LLDDSS] pdfWriter->width() : " << pdfWriter->width();
        // qDebug() << "[LLDDSS] pdfWriter->height() : " << pdfWriter->height();

        // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-10, QString::fromStdString(sNum));

        // pdfWriter->setPageMargins(pageSettings.mmMargins, QPageLayout::Millimeter);
        //////// [2]
        // painter->save();  // 현재 상태 저장
        // pdfWriter->setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);

        // QFont font = painter->font();
        // font.setPointSize(10);
        // painter->setFont(font);

        // painter->drawText(pdfWriter->width()/2, pdfWriter->height()-10, QString::fromStdString(sNum));

        // painter->restore();  // 이전 상태 복원
        // pdfWriter->setPageMargins(pageSettings.mmMargins, QPageLayout::Millimeter);
        //////// [3]

        // 현재 마진 상태에서 절대 좌표로 페이지 번호 그리기
        // 폰트 설정
        QFont font = painter->font();
        font.setPointSize(10);
        painter->setFont(font);

        // 현재 마진 정보 가져오기
        QMarginsF margins = pageSettings.mmMargins;
        qreal mmToPixel = pdfWriter->resolution() / 25.4;

        // 페이지 하단 중앙에 그리기 (마진 영역에)
        painter->save();
        painter->resetTransform();  // 변환 행렬 초기화

        // 절대 좌표 계산
        qreal pageWidthPx = (210 * mmToPixel);  // A4 width in pixels
        qreal pageHeightPx = (297 * mmToPixel); // A4 height in pixels
        qreal x = pageWidthPx / 2 - 20; // 중앙에서 약간 왼쪽
        qreal y = pageHeightPx - (margins.bottom() * mmToPixel / 2);

        qDebug() << "[LLDDSS] pageWidthPx : " << pageWidthPx;
        qDebug() << "[LLDDSS] pageHeightPx : " << pageHeightPx;
        qDebug() << "[LLDDSS] pdf x : " << x;
        qDebug() << "[LLDDSS] pdf y : " << y;

        // painter->drawText(x, y, QString::fromStdString(sNum));
        // painter->drawText(1240, 3498, QString::fromStdString(sNum));
        // for (int i = 3498; i >= 3200; i--) {
        //     painter->drawText(1240, i, QString::fromStdString(sNum));
        // }
        painter->drawText(1240, 3300, QString::fromStdString(sNum));
        painter->restore();
        ////////
    }
}

void PdfRenderTarget::finalize() {
    if (painter && painter->isActive()) {
        painter->end();
    }
}
