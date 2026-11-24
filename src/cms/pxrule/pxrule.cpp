#include <QRegion>
#include <QPalette>
#include <QScreen>
#include <QApplication>
#include "pxrule.h"

PxRule::PxRule(bool isVert, double opacity):
	QWidget(
		nullptr,
		Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::WindowDoesNotAcceptFocus
	)
{
	QPalette pl = palette();
	pl.setColor(backgroundRole(), BG_DARK);
	setPalette(pl);
	setAutoFillBackground(true);

	setWindowOpacity(opacity);

    QScreen *screen = this->screen();

	if (isVert) {
		resize(1, screen->availableSize().height());
		setMaximumSize(1, height());
		return;
	}

	resize(screen->availableSize().width(), 1);
	setMaximumSize(width(), 1);
}

void PxRule::recolor() {
	QPalette pal = palette();
	QColor cb = pal.color(backgroundRole());

	if (cb == BG_DARK) pal.setColor(backgroundRole(), BG_LIGHT);
	else pal.setColor(backgroundRole(), BG_DARK);

	setPalette(pal);
}
