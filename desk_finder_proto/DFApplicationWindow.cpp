#include "DFApplicationWindow.h"

#include <QIntValidator>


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
   
   // start frames
   QIntValidator * v_start_frames = new QIntValidator(0, 4000);
   p_createStartFrames = new QLineEdit();
   p_createStartFrames->setAlignment(Qt::AlignHCenter);
   p_createStartFrames->setValidator(v_start_frames);
   p_createStartFrames->setText(QString("%1").arg(1000));
   misc_control_layout->addWidget(p_createStartFrames, 0);
   connect(p_createStartFrames, SIGNAL(textEdited(QString)), this, SLOT(slotUpdateStartFrames(QString)));
   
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
   
   // create advanced controls
   QGridLayout * adv_controls_layout = new QGridLayout;
   adv_controls_layout->setColumnMinimumWidth(0, 70);
   adv_controls_layout->setColumnMinimumWidth(1, 30);
   p_adv_group_box = new QGroupBox(tr("codebook settings"));
   p_adv_group_box->setLayout(adv_controls_layout);
   p_controlsWidgetLayout->addWidget(p_adv_group_box, 0);
   
   int init_value = 0;
   int min_range = 0;
   int max_range = 20;
   int pos = 0;

   QLabel * p_sep_color = new QLabel("color");
   adv_controls_layout->addWidget(p_sep_color,pos,0);
   pos++;
   
   QFont font = p_sep_color->font();
   font.setItalic(true);
   font.setUnderline(true);
   font.setWeight(QFont::Light);
   p_sep_color->setFont(font);
   
   init_value = 3;
   QLabel * adv_max_mod_1_text = new QLabel("modMax1");
   p_adv_max_mod_1_label = new QLabel();   
   p_adv_max_mod_1_label->setNum(init_value);
   p_adv_max_mod_1 = new QSlider(Qt::Horizontal);
   p_adv_max_mod_1->setMaximum(max_range);
   p_adv_max_mod_1->setMinimum(min_range);
   p_adv_max_mod_1->setSingleStep(1);
   p_adv_max_mod_1->setPageStep(5);
   p_adv_max_mod_1->setValue(init_value);
   p_adv_max_mod_1->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_max_mod_1_text,pos,0);
   adv_controls_layout->addWidget(p_adv_max_mod_1_label,pos,1);
   adv_controls_layout->addWidget(p_adv_max_mod_1,pos,2);
   connect(p_adv_max_mod_1, SIGNAL(valueChanged(int)), p_adv_max_mod_1_label, SLOT(setNum(int)));
   pos++;
   
   init_value = 1;
   QLabel * adv_max_mod_2_text = new QLabel("modMax2");
   p_adv_max_mod_2_label = new QLabel();   
   p_adv_max_mod_2_label->setNum(init_value);
   p_adv_max_mod_2 = new QSlider(Qt::Horizontal);
   p_adv_max_mod_2->setMaximum(max_range);
   p_adv_max_mod_2->setMinimum(min_range);
   p_adv_max_mod_2->setSingleStep(1);
   p_adv_max_mod_2->setPageStep(5);
   p_adv_max_mod_2->setValue(init_value);
   p_adv_max_mod_2->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_max_mod_2_text,pos,0);
   adv_controls_layout->addWidget(p_adv_max_mod_2_label,pos,1);
   adv_controls_layout->addWidget(p_adv_max_mod_2,pos,2);
   connect(p_adv_max_mod_2, SIGNAL(valueChanged(int)), p_adv_max_mod_2_label, SLOT(setNum(int)));
   pos++;
   
   init_value = 1;
   QLabel * adv_max_mod_3_text = new QLabel("modMax3");
   p_adv_max_mod_3_label = new QLabel();   
   p_adv_max_mod_3_label->setNum(init_value);
   p_adv_max_mod_3 = new QSlider(Qt::Horizontal);
   p_adv_max_mod_3->setMaximum(max_range);
   p_adv_max_mod_3->setMinimum(min_range);
   p_adv_max_mod_3->setSingleStep(1);
   p_adv_max_mod_3->setPageStep(5);
   p_adv_max_mod_3->setValue(init_value);
   p_adv_max_mod_3->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_max_mod_3_text,pos,0);
   adv_controls_layout->addWidget(p_adv_max_mod_3_label,pos,1);
   adv_controls_layout->addWidget(p_adv_max_mod_3,pos,2);
   connect(p_adv_max_mod_3, SIGNAL(valueChanged(int)), p_adv_max_mod_3_label, SLOT(setNum(int)));
   pos++;
   
   init_value = 10;
   QLabel * adv_min_mod_1_text = new QLabel("modMin1");
   p_adv_min_mod_1_label = new QLabel();   
   p_adv_min_mod_1_label->setNum(init_value);
   p_adv_min_mod_1 = new QSlider(Qt::Horizontal);
   p_adv_min_mod_1->setMaximum(max_range);
   p_adv_min_mod_1->setMinimum(min_range);
   p_adv_min_mod_1->setSingleStep(1);
   p_adv_min_mod_1->setPageStep(5);
   p_adv_min_mod_1->setValue(init_value);
   p_adv_min_mod_1->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_min_mod_1_text,pos,0);
   adv_controls_layout->addWidget(p_adv_min_mod_1_label,pos,1);
   adv_controls_layout->addWidget(p_adv_min_mod_1,pos,2);
   connect(p_adv_min_mod_1, SIGNAL(valueChanged(int)), p_adv_min_mod_1_label, SLOT(setNum(int)));
   pos++;
   
   init_value = 1;
   QLabel * adv_min_mod_2_text = new QLabel("modMin2");
   p_adv_min_mod_2_label = new QLabel();   
   p_adv_min_mod_2_label->setNum(init_value);
   p_adv_min_mod_2 = new QSlider(Qt::Horizontal);
   p_adv_min_mod_2->setMaximum(max_range);
   p_adv_min_mod_2->setMinimum(min_range);
   p_adv_min_mod_2->setSingleStep(1);
   p_adv_min_mod_2->setPageStep(5);
   p_adv_min_mod_2->setValue(init_value);
   p_adv_min_mod_2->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_min_mod_2_text,pos,0);
   adv_controls_layout->addWidget(p_adv_min_mod_2_label,pos,1);
   adv_controls_layout->addWidget(p_adv_min_mod_2,pos,2);
   connect(p_adv_min_mod_2, SIGNAL(valueChanged(int)), p_adv_min_mod_2_label, SLOT(setNum(int)));
   pos++;
   
   init_value = 1;
   QLabel * adv_min_mod_3_text = new QLabel("modMin3");
   p_adv_min_mod_3_label = new QLabel();   
   p_adv_min_mod_3_label->setNum(init_value);
   p_adv_min_mod_3 = new QSlider(Qt::Horizontal);
   p_adv_min_mod_3->setMaximum(max_range);
   p_adv_min_mod_3->setMinimum(min_range);
   p_adv_min_mod_3->setSingleStep(1);
   p_adv_min_mod_3->setPageStep(5);
   p_adv_min_mod_3->setValue(init_value);
   p_adv_min_mod_3->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_min_mod_3_text,pos,0);
   adv_controls_layout->addWidget(p_adv_min_mod_3_label,pos,1);
   adv_controls_layout->addWidget(p_adv_min_mod_3,pos,2);
   connect(p_adv_min_mod_3, SIGNAL(valueChanged(int)), p_adv_min_mod_3_label, SLOT(setNum(int)));
   pos++;


   QLabel * p_sep_depth = new QLabel("depth");
   p_sep_depth->setFont(font);
   adv_controls_layout->addWidget(p_sep_depth,pos,0);
   pos++;
   
   init_value = 1;
   QLabel * adv_depth_max_mod = new QLabel("modMax");
   p_adv_depth_max_mod_label = new QLabel();   
   p_adv_depth_max_mod_label->setNum(init_value);
   p_adv_depth_max_mod = new QSlider(Qt::Horizontal);
   p_adv_depth_max_mod->setMaximum(max_range);
   p_adv_depth_max_mod->setMinimum(min_range);
   p_adv_depth_max_mod->setSingleStep(1);
   p_adv_depth_max_mod->setPageStep(5);
   p_adv_depth_max_mod->setValue(init_value);
   p_adv_depth_max_mod->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_depth_max_mod,pos,0);
   adv_controls_layout->addWidget(p_adv_depth_max_mod_label,pos,1);
   adv_controls_layout->addWidget(p_adv_depth_max_mod,pos,2);
   connect(p_adv_depth_max_mod, SIGNAL(valueChanged(int)), p_adv_depth_max_mod_label, SLOT(setNum(int)));
   pos++;
   
   init_value = 1;
   QLabel * adv_depth_min_mod = new QLabel("modMin");
   p_adv_depth_min_mod_label = new QLabel();   
   p_adv_depth_min_mod_label->setNum(init_value);
   p_adv_depth_min_mod = new QSlider(Qt::Horizontal);
   p_adv_depth_min_mod->setMaximum(max_range);
   p_adv_depth_min_mod->setMinimum(min_range);
   p_adv_depth_min_mod->setSingleStep(1);
   p_adv_depth_min_mod->setPageStep(5);
   p_adv_depth_min_mod->setValue(init_value);
   p_adv_depth_min_mod->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(adv_depth_min_mod,pos,0);
   adv_controls_layout->addWidget(p_adv_depth_min_mod_label,pos,1);
   adv_controls_layout->addWidget(p_adv_depth_min_mod,pos,2);
   connect(p_adv_depth_min_mod, SIGNAL(valueChanged(int)), p_adv_depth_min_mod_label, SLOT(setNum(int)));
   pos++;
      
      
   // create update rate and clear rate
   init_value = 1000;
   QLabel * p_adv_repeat_update_text = new QLabel("update");
   QIntValidator * v_update = new QIntValidator(0, 4000);
   p_adv_repeat_update_label = new QLabel();   
   p_adv_repeat_update_label->setNum(init_value);
   p_adv_repeat_update = new QLineEdit();
   p_adv_repeat_update->setAlignment(Qt::AlignHCenter);
   p_adv_repeat_update->setValidator(v_update);
   p_adv_repeat_update->setText(QString("%1").arg(init_value));
   adv_controls_layout->addWidget(p_adv_repeat_update_text,pos,0);
   adv_controls_layout->addWidget(p_adv_repeat_update_label,pos,1);
   adv_controls_layout->addWidget(p_adv_repeat_update,pos,2);
   connect(p_adv_repeat_update, SIGNAL(textEdited(QString)), p_adv_repeat_update_label, SLOT(setText(QString)));
   connect(p_adv_repeat_update, SIGNAL(textEdited(QString)), this, SLOT(slotUpdateRateChanged(QString)));
   pos++;
   
   init_value = 1000;
   QLabel * p_adv_repeat_clear_text = new QLabel("clear");
   QIntValidator * v_clear = new QIntValidator(0, 4000);
   p_adv_repeat_clear_label = new QLabel();   
   p_adv_repeat_clear_label->setNum(init_value);
   p_adv_repeat_clear = new QLineEdit();
   p_adv_repeat_clear->setAlignment(Qt::AlignHCenter);
   p_adv_repeat_clear->setValidator(v_clear);
   p_adv_repeat_clear->setText(QString("%1").arg(init_value));
   adv_controls_layout->addWidget(p_adv_repeat_clear_text,pos,0);
   adv_controls_layout->addWidget(p_adv_repeat_clear_label,pos,1);
   adv_controls_layout->addWidget(p_adv_repeat_clear,pos,2);
   connect(p_adv_repeat_clear, SIGNAL(textEdited(QString)), p_adv_repeat_clear_label, SLOT(setText(QString)));
   connect(p_adv_repeat_clear, SIGNAL(textEdited(QString)), this, SLOT(slotClearRateChanged(QString)));
   pos++;
   
   
   // perimeter scaling
   QLabel * p_sep_peri = new QLabel("perimeter scales");
   p_sep_peri->setFont(font);
   adv_controls_layout->addWidget(p_sep_peri,pos,0);
   pos++;
   
   init_value = 7;
   QLabel * p_peri_color_text = new QLabel("color");
   QIntValidator * v_peri_color = new QIntValidator(10, 200);
   p_adv_peri_scale_color_label = new QLabel();   
   p_adv_peri_scale_color_label->setNum(init_value);
   p_adv_peri_scale_color = new QLineEdit();
   p_adv_peri_scale_color->setAlignment(Qt::AlignHCenter);
   p_adv_peri_scale_color->setValidator(v_peri_color);
   p_adv_peri_scale_color->setText(QString("%1").arg(init_value));
   adv_controls_layout->addWidget(p_peri_color_text,pos,0);
   adv_controls_layout->addWidget(p_adv_peri_scale_color_label,pos,1);
   adv_controls_layout->addWidget(p_adv_peri_scale_color,pos,2);
   connect(p_adv_peri_scale_color, SIGNAL(textEdited(QString)), p_adv_peri_scale_color_label, SLOT(setText(QString)));
   connect(p_adv_peri_scale_color, SIGNAL(textEdited(QString)), this, SLOT(slotPeriScaleColor(QString)));
   pos++;
   
   init_value = 7;
   QLabel * p_peri_depth_text = new QLabel("depth");
   QIntValidator * v_peri_depth = new QIntValidator(10, 200);
   p_adv_peri_scale_color_depth_label = new QLabel();   
   p_adv_peri_scale_color_depth_label->setNum(init_value);
   p_adv_peri_scale_color_depth = new QLineEdit();
   p_adv_peri_scale_color_depth->setAlignment(Qt::AlignHCenter);
   p_adv_peri_scale_color_depth->setValidator(v_peri_depth);
   p_adv_peri_scale_color_depth->setText(QString("%1").arg(init_value));
   adv_controls_layout->addWidget(p_peri_depth_text,pos,0);
   adv_controls_layout->addWidget(p_adv_peri_scale_color_depth_label,pos,1);
   adv_controls_layout->addWidget(p_adv_peri_scale_color_depth,pos,2);
   connect(p_adv_peri_scale_color_depth, SIGNAL(textEdited(QString)), p_adv_peri_scale_color_depth_label, SLOT(setText(QString)));
   connect(p_adv_peri_scale_color_depth, SIGNAL(textEdited(QString)), this, SLOT(slotPeriScaleDepth(QString)));
   pos++;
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
// SLOT: emits the signal, that there is a
// new codebook elements update rate
// ===========================================
void DFApplicationWindow::slotUpdateRateChanged(QString updateRate) {
   emit fireUpdateRateChanged(updateRate.toInt());
}


// ===========================================
// SLOT: emits the signal, that there is a
// new codebook elements clear state entries rate
// ===========================================
void DFApplicationWindow::slotClearRateChanged(QString clearRate) {
   emit fireClearRateChanged(clearRate.toInt());
}


// ===========================================
// SLOT: emits the signal, that there is a
// new perimeter scale color
// ===========================================
void DFApplicationWindow::slotPeriScaleColor(QString scale) {
   emit fireUpdatePeriScaleColor(scale.toInt());
}


// ===========================================
// SLOT: emits the signal, that there is a
// new perimeter scale depth
// ===========================================
void DFApplicationWindow::slotPeriScaleDepth(QString scale) {
   emit fireUpdatePeriScaleDepth(scale.toInt());
}


// ===========================================
// SLOT: emits the signal, that there is a
// new start frames value
// ===========================================
void DFApplicationWindow::slotUpdateStartFrames(QString value) {
   emit fireUpdateStartFrames(value.toInt());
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
