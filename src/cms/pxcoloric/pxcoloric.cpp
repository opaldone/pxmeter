#include <QScreen>
#include <QApplication>
#include "pxcoloric.h"

PxColoric::PxColoric(QWidget *parent): QLabel(parent)
{
	setCursor(Qt::PointingHandCursor);
	setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
	setText("#ffffff");
    setAlignment(Qt::AlignCenter);
    QFont ff;
    ff.setFamilies({"Roboto Mono", "Consolas"});
    ff.setStyleHint(QFont::Monospace);
	ff.setPointSize(12);
	setFont(ff);

	QPalette pal;
	pal.setColor(QPalette::Window, QColor(255, 255, 255));
	setPalette(pal);
	setAutoFillBackground(true);
}

void PxColoric::update_lbl(QPixmap *pix) {
	QImage img = pix->toImage();
	QRgb px = img.pixel(0, 0);
	img.invertPixels();
	QRgb ipx = img.pixel(0, 0);
	QPalette pal;
	pal.setColor(QPalette::Window, px);
	pal.setColor(QPalette::WindowText, ipx);
	setPalette(pal);
	setText(QColor(px).name());
}

void PxColoric::show_px(QPoint pnt, QScreen *scre) {
    QRect geo = scre->geometry();

    int px = pnt.x() - geo.x();
    int py = pnt.y() - geo.x();

	QPixmap pix = scre->grabWindow(0, px, py, 1, 1);

	update_lbl(&pix);
}
