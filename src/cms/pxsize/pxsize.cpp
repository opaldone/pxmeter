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

	QRect me = geometry();
	move((rec.width()/2 - me.width()/2), 0);
	QPalette pal = palette();
	pal.setColor(foregroundRole(), QColor("#ffffff"));
	pal.setColor(backgroundRole(), QColor("#2C5DE5"));
	setPalette(pal);
	setCursor(Qt::SizeAllCursor);

	gui();
	show();
    setFixedSize(70, 50);
}

void PxSize::gui()
{
	lbl = new QLabel("1111", this);
	lbl->setAlignment(Qt::AlignCenter);
	QFont ff = lbl->font();
	ff.setPointSize(12);
	lbl->setFont(ff);
	QBoxLayout* box = new QBoxLayout(QBoxLayout::LeftToRight);
	box->setContentsMargins(7, 7, 7, 7);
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
