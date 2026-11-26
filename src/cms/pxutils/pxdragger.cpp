#include "pxdragger.h"

PxDragger::PxDragger(QWidget *parent):
	QWidget(
		parent,
		Qt::FramelessWindowHint | Qt::Window |
		Qt::NoDropShadowWindowHint | Qt::WindowStaysOnTopHint
	)
{}

PxDragger::~PxDragger() {}

void PxDragger::callRelease() {}

void PxDragger::mousePressEvent(QMouseEvent *ev)
{
    QWidget::mousePressEvent(ev);

	if (ev->button() != Qt::LeftButton) return;

    const QPointF pos = ev->position();
    mclick_x = pos.x();
    mclick_y = pos.y();
}

void PxDragger::mouseMoveEvent(QMouseEvent *ev)
{
    QWidget::mouseMoveEvent(ev);

	if (mclick_x > 0 && (ev->buttons() == Qt::LeftButton)) {
        const QPointF pos = ev->globalPosition();
        move(pos.x() - mclick_x, pos.y() - mclick_y);
		return;
	}
}

void PxDragger::mouseReleaseEvent(QMouseEvent *ev)
{
    QWidget::mouseReleaseEvent(ev);

	mclick_x = -1;
	mclick_y = -1;
	callRelease();
}
