#include <QScreen>
#include <QVBoxLayout>
#include <QLabel>
#include "pxsize.h"

PxSize::PxSize(QWidget* parent): PxDragger(parent)
{
	posMe();
}

void PxSize::posMe()
{
    QRect rec = screen()->geometry();

    setGeometry((rec.width()/2 - 35), 20, 50, 50);
	setCursor(Qt::ClosedHandCursor);

	QPalette pal = palette();
	pal.setColor(foregroundRole(), QColor("#ffffff"));
	pal.setColor(backgroundRole(), QColor("#575757"));
	setPalette(pal);

	gui();
	show();
}

void PxSize::gui()
{
	lbl = new QLabel("1111", this);
	lbl->setAlignment(Qt::AlignCenter);
	QFont ff = lbl->font();
	ff.setPointSize(10);
	lbl->setFont(ff);
	QBoxLayout* box = new QBoxLayout(QBoxLayout::LeftToRight);
	box->addWidget(lbl);
	setLayout(box);
}

void PxSize::setInfoSize(int w_in, int h_in, int bas_in) {
	lbl->setText(QString::number(bas_in));
	setToolTip(QString::number(w_in) + "x" + QString::number(h_in));
}

void PxSize::callRelease()
{
	parentWidget()->activateWindow();
}
