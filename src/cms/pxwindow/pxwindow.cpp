#include <QApplication>
#include <QScreen>
#include <QMouseEvent>
#include <qnamespace.h>
#include "pxwindow.h"
#include "../mover/mover.h"
#include "../pxrules/pxrules.h"
#include "../pxinfo/pxinfo.h"
#include "../pxopacity/pxopacity.h"
#include "../pxsize/pxsize.h"
#include "../pxcolorinfo/pxcolorinfo.h"

PxWindow::PxWindow(QWidget* parent): PxDragger(parent)
{
	posMe();
}

void PxWindow::posMe()
{
    QScreen *scre = screen();
    QRect rec = scre->geometry();

	mv = new Mover(this);

	QPalette pal = palette();
	pal.setColor(backgroundRole(), BG_DARK);
	setPalette(pal);
	setAutoFillBackground(true);
	setWindowOpacity(WIN_OPACITY);

	setGeometry(rec.width()/2, rec.height()/2, 50, 50);
	setCursor(Qt::ClosedHandCursor);

    gui();
	show();
}

void PxWindow::gui()
{
	rules = new PxRules(WIN_OPACITY);
	msize = new PxSize(this);
}

void PxWindow::keyPressEvent(QKeyEvent* kev)
{
	switch (kev->key()) {
		case Qt::Key_H:
            if (kev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->uResizeRight(50);
            } else if (kev->modifiers() == Qt::ControlModifier) {
                mv->findLeft();
            } else if (kev->modifiers() == Qt::ShiftModifier) {
                mv->uResizeRight(1);
            } else if (kev->modifiers() == Qt::AltModifier) {
                mv->moveLeft(50);
            } else {
                mv->moveLeft();
            }
			break;
		case Qt::Key_L:
            if (kev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->resizeRight(50);
            } else if (kev->modifiers() == Qt::ControlModifier) {
                mv->stretchRight();
            } else if (kev->modifiers() == Qt::ShiftModifier) {
                mv->resizeRight(1);
            } else if (kev->modifiers() == Qt::AltModifier) {
                mv->moveRight(50);
            } else {
                mv->moveRight();
            }
            break;
		case Qt::Key_K:
            if (kev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->uResizeDown(50);
            } else if (kev->modifiers() == Qt::ControlModifier) {
                mv->findUp();
            } else if (kev->modifiers() == Qt::ShiftModifier) {
                mv->uResizeDown(1);
            } else if (kev->modifiers() == Qt::AltModifier) {
                mv->moveUp(50);
            } else {
                mv->moveUp(1);
            }
			break;
		case Qt::Key_J:
            if (kev->modifiers() == (Qt::AltModifier | Qt::ShiftModifier)) {
                mv->resizeDown(50);
            } else if (kev->modifiers() == Qt::ControlModifier) {
                mv->stretchDown();
            } else if (kev->modifiers() == Qt::ShiftModifier) {
                mv->resizeDown(1);
            } else if (kev->modifiers() == Qt::AltModifier) {
                mv->moveDown(50);
            } else {
                mv->moveDown();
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
            if (kev->modifiers() == Qt::AltModifier) {
                delColorInfo();
            } else {
                if (!colorinfo) {
                    colorinfo = new PxColorInfo(this);
                }
                updColorInfo();
                activateWindow();
            }
			break;
		case Qt::Key_W:
            if (kev->modifiers() == Qt::AltModifier) {
                delInfo();
            } else {
                if (!info) {
                    info = new PxInfo(this);
                }
                updMagnify();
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
            mv->setSizeDlg(false);
			break;
		case Qt::Key_T:
            mv->setSizeDlg(true);
			break;
		case Qt::Key_C:
			recolor();
			break;
		case Qt::Key_N:
			mv->quickMin();
			break;
		case Qt::Key_B:
			mv->setBig();
			break;
		case Qt::Key_F:
			mv->moveToCursor();
			break;
		case Qt::Key_D:
			if (kev->modifiers() & Qt::ControlModifier) {
				qDebug() << "debug image";
				mv->debugImg();
			}
			break;
		case Qt::Key_M:
			toggleLines();
			break;
		default:
			break;
	}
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

void PxWindow::toggleLines()
{
    QRect r = geometry();
	rules->toggle_lines(&r);
}

void PxWindow::callMove()
{
	QRect r = geometry();
	rules->move(&r);
}

void PxWindow::resizeEvent(QResizeEvent* re)
{
	int w_info = width();
	int bas = 0;
	bas = re->oldSize().width() != re->size().width() ? w_info : height();

	if (msize->isVisible()) {
		msize->setInfoSize(w_info, height(), bas);
	}

	callMove();
}

void PxWindow::moveEvent(QMoveEvent*)
{
	callMove();
}
