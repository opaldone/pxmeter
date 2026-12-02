#include <QApplication>
#include <QScreen>
#include "pxwindow.h"
#include "../mover/mover.h"
#include "../pxrules/pxrules.h"
#include "../pxinfo/pxinfo.h"
#include "../pxopacity/pxopacity.h"
#include "../pxsize/pxsize.h"
#include "../pxcolorinfo/pxcolorinfo.h"

PxWindow::PxWindow(QWidget *parent): PxDragger(parent)
{
	rules = new PxRules(this, WIN_OPACITY);
	msize = new PxSize(this);
	mv = new Mover(this);

    timer_motion = new QTimer(this);
    timer_motion->setSingleShot(true);
    timer_motion->setInterval(100);
    connect(timer_motion, &QTimer::timeout, this, &PxWindow::timer_motion_finished);

    QScreen *scre = screen();
    QRect rec = scre->geometry();
	QPalette pal = palette();
	pal.setColor(backgroundRole(), BG_DARK);
	setPalette(pal);
	setAutoFillBackground(true);
	setWindowOpacity(WIN_OPACITY);

	setGeometry(rec.width()/2, rec.height()/2, 50, 50);
	setCursor(Qt::ClosedHandCursor);
}

void PxWindow::delColorInfo()
{
    if (!colorinfo) return;

    delete colorinfo;
    colorinfo = nullptr;
}

void PxWindow::delInfo()
{
    if (!info) return;

    delete info;
    info = nullptr;
}

void PxWindow::delOpacity()
{
    if (!opac) return;

    delete opac;
    opac = nullptr;
}

void PxWindow::updMagnify()
{
    if (!info) return;

    info->updateMagnify(
            mv->getLeftPoint(),
            mv->getRightPoint(),
            mv->getBottomPoint(),
            mv->getRBottomPoint()
    );
}

void PxWindow::updColorInfo()
{
    if (!colorinfo) return;

    QPoint po = mv->getLeftPoint();
    colorinfo->updateColorInfo(po);
}

void PxWindow::check_pos()
{
    const QPoint po = pos();
    const QRect dr_sc_geo = screen()->geometry();

    int new_x = po.x();
    int new_y = po.y();
    const int dr_wi = width();
    const int dr_he = height();
    const int sw = dr_sc_geo.width();
    const int sh = dr_sc_geo.height();

    bool need_mov = (new_x < 0) ||
        ((new_x + dr_wi) > sw) ||
        (new_y < 0) ||
        ((new_y + dr_he) > sh);

    if (!need_mov) return;

    if (new_x < 0) new_x = 0;
    if ((new_x + dr_wi) > sw) new_x = sw - dr_wi;
    if (new_y < 0) new_y = 0;
    if ((new_y + dr_he) > sh) new_y = sh - dr_he;

    move(new_x, new_y);
}

void PxWindow::timer_motion_finished()
{
    check_pos();
	rules->change_position();
    updMagnify();
    updColorInfo();
}

void PxWindow::recolor() {
	QPalette pal = palette();
	QColor cb = pal.color(backgroundRole());

	if (cb == BG_DARK) {
        pal.setColor(backgroundRole(), BG_LIGHT);
    } else {
        pal.setColor(backgroundRole(), BG_DARK);
    }

	setPalette(pal);

    timer_motion->start();
}

void PxWindow::toggleLines()
{
	rules->toggle_lines();
    timer_motion->start();
}

void PxWindow::resizeEvent(QResizeEvent *ev)
{
    PxDragger::resizeEvent(ev);

	int w_info = width();
	int bas = 0;
	bas = ev->oldSize().width() != ev->size().width() ? w_info : height();

	if (msize->isVisible()) {
		msize->setInfoSize(w_info, height(), bas);
	}

    timer_motion->start();
}

void PxWindow::moveEvent(QMoveEvent *ev)
{
    PxDragger::moveEvent(ev);

    timer_motion->start();
}

void PxWindow::keyPressEvent(QKeyEvent *ev)
{
    PxDragger::keyPressEvent(ev);

	switch (ev->key()) {
		case Qt::Key_H:
            if (ev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->resizeHor(-1 * BIG_STEP);
            } else if (ev->modifiers() == Qt::ControlModifier) {
                mv->findLeft();
            } else if (ev->modifiers() == Qt::ShiftModifier) {
                mv->resizeHor(-1);
            } else if (ev->modifiers() == Qt::AltModifier) {
                mv->moveHor(-1 * BIG_STEP);
            } else {
                mv->moveHor(-1);
            }
			break;
		case Qt::Key_L:
            if (ev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->resizeHor(BIG_STEP);
            } else if (ev->modifiers() == Qt::ControlModifier) {
                mv->stretchRight();
            } else if (ev->modifiers() == Qt::ShiftModifier) {
                mv->resizeHor(1);
            } else if (ev->modifiers() == Qt::AltModifier) {
                mv->moveHor(BIG_STEP);
            } else {
                mv->moveHor(1);
            }
            break;
		case Qt::Key_K:
            if (ev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->resizeVer(-1 * BIG_STEP);
            } else if (ev->modifiers() == Qt::ControlModifier) {
                mv->findUp();
            } else if (ev->modifiers() == Qt::ShiftModifier) {
                mv->resizeVer(-1);
            } else if (ev->modifiers() == Qt::AltModifier) {
                mv->moveVer(-1 * BIG_STEP);
            } else {
                mv->moveVer(-1);
            }
			break;
		case Qt::Key_J:
            if (ev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->resizeVer(BIG_STEP);
            } else if (ev->modifiers() == Qt::ControlModifier) {
                mv->stretchDown();
            } else if (ev->modifiers() == Qt::ShiftModifier) {
                mv->resizeVer(1);
            } else if (ev->modifiers() == Qt::AltModifier) {
                mv->moveVer(BIG_STEP);
            } else {
                mv->moveVer(1);
            }
            break;
        case Qt::Key_V:
            mv->quickVert();
            break;
        case Qt::Key_G:
            mv->quickHor();
            break;
		case Qt::Key_X:
			QApplication::exit();
			break;
        case Qt::Key_Q:
            if (colorinfo) {
                delColorInfo();
            } else {
                colorinfo = new PxColorInfo(this);
                activateWindow();
            }
			break;
		case Qt::Key_W:
            if (info) {
                delInfo();
            } else {
                info = new PxInfo(this);
                activateWindow();
            }
			break;
		case Qt::Key_E:
			if (opac) {
                delOpacity();
			} else {
				opac = new PxOpacity(this);
                activateWindow();
			}
			break;
		case Qt::Key_R:
            mv->sizeDlg(false);
			break;
		case Qt::Key_T:
            mv->sizeDlg(true);
			break;
		case Qt::Key_C:
			recolor();
			break;
		case Qt::Key_S:
            mv->resetSize();
			break;
		case Qt::Key_D:
            mv->toggleSmallSize();
			break;
		case Qt::Key_F:
			mv->moveToCursor();
			break;
		case Qt::Key_M:
			toggleLines();
            activateWindow();
			break;
		case Qt::Key_I:
			if (ev->modifiers() == Qt::AltModifier) {
				qDebug() << "debug image";
				mv->debugImg();
			}
			break;
		default:
			break;
	}
}
