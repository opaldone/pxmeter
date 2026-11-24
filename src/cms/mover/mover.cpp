#include <QWidget>
#include <QScreen>
#include <QInputDialog>
#include <qcoreapplication.h>
#include <qguiapplication.h>
#include <qminmax.h>
#include "mover.h"

Mover::Mover(QWidget* widget)
{
	wid = widget;
}

void Mover::doImg()
{
    QScreen *scre = QGuiApplication::primaryScreen();

	if (scre) {
		QPixmap pix = scre->grabWindow(0);
		img_desk = pix.toImage();
	}
}

QRgb Mover::getPx(int x_in, int y_in)
{
	return img_desk.pixel(x_in, y_in);
}

int Mover::doMoveX(int x_in, int y_in, int st, bool do_screen)
{
	if (do_screen) {
        doImg();
    }

	int ret_val = x_in;
    int iwi = img_desk.width() - 1;

	QRgb pix_prev = getPx(ret_val, y_in);
	QRgb pix_next = pix_prev;

	while (pix_prev == pix_next) {
		ret_val = ret_val + st;

        if (ret_val < 0) {
            ret_val = 0;
            break;
        }

        if (ret_val >= iwi) {
            ret_val = iwi;
            break;
        }

		pix_next = getPx(ret_val, y_in);
	}

	return ret_val;
}

int Mover::doMoveY(int x_in, int y_in, int st, bool do_screen)
{
	if (do_screen) {
        doImg();
    }

	int ret_val = y_in;
    int ihi = img_desk.height() - 1;

	QRgb pix_prev = getPx(x_in, ret_val);
	QRgb pix_next = pix_prev;

	while (pix_prev == pix_next) {
		ret_val = ret_val + st;

        if (ret_val <= 0) {
            ret_val = 0;
            break;
        }

        if (ret_val >= ihi) {
            ret_val = ihi;
            break;
        }

		pix_next = getPx(x_in, ret_val);
	}

	return ret_val;
}

QPoint Mover::getTopPoint()
{
    QPoint po = wid->pos();

    int px = po.x();
    int py = po.y();

    return QPoint(px, py - 1);
}

QPoint Mover::getLeftPoint()
{
    QPoint po = getTopPoint();
    return QPoint(po.x() - 1, po.y() + 1);
}

QPoint Mover::getRightPoint()
{
    QPoint po = wid->pos();

    int px = po.x();
    int py = po.y();
    int w = wid->width();

    return QPoint(px + w, py);
}

QPoint Mover::getBottomPoint()
{
    QPoint po = wid->pos();
    int px = po.x();
    int py = po.y();
    int h = wid->height();

    return QPoint(px, py + h);
}

QPoint Mover::getRBottomPoint()
{
    QPoint po = wid->pos();
    int px = po.x();
    int py = po.y();
    int h = wid->height();
    int w = wid->width();

    return QPoint((px + w - 1), py + h);
}

void Mover::moveUp(int st)
{
	wid->move(wid->x(), wid->y() - st);
}

void Mover::moveDown(int st)
{
	wid->move(wid->x(), wid->y() + st);
}

void Mover::moveLeft(int st) {
	wid->move(wid->x() - st, wid->y());
}

void Mover::moveRight(int st)
{
	wid->move(wid->x() + st, wid->y());
}

void Mover::resizeRight(int st)
{
	wid->resize(wid->width() + st, wid->height());
}

void Mover::uResizeRight(int st)
{
	int neww = wid->width() - st;
	if (neww < MIN_SIZE) neww = MIN_SIZE;
	wid->resize(neww, wid->height());
}

void Mover::resizeUp()
{
	moveUp();
	wid->resize(wid->width(), wid->height() + 1);
}

void Mover::uResizeUp()
{
	moveDown();
	wid->resize(wid->width(), wid->height() - 1);
}

void Mover::resizeDown(int st)
{
	wid->resize(wid->width(), wid->height() + st);
}

void Mover::uResizeDown(int st)
{
	int newh = wid->height() - st;
	if (newh < MIN_SIZE) newh = MIN_SIZE;
	wid->resize(wid->width(), newh);
}

