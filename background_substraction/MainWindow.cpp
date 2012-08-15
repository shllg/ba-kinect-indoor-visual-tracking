#include "MainWindow.h"

#include <QString>
#include <QFont>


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
   
   // create radios
   p_radio_color_both = new QRadioButton("color both", misc_control_box);
   //p_radio_color_both->toggle();
   misc_control_layout->addWidget(p_radio_color_both, 0);
   p_radio_sw_both = new QRadioButton("depth both", misc_control_box);
   misc_control_layout->addWidget(p_radio_sw_both, 0);
   p_radio_simple = new QRadioButton("simple color/bw", misc_control_box);
   misc_control_layout->addWidget(p_radio_simple, 0);
   p_radio_advanced = new QRadioButton("advanced color/bw", misc_control_box);
   misc_control_layout->addWidget(p_radio_advanced, 0);
   p_radio_advanced->toggle(); // TODO: REMOVE THIS
   
   
   // create advanced controls
   QGridLayout * adv_controls_layout = new QGridLayout;
   adv_controls_layout->setColumnMinimumWidth(0, 70);
   adv_controls_layout->setColumnMinimumWidth(1, 30);
   p_adv_group_box = new QGroupBox(tr("advanced differencing"));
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


   QLabel * p_sep_general = new QLabel("update and clear");
   p_sep_general->setFont(font);
   adv_controls_layout->addWidget(p_sep_general,pos,0);
   pos++;
   
   
   
   init_value = 1000;
   QLabel * p_adv_repeat_update_text = new QLabel("update");
   p_adv_repeat_update_label = new QLabel();   
   p_adv_repeat_update_label->setNum(init_value);
   p_adv_repeat_update = new QSlider(Qt::Horizontal);
   p_adv_repeat_update->setMaximum(4000);
   p_adv_repeat_update->setMinimum(0);
   p_adv_repeat_update->setSingleStep(10);
   p_adv_repeat_update->setPageStep(100);
   p_adv_repeat_update->setValue(init_value);
   p_adv_repeat_update->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(p_adv_repeat_update_text,pos,0);
   adv_controls_layout->addWidget(p_adv_repeat_update_label,pos,1);
   adv_controls_layout->addWidget(p_adv_repeat_update,pos,2);
   connect(p_adv_repeat_update, SIGNAL(valueChanged(int)), p_adv_repeat_update_label, SLOT(setNum(int)));
   pos++;
   
   init_value = 1000;
   QLabel * p_adv_repeat_clear_text = new QLabel("clear");
   p_adv_repeat_clear_label = new QLabel();   
   p_adv_repeat_clear_label->setNum(init_value);
   p_adv_repeat_clear = new QSlider(Qt::Horizontal);
   p_adv_repeat_clear->setMaximum(4000);
   p_adv_repeat_clear->setMinimum(0);
   p_adv_repeat_clear->setSingleStep(10);
   p_adv_repeat_clear->setPageStep(100);
   p_adv_repeat_clear->setValue(init_value);
   p_adv_repeat_clear->setTickPosition(QSlider::NoTicks);
   adv_controls_layout->addWidget(p_adv_repeat_clear_text,pos,0);
   adv_controls_layout->addWidget(p_adv_repeat_clear_label,pos,1);
   adv_controls_layout->addWidget(p_adv_repeat_clear,pos,2);
   connect(p_adv_repeat_clear, SIGNAL(valueChanged(int)), p_adv_repeat_clear_label, SLOT(setNum(int)));
   pos++;
   
   // create connected components controls
   QGridLayout * p_con_group_box_layout = new QGridLayout;
   p_con_group_box_layout->setColumnMinimumWidth(0, 70);
   p_con_group_box_layout->setColumnMinimumWidth(1, 30);
   p_con_group_box = new QGroupBox(tr("connected components"));
   p_con_group_box->setLayout(p_con_group_box_layout);
   p_controlsWidgetLayout->addWidget(p_con_group_box, 0);
   
   init_value = 10;
   min_range = 10;
   max_range = 2000;
   pos = 0;
   
   init_value = 70;
   QLabel * p_con_perim_label_text = new QLabel("perimeter size");
   p_con_perim_label = new QLabel();   
   p_con_perim_label->setNum(init_value);
   p_con_perim = new QSlider(Qt::Horizontal);
   p_con_perim->setMaximum(max_range);
   p_con_perim->setMinimum(min_range);
   p_con_perim->setSingleStep(1);
   p_con_perim->setPageStep(5);
   p_con_perim->setValue(init_value);
   p_con_perim->setTickPosition(QSlider::NoTicks);
   p_con_group_box_layout->addWidget(p_con_perim_label_text,pos,0);
   p_con_group_box_layout->addWidget(p_con_perim_label,pos,1);
   p_con_group_box_layout->addWidget(p_con_perim,pos,2);
   connect(p_con_perim, SIGNAL(valueChanged(int)), p_con_perim_label, SLOT(setNum(int)));
   pos++;
   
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