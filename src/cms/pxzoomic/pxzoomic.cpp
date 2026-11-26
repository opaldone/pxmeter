#include "pxzoomic.h"
#include <QPainter>
#include <QString>

PxZoomic::PxZoomic(QWidget *parent) : QWidget(parent) {}

void PxZoomic::paintEvent(QPaintEvent *ev) {
    QWidget::paintEvent(ev);

	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing, false);
	p.scale(3, 3);
	p.drawPixmap(0, 0, pix);
}

void PxZoomic::show_desk(QPoint pnt, qreal x_off, qreal y_off, QScreen *scre) {
	int w = width();
	int h = height();
	int x_in = static_cast<int>(pnt.x() - w * x_off);
	int y_in = static_cast<int>(pnt.y() - h * y_off);

	pix = scre->grabWindow(0, x_in, y_in, w, h);

	update();
}
