#include "MainWindow.h"

//#include <QRect>


// ===========================================
// constructor
// ===========================================
MainWindow::MainWindow(QObject *parent) {
   setWindowTitle(tr("background substraction"));
   resize(1000, 750);
   
   // set layout
   p_layout = new QBoxLayout(QBoxLayout::LeftToRight, this);
   p_layout->setSpacing(0);
   
   p_imagesWidget = new QWidget(this);
   p_imagesWidget->resize(500,750);
   //p_imagesWidget->setGeometry(QRect(0,0,800,1200));
   
   p_imagesWidgetLayout = new QBoxLayout(QBoxLayout::TopToBottom, p_imagesWidget);
   p_imagesWidgetLayout->setSpacing(0);
   
   p_imagesWidget->setLayout(p_imagesWidgetLayout);
   p_layout->addWidget(p_imagesWidget);
   setLayout(p_layout);
   
   // image widgets
   p_image1 = new QLabel;
   p_image1->setBackgroundRole(QPalette::Base);
   p_image1->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_image1->setScaledContents(true);
   p_image1->setMargin(0);
   p_imagesWidgetLayout->addWidget(p_image1);
   
   p_image2 = new QLabel;
   p_image2->setBackgroundRole(QPalette::Base);
   p_image2->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_image2->setScaledContents(true);
   p_image2->setMargin(0);
   p_imagesWidgetLayout->addWidget(p_image2);
}

// ===========================================
// destructor
// ===========================================
MainWindow::~MainWindow() {
   
}


// ===========================================
// 
// ===========================================
void MainWindow::updateImage1Mat3b(cv::Mat3b image) {
   p_image1->setPixmap(QPixmap::fromImage(mat3b2QImage(image)));
}


// ===========================================
// 
// ===========================================
void MainWindow::updateImage2Mat3b(cv::Mat3b image) {
   p_image2->setPixmap(QPixmap::fromImage(mat3b2QImage(image)));
}


// ===========================================
// 
// ===========================================
QImage MainWindow::mat3b2QImage(const cv::Mat3b &src) {
   QImage dest(src.cols, src.rows, QImage::Format_ARGB32);
   for (int y = 0; y < src.rows; ++y) {
      const cv::Vec3b *srcrow = src[y];
      QRgb *destrow = (QRgb*)dest.scanLine(y);
      for (int x = 0; x < src.cols; ++x) {
         destrow[x] = qRgba(srcrow[x][2], srcrow[x][1], srcrow[x][0], 255);
      }
   }
   return dest;
}


// ===========================================
// 
// ===========================================
QImage MainWindow::matFloat2QImage(const cv::Mat_<double> &src) {
   double scale = 255.0;
   QImage dest(src.cols, src.rows, QImage::Format_ARGB32);
   for (int y = 0; y < src.rows; ++y) {
      const double *srcrow = src[y];
      QRgb *destrow = (QRgb*)dest.scanLine(y);
      for (int x = 0; x < src.cols; ++x) {
         unsigned int color = srcrow[x] * scale;
         destrow[x] = qRgba(color, color, color, 255);
      }
   }
   return dest;
}




/*
if (!guiMainThread)
        guiMainThread = new GuiReceiver;

    if (multiThreads)
        QMetaObject::invokeMethod(guiMainThread,
        "createWindow",
        Qt::BlockingQueuedConnection,
        Q_ARG(QString, QString(name)),
        Q_ARG(int, flags));
    else
        guiMainThread->createWindow(QString(name), flags);

    return 1; //Dummy value
    * 
    * 
    * 
    * 
    * 
* 
* 
* 
*/