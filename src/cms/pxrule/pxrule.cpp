#include <QRegion>
#include <QPalette>
#include <QScreen>
#include <QApplication>
#include "pxrule.h"

PxRule::PxRule(bool is_vert_in, double opacity):
	QWidget(
		nullptr,
		Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::WindowDoesNotAcceptFocus
	)
{
    is_vert = is_vert_in;
	QPalette pl = palette();
	pl.setColor(backgroundRole(), BG_LINE);
	setPalette(pl);
	setAutoFillBackground(true);
	setWindowOpacity(opacity);
}

void PxRule::resa() {
    QScreen *scre = screen();

	if (is_vert) {
		resize(1, scre->availableSize().height());
		setMaximumSize(1, height());
		return;
	}

	resize(scre->availableSize().width(), 1);
	setMaximumSize(width(), 1);
}
