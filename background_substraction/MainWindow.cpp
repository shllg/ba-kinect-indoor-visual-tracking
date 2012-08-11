#include "MainWindow.h"

#include <QString>


// ===========================================
// constructor
// ===========================================
MainWindow::MainWindow(QObject *parent) {
   m_createBackground = false;
   
   setWindowTitle(tr("background substraction"));
   resize(1300, 750);
   
   // set layout
   p_centralWidget = new QWidget(this);
   p_layout = new QGridLayout();
   p_layout->setSpacing(0);
   p_layout->setColumnMinimumWidth(0, 500);
   p_layout->setColumnMinimumWidth(1, 500);
   p_layout->setColumnMinimumWidth(2, 300);
   p_centralWidget->setLayout(p_layout);
   setCentralWidget(p_centralWidget);
   
   // image widgets
   p_image1 = new QLabel;
   p_image1->setBackgroundRole(QPalette::Base);
   p_image1->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_image1->setScaledContents(true);
   p_image1->setMargin(0);
   p_image1->resize(500, 375);
   p_layout->addWidget(p_image1, 0, 0);
   
   p_image2 = new QLabel;
   p_image2->setBackgroundRole(QPalette::Base);
   p_image2->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_image2->setScaledContents(true);
   p_image2->setMargin(0);
   p_image2->resize(500, 375);
   p_layout->addWidget(p_image2, 1, 0);
   
   p_image3 = new QLabel;
   p_image3->setBackgroundRole(QPalette::Base);
   p_image3->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_image3->setScaledContents(true);
   p_image3->setMargin(0);
   p_image3->resize(500, 375);
   p_layout->addWidget(p_image3, 0, 1);
   
   p_image4 = new QLabel;
   p_image4->setBackgroundRole(QPalette::Base);
   p_image4->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_image4->setScaledContents(true);
   p_image4->setMargin(0);
   p_image4->resize(500, 375);
   p_layout->addWidget(p_image4, 1, 1);
   
   // initialize control section
   initializeControls();
}

// ===========================================
// destructor
// ===========================================
MainWindow::~MainWindow() {
   
}

// ===========================================
// 
// ===========================================
void MainWindow::initializeControls() {
   p_controlsWidget = new QWidget(this);
   p_controlsWidgetLayout = new QVBoxLayout(p_controlsWidget);
   p_controlsWidgetLayout->setAlignment(Qt::AlignTop);
   p_controlsWidget->setLayout(p_controlsWidgetLayout);
   p_layout->addWidget(p_controlsWidget, 0, 2, 2, 1);
   
   // create percentage label
   p_labelStatusCreateBackground = new QLabel(this);
   p_labelStatusCreateBackground->setText("0 %");
   p_labelStatusCreateBackground->setAlignment(Qt::AlignHCenter);
   p_controlsWidgetLayout->addWidget(p_labelStatusCreateBackground);
   
   // create background button
   p_btnCreateBackground = new QPushButton("recreate background", p_controlsWidget);
   p_controlsWidgetLayout->addWidget(p_btnCreateBackground, 0);
   connect(p_btnCreateBackground, SIGNAL(clicked()), this, SLOT(slotCreateBackground()));
}

// ===========================================
// 
// ===========================================
void MainWindow::slotCreateBackground() {
   m_createBackground = true;
}

// ===========================================
// 
// ===========================================
void MainWindow::slotNewImageData() {
   p_image1->setPixmap(QPixmap::fromImage(m_imageData1));
   p_image2->setPixmap(QPixmap::fromImage(m_imageData2));
   p_image3->setPixmap(QPixmap::fromImage(m_imageData3));
   p_image4->setPixmap(QPixmap::fromImage(m_imageData4));
}


// ===========================================
// 
// ===========================================
void MainWindow::updateBackgroundCreateStatus(int percentage) {
   p_labelStatusCreateBackground->setText(QString::number(percentage) + " %");
}





// ===========================================
// 
// ===========================================
void MainWindow::updateImage1(cv::Mat3b image) { m_imageData1 = mat3b2QImage(image); }
void MainWindow::updateImage1(cv::Mat_<double> image) { m_imageData1 = matFloat2QImage(image); }
void MainWindow::updateImage2(cv::Mat3b image) { m_imageData2 = mat3b2QImage(image); }
void MainWindow::updateImage2(cv::Mat_<double> image) { m_imageData2 = matFloat2QImage(image); }
void MainWindow::updateImage3(cv::Mat3b image) { m_imageData3 = mat3b2QImage(image); }
void MainWindow::updateImage3(cv::Mat_<double> image) { m_imageData3 = matFloat2QImage(image); }
void MainWindow::updateImage4(cv::Mat3b image) { m_imageData4 = mat3b2QImage(image); }
void MainWindow::updateImage4(cv::Mat_<double> image) { m_imageData4 = matFloat2QImage(image); }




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