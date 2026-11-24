#include <QSlider>
#include <QLabel>
#include <QHBoxLayout>
#include "pxopacity.h"

PxOpacity::PxOpacity(QWidget* parent): PxDragger(parent)
{
	posMe();
}

void PxOpacity::posMe()
{
	int he = MY_SIZE/2;
	int wi = MY_SIZE;
	QPoint cp = cursor().pos();
	setGeometry(cp.x(), cp.y(), he, wi);
    setCursor(Qt::ClosedHandCursor);
	gui();
}

void PxOpacity::gui()
{
	slider = new QSlider(Qt::Vertical, this);
	slider->setRange(0, 100);
	slider->setPageStep(10);
	label = new QLabel("", this);

	initSlider();

	QObject::connect(
		slider,
		SIGNAL(valueChanged(int)),
		SLOT(changeValue(int))
	);

	QHBoxLayout* lay = new QHBoxLayout();
	lay->addWidget(slider);
	lay->addWidget(label);
	setLayout(lay);
	show();
}

void PxOpacity::initSlider()
{
	double co = parentWidget()->windowOpacity();
	int op = qRound(co * 100);
	slider->setValue(op);
	label->setNum(co);
}

void PxOpacity::changeValue(int val)
{
	double ov = val / 100.00;
	label->setNum(ov);
	parentWidget()->setWindowOpacity(ov);
	parentWidget()->activateWindow();
}

void PxOpacity::callRelease()
{
	parentWidget()->activateWindow();
}
