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

    const QPointF ev_pos = ev->position();

    mclick_x = ev_pos.x();
    mclick_y = ev_pos.y();
}

void PxDragger::mouseMoveEvent(QMouseEvent *ev)
{
    QWidget::mouseMoveEvent(ev);

    if (mclick_x <= 0) return;
    if (ev->buttons() != Qt::LeftButton) return;

    const QPointF ev_glo = ev->globalPosition();

    int new_x = ev_glo.x() - mclick_x;
    int new_y = ev_glo.y() - mclick_y;

    move(new_x, new_y);
}

void PxDragger::mouseReleaseEvent(QMouseEvent *ev)
{
    QWidget::mouseReleaseEvent(ev);

	mclick_x = -1;
	mclick_y = -1;

	callRelease();
}
