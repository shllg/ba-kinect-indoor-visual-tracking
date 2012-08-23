#include "DFApplicationWindow.h"


// ===========================================
// constructor
// ===========================================
DFApplicationWindow::DFApplicationWindow(QObject * parent) :
p_parent(parent) {
   
   setWindowTitle(tr("DeskFinder Prototype Application"));
   resize(1300, 750);
   
   initializeMenuBar();       // create menu bar
   initializeLayout();        // create basic components
   initializeControls();      // create control section
}

// ===========================================
// initializes the menu bar
// ===========================================
void DFApplicationWindow::initializeMenuBar() {
   p_fileMenu = menuBar()->addMenu(tr("&File"));
   
   // save settings action
   p_saveCurrentSettings = new QAction(tr("save settings"), this);
   p_saveCurrentSettings->setStatusTip(tr("Saves the made settings so that they will be loaded on next startup."));
   p_fileMenu->addAction(p_saveCurrentSettings);
   connect(p_saveCurrentSettings, SIGNAL(triggered(bool)), this, SLOT(slotSaveSettings(bool)));
   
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
   // create controls widget
   p_controlsWidget = new QWidget(this);
   p_controlsWidgetLayout = new QVBoxLayout(p_controlsWidget);
   p_controlsWidgetLayout->setAlignment(Qt::AlignTop);
   p_controlsWidget->setLayout(p_controlsWidgetLayout);
   p_layout->addWidget(p_controlsWidget, 0, 2, 2, 1);
   
   // top group box
   QVBoxLayout * misc_control_layout = new QVBoxLayout;
   QGroupBox * misc_control_box = new QGroupBox(tr("general"));
   misc_control_box->setLayout(misc_control_layout);
   p_controlsWidgetLayout->addWidget(misc_control_box, 0);
   
   // create percentage label
   p_labelStatusCreateBackground = new QLabel(this);
   p_labelStatusCreateBackground->setText("0 %");
   p_labelStatusCreateBackground->setAlignment(Qt::AlignHCenter);
   misc_control_layout->addWidget(p_labelStatusCreateBackground);
   
   // create background button
   p_btnCreateBackground = new QPushButton("recreate background", p_controlsWidget);
   misc_control_layout->addWidget(p_btnCreateBackground, 0);
   connect(p_btnCreateBackground, SIGNAL(clicked()), this, SLOT(slotCreateBackground()));   
   
   p_tilt_angle = new QSlider(Qt::Horizontal);
   p_tilt_angle->setValue(0);
   p_tilt_angle->setMaximum(25);
   p_tilt_angle->setMinimum(-25);
   p_tilt_angle->setSingleStep(1);
   p_tilt_angle->setPageStep(5);
   p_tilt_angle->setTickPosition(QSlider::TicksBothSides);
   misc_control_layout->addWidget(p_tilt_angle, 0);
   connect(p_tilt_angle, SIGNAL(valueChanged(int)), this, SLOT(slotNewTiltAngle(int)));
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
// SLOT: write new percentage
// ===========================================
void DFApplicationWindow::slotNewCreateBackgroundPercentage(float percentage) {
   p_labelStatusCreateBackground->setText(QString("loading background: %1%").arg(percentage));
}


// ===========================================
// SLOT: emits the signal, that the background
// need to be renewed
// ===========================================
void DFApplicationWindow::slotCreateBackground() {
   emit fireNewBackgroundCreation();
}


// ===========================================
// SLOT: emits the signal, that contains the
// new camera tilt angle
// ===========================================
void DFApplicationWindow::slotNewTiltAngle(int value) {
   emit fireNewTiltAngle(value);
}


// ===========================================
// SLOT: emits the signal, that the settings 
// of the GUI are save persitent
// ===========================================
void DFApplicationWindow::slotSaveSettings(bool checked) {
   emit fireSaveSettings();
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
