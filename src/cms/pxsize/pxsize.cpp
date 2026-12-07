#include <QScreen>
#include <QVBoxLayout>
#include "pxsize.h"

PxSize::PxSize(QWidget *parent): PxDragger(parent)
{
    QRect rec = screen()->geometry();

    setGeometry((rec.width()/2 - 500), 20, 50, 50);
	setCursor(Qt::ClosedHandCursor);

	QPalette pal;
	pal.setColor(foregroundRole(), QColor("#ffffff"));
	pal.setColor(backgroundRole(), QColor("#2255ff"));
	setPalette(pal);

	lbl = new QLabel("1111", this);
	lbl->setAlignment(Qt::AlignCenter);

    QFont ff;
    ff.setFamilies({"Roboto Mono", "Consolas"});
    ff.setStyleHint(QFont::Monospace);
	ff.setPointSize(12);
	lbl->setFont(ff);

	QBoxLayout *box = new QBoxLayout(QBoxLayout::LeftToRight);
	box->addWidget(lbl);
	setLayout(box);

	show();
}

void PxSize::setInfoSize(int w_in, int h_in, int bas_in) {
	lbl->setText(QString::number(bas_in));
	setToolTip(QString::number(w_in) + "x" + QString::number(h_in));
}

void PxSize::callRelease()
{
	parentWidget()->activateWindow();
}