void Mover::findUp()
{
	QPoint pnt_start = getTopPoint();
	int new_y = doMoveY(pnt_start.x(), pnt_start.y(), -1, true);

    qreal px = pnt_start.x();
    qreal py = new_y + 1;

	wid->move(px, py);
}

void Mover::findLeft()
{
	QPoint pnt_start = getLeftPoint();
	int new_x = doMoveX(pnt_start.x(), pnt_start.y(), -1, true);

    qreal px = new_x + 1;
    qreal py = pnt_start.y();

    wid->move(px, py);
}

void Mover::stretchRight()
{
	QPoint pnt_start = getRightPoint();
	int new_x = doMoveX(pnt_start.x(), pnt_start.y(), 1, true);
	wid->resize(wid->width() + (new_x - pnt_start.x()), wid->height());
}

void Mover::stretchDown()
{
	QPoint pnt_start = getBottomPoint();
	int new_y = doMoveY(pnt_start.x(), pnt_start.y(), 1, true);
	wid->resize(wid->width(), wid->height() + (new_y - pnt_start.y()));
}

void Mover::quickVert() {
	QPoint pnt_start_top = getTopPoint();
	QPoint pnt_start_bottom = getBottomPoint();

	int new_yt = doMoveY(pnt_start_top.x(), pnt_start_top.y(), -1, true);
	int new_yb = doMoveY(pnt_start_bottom.x(), pnt_start_bottom.y(), 1, false);

	wid->move(pnt_start_top.x(), new_yt + 1);
	wid->resize(wid->width(), new_yb-new_yt - 1);
}

void Mover::quickHor() {
	QPoint pnt_start_left = getLeftPoint();
	QPoint pnt_start_right = getRightPoint();

	int new_xl = doMoveX(pnt_start_left.x(), pnt_start_left.y(), -1, true);
	int new_xr = doMoveX(pnt_start_right.x(), pnt_start_right.y(), 1, false);

	wid->move(new_xl + 1, pnt_start_left.y());
	wid->resize(new_xr-new_xl - 1, wid->height());
}

void Mover::quickMin() {
	int w = wid->width();
	int h = wid->height();
	if (h == 3 && w > 3) w = 3;
	else if (h > 3) h = 3;
	else if (h == 3 && w == 3) {
		w = 10;
		h = 10;
	}
	wid->resize(w, h);
}

void Mover::setBig() {
	wid->resize(50, 50);
	wid->activateWindow();
}

void Mover::moveToCursor()
{
    wid->resize(10, 10);
	wid->move(wid->cursor().pos().x(), wid->cursor().pos().y());
}

void Mover::setSizeDlg(bool isVert)
{
	bool ok;
	QString* title = new QString("New Width");
	int val = wid->width();
	if (isVert) {
		title = new QString("New Height");
		val = wid->height();
	}

	int i = QInputDialog::getInt(wid, *title,
		"", val, 3, 3000, 10, &ok, Qt::WindowStaysOnTopHint
	);
	if (!ok) return;

	if (isVert) {
		wid->resize(wid->width(), i);
		return;
	}

	wid->resize(i, wid->height());
}

void Mover::debugImg()
{
	doImg();

	QPoint pp = getTopPoint();
	img_desk.setPixel(pp.x(), pp.y(), qRgb(0xFF, 0xFF, 0x00));

	pp = getLeftPoint();
	img_desk.setPixel(pp.x(), pp.y(), qRgb(0x00, 0x00, 0xFF));

	pp = getRightPoint();
    img_desk.setPixel(pp.x(), pp.y(), qRgb(0xFF, 0x00, 0x00));

	pp = getBottomPoint();
	img_desk.setPixel(pp.x(), pp.y(), qRgb(0x00, 0xFF, 0x00));

	pp = getRBottomPoint();
    img_desk.setPixel(pp.x(), pp.y(), qRgb(0xFF, 0x00, 0xFF));

	QString format ="png";
	img_desk.save("/mnt/terik/a_my/admigo_project/pxmeter/img/screens/scr.png", format.toLatin1().constData());
}
