#include "gtransform.h"
#include <QPixmap>
#include <QSizePolicy>
#include <Qpainter>
#include <QFileDialog>

GTransform::GTransform(QWidget *parent)
    : QWidget(parent)
{
    mainLayout = new QHBoxLayout(this);
    leftLayout = new QVBoxLayout(this);
    mirrorGroup= new QGroupBox(tr("鏡射"),this);
    groupLayout= new QVBoxLayout(mirrorGroup);

    hCheckBox = new QCheckBox(tr("水平"), mirrorGroup);
    vCheckBox = new QCheckBox(tr("垂直"),mirrorGroup);
    mirrorButton = new QPushButton(tr("執行"), mirrorGroup);
    hCheckBox->setGeometry(QRect(13,24,87,19));
    vCheckBox->setGeometry(13,54,87,19);
    mirrorButton->setGeometry(13,80,93,28);
    groupLayout->addWidget(hCheckBox);
    groupLayout->addWidget(vCheckBox);
    groupLayout->addWidget(mirrorButton);
    leftLayout->addWidget(mirrorGroup);
    rotateDial = new QDial(this);
    saveButton = new QPushButton(tr("存檔"),this); //Excercise!

    vSpacer = new QSpacerItem(20, 58, QSizePolicy::Minimum,
                                      QSizePolicy::Expanding);
    leftLayout->addWidget(rotateDial);
    leftLayout->addWidget(saveButton);
    leftLayout->addItem(vSpacer);
    mainLayout->addLayout(leftLayout);
    inWin  = new QLabel(this);
    inWin->setScaledContents(true);
    inWin->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    QPixmap  *initPixmap = new QPixmap(300,200);
    initPixmap->fill(QColor(255,255,255));
    //-------------------------------------------------
    QPainter *paint = new QPainter(initPixmap);
    paint->setPen(*(new QColor(0,0,0)));
    paint->begin(initPixmap);
    paint->drawRect(15,15,60,40);
    paint->end();
    if (srcImg.isNull())
    {
        srcImg = initPixmap->toImage();

    }
    //---------------------------------------------
    inWin->setPixmap(*initPixmap);
    mainLayout->addWidget(inWin);
    connect(mirrorButton,SIGNAL(clicked()),this, SLOT(mirroredImage()));
    connect(rotateDial,SIGNAL(valueChanged(int)),this, SLOT(rotatedImage()));
    connect(saveButton, SIGNAL(clicked()),this, SLOT(saveDstImage()));

}

GTransform::~GTransform() {}

void GTransform:: mirroredImage()
{

    bool H, V;
    if (srcImg.isNull())
        return;

    H = hCheckBox->isChecked();
    V = vCheckBox->isChecked();
    dstImg = srcImg.mirrored(H,V);
    inWin->setPixmap(QPixmap::fromImage(dstImg));
    srcImg = dstImg;
}
void GTransform::rotatedImage()
{
    QTransform  tran;
    int         angle;
    if (srcImg.isNull())
        return;

    angle = rotateDial->value();
    tran.rotate(angle);
    dstImg=srcImg.transformed(tran);
    inWin->setPixmap(QPixmap::fromImage(dstImg));

}
void GTransform::saveDstImage()
{
    QString filename;
    filename = QFileDialog::getSaveFileName(this,"儲存影像",".");
    if (!filename.isNull())
        dstImg.save(filename,"PNG");
}
