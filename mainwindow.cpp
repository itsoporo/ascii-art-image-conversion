#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <qfiledialog.h>
#include <QFile>
#include <QImage>
#include <QDebug>
#include <QPixmap>
#include <QPainter>
#include <cmath>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{   
    delete ui;
}

static QString density = "-+*;/?$%";
static int lastCached = 0;
static float imageAspect = 1;

void MainWindow::CalculateArt() {
    int columns = ui->horizontalSlider->value();

    int width = ui->ImageOutput->width();
    int height = (float)(imageAspect*width);
    int incrementY = (int)std::floor((float)width/(float)columns);
    int incrementX = incrementY;

    QFont font_pixel;
    font_pixel.setFamily("Monospace");
    font_pixel.setStyleHint(QFont::TypeWriter);
    font_pixel.setPixelSize(incrementY); // Fixed size in pixels

    int rows = height/incrementY;

    qInfo() << imageAspect << width << " " << height;


    QString fileName = ui->FileLabelPath->text();
    QImage file (fileName);

    QImage scaledFile = file.scaled(columns, rows, Qt::IgnoreAspectRatio, Qt::FastTransformation);

    QPixmap canvas(width, height);
    canvas.fill(Qt::transparent);

    QPainter painter(&canvas);
    painter.setFont(font_pixel);

    for (int y = 0; y < rows; ++y) {
        QString rowText = "";
        for (int x = 0; x < columns; ++x) {
            QPoint pixelLocation = QPoint(x, y);
            QColor pixelColor = scaledFile.pixelColor(pixelLocation);

            int R = pixelColor.red();
            int G = pixelColor.green();
            int B = pixelColor.blue();

            float gray = (0.299f * R + 0.587f * G + 0.114f * B); // formula for brightness
            float ratio = gray / 255.0f;

            int densityIndex = std::min((int)(ratio*density.length()), (int)(density.length() - 1));
            QString densityPicked = density.mid(densityIndex, 1);

            painter.setPen(pixelColor);
            painter.drawText(x*incrementX, y*incrementY + font_pixel.pixelSize(), densityPicked);
        }
    }

    painter.end();
    ui->ImageOutput->setPixmap(canvas);
}

void MainWindow::on_FileButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "/home", tr("Images (*.png *.xpm *.jpg)"));

    if (!fileName.isEmpty()) {
        ui->FileLabelPath->setText(fileName);

        QPixmap pix(fileName);
        imageAspect = (float)pix.height()/pix.width();

        // ui->ImageOutput->setPixmap(pix.scaled(pix.size(), Qt::AspectRatioMode::KeepAspectRatio));
        // ui->ImageOutput->setMaximumWidth(pix.width());
        // ui->ImageOutput->setMaximumHeight(pix.height()*imageAspect);

        CalculateArt();

    }
}
void MainWindow::on_ColorText_returnPressed()
{
    QString colorString = ui->ColorText->text();
    if (colorString.length()== 7) {
        bool ok;

        int R = colorString.mid(1, 2).toInt(&ok, 16);
        int G = colorString.mid(3, 2).toInt(&ok, 16);
        int B = colorString.mid(5, 2).toInt(&ok, 16);

        if (ok) {
            QString styleString = QString("QLabel { background-color : rgb(%1, %2, %3); }").arg(QString::number(R),QString::number(G),QString::number(B));
            ui->ColorOutput->setStyleSheet(styleString);
            ui->ImageOutput->setStyleSheet(styleString);
        }
    }
}

void MainWindow::on_horizontalSlider_sliderMoved(int position) {
}


void MainWindow::on_spinBox_valueChanged(int rows) {
    if (ui->horizontalSlider->value() != rows) {
        ui->horizontalSlider->setValue(rows);
    }
}


void MainWindow::on_horizontalSlider_valueChanged(int value)
{
    ui->spinBox->setValue(value);
    CalculateArt();
}

