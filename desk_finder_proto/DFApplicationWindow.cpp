#include "DFApplicationWindow.h"


// ===========================================
// constructor
// ===========================================
DFApplicationWindow::DFApplicationWindow(QObject * parent) :
p_parent(parent) {
   
   setWindowTitle(tr("DeskFinder Prototype Application"));
   resize(1300, 750);
   
   initializeLayout();        // create basic components
   initializeControls();      // create control section
}

// ===========================================
// initializes the basic layout
// ===========================================
void DFApplicationWindow::initializeLayout() {
   
   // set main layout
   p_centralWidget = new QWidget(this);
   p_layout = new QGridLayout();
   p_layout->setSpacing(0);
   p_layout->setColumnMinimumWidth(0, 500);
   p_layout->setColumnMinimumWidth(1, 500);
   p_layout->setColumnMinimumWidth(2, 300);
   p_centralWidget->setLayout(p_layout);
   setCentralWidget(p_centralWidget);
   
   // image widgets
   p_labelImageColor = new QLabel;
   p_labelImageColor->setBackgroundRole(QPalette::Base);
   p_labelImageColor->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_labelImageColor->setScaledContents(true);
   p_labelImageColor->setMargin(0);
   p_labelImageColor->resize(500, 375);
   p_layout->addWidget(p_labelImageColor, 0, 0);
   
   p_labelImageDepth = new QLabel;
   p_labelImageDepth->setBackgroundRole(QPalette::Base);
   p_labelImageDepth->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_labelImageDepth->setScaledContents(true);
   p_labelImageDepth->setMargin(0);
   p_labelImageDepth->resize(500, 375);
   p_layout->addWidget(p_labelImageDepth, 1, 0);
   
   p_labelImageColorMask = new QLabel;
   p_labelImageColorMask->setBackgroundRole(QPalette::Base);
   p_labelImageColorMask->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_labelImageColorMask->setScaledContents(true);
   p_labelImageColorMask->setMargin(0);
   p_labelImageColorMask->resize(500, 375);
   p_layout->addWidget(p_labelImageColorMask, 0, 1);
   
   p_labelImageDepthMask = new QLabel;
   p_labelImageDepthMask->setBackgroundRole(QPalette::Base);
   p_labelImageDepthMask->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
   p_labelImageDepthMask->setScaledContents(true);
   p_labelImageDepthMask->setMargin(0);
   p_labelImageDepthMask->resize(500, 375);
   p_layout->addWidget(p_labelImageDepthMask, 1, 1);
   
}

// ===========================================
// initializes the control section
// ===========================================
void DFApplicationWindow::initializeControls() {
   
}


// ===========================================
// SLOTS: writing new image data
// ===========================================
void DFApplicationWindow::slotNewImageColor(cv::Mat * image) { 
   p_labelImageColor->setPixmap(QPixmap::fromImage(mat3b2QImage(*image))); 
};
void DFApplicationWindow::slotNewImageColorMask(cv::Mat * image) {
   p_labelImageDepth->setPixmap(QPixmap::fromImage(matFloat2QImage(*image)));
}
void DFApplicationWindow::slotNewImageDepth(cv::Mat * image) {
   p_labelImageColorMask->setPixmap(QPixmap::fromImage(matFloat2QImage(*image)));
}
void DFApplicationWindow::slotNewImageDepthMask(cv::Mat * image) {
   p_labelImageDepthMask->setPixmap(QPixmap::fromImage(matFloat2QImage(*image)));
}


// ===========================================
// Converts an opencv Mat3b image to 
// a QImage instance
// ===========================================
QImage DFApplicationWindow::mat3b2QImage(const cv::Mat3b &src) {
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
// Converts an opencv Mat_<double> image to 
// a QImage instance
// ===========================================
QImage DFApplicationWindow::matFloat2QImage(const cv::Mat_<double> &src) {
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

// ===========================================
// destructor
// ===========================================
DFApplicationWindow::~DFApplicationWindow() {

   // image labels
   delete p_labelImageColor;
   delete p_labelImageColorMask;
   delete p_labelImageDepth;
   delete p_labelImageDepthMask;
   
   // layout and widget
   delete p_layout;
   delete p_centralWidget;
}
