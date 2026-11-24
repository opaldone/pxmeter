#include <QMouseEvent>
#include "pxdragger.h"

PxDragger::PxDragger(QWidget* parent):
	QWidget(
		parent,
		Qt::FramelessWindowHint | Qt::Window |
		Qt::NoDropShadowWindowHint | Qt::WindowStaysOnTopHint
	)
{}

PxDragger::~PxDragger() {}

void PxDragger::callRelease() {}

void PxDragger::mousePressEvent(QMouseEvent* event)
{
	if (event->button() != Qt::LeftButton) return;

    const QPointF pos = event->position();
    mclick_x = pos.x();
    mclick_y = pos.y();
}

void PxDragger::mouseMoveEvent(QMouseEvent* event)
{
	if (mclick_x > 0 && (event->buttons() & Qt::LeftButton)) {
        const QPointF pos = event->globalPosition();
        move(pos.x() - mclick_x, pos.y() - mclick_y);
		return;
	}
}

void PxDragger::mouseReleaseEvent(QMouseEvent*)
{
	mclick_x = -1;
	mclick_y = -1;
	callRelease();
}
