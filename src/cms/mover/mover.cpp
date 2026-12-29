#include <QWidget>
#include <QScreen>
#include <QInputDialog>
#include "mover.h"

Mover::Mover(QWidget *widget)
{
	wid = widget;
}

void Mover::doImg()
{
    QScreen *scre = wid->screen();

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

void Mover::moveHor(int st) {
    int new_x = wid->x() + st;
	wid->move(new_x, wid->y());
}

void Mover::moveVer(int st)
{
    int new_y = wid->y() + st;
	wid->move(wid->x(), new_y);
}

void Mover::resizeHor(int st)
{
	int neww = wid->width() + st;
	if (neww < MIN_SIZE) neww = MIN_SIZE;
	wid->resize(neww, wid->height());
}

void Mover::resizeVer(int st)
{
	int newh = wid->height() + st;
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

    wid->setGeometry(pnt_start_top.x(), new_yt + 1, wid->width(), new_yb-new_yt - 1);
}

void Mover::quickHor() {
	QPoint pnt_start_left = getLeftPoint();
	QPoint pnt_start_right = getRightPoint();

	int new_xl = doMoveX(pnt_start_left.x(), pnt_start_left.y(), -1, true);
	int new_xr = doMoveX(pnt_start_right.x(), pnt_start_right.y(), 1, false);

    wid->setGeometry(new_xl + 1, pnt_start_left.y(), new_xr-new_xl - 1, wid->height());
}

void Mover::moveToCursor()
{
    QPoint cpo = wid->cursor().pos();
    wid->setGeometry(cpo.x(), cpo.y(), 10, 10);
}

void Mover::toggleSmallSize() {
	int w = wid->width();
	int h = wid->height();
	if (h == 10 && w == 10) {
        w = 3;
        h = 3;
        wid->resize(w, h);
        return;
    }
    if (h == 3 && w == 3) {
        w = 1;
        h = 1;
        wid->resize(w, h);
        return;
    }

	wid->resize(10, 10);
}

void Mover::resetSize() {
	wid->resize(50, 50);
}

void Mover::sizeDlg(bool isVert)
{
    QInputDialog *dlg = new QInputDialog(wid);
    dlg->setStyleSheet(
        "QDialogButtonBox{dialogbuttonbox-buttons-have-icons:0}"
        "QInputDialog,QLabel,QSpinBox,QLineEdit,QPushButton{font-family:'Roboto Mono','monosapce';font-size:14px;line-height:18px}"
    );
    dlg->setLabelText(QObject::tr("Enter a value"));
    dlg->setOkButtonText(QObject::tr("Set"));
    dlg->setCancelButtonText(QObject::tr("Cancel"));
    dlg->setInputMode(QInputDialog::IntInput);
    dlg->setIntRange(1, 3000);
    dlg->setIntStep(10);

	if (isVert) {
        dlg->setWindowTitle("New Height");
        dlg->setIntValue(wid->height());
	} else {
        dlg->setWindowTitle("New Width");
        dlg->setIntValue(wid->width());
    }

    int val = 0;

    if (dlg->exec() == QDialog::Accepted) {
        val = dlg->intValue();
    }

    if (val <= 0) return;

	if (isVert) {
		wid->resize(wid->width(), val);
		return;
	}

	wid->resize(val, wid->height());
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
