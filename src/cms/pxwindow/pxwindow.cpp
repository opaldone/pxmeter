#include <QApplication>
#include <QScreen>
#include <QMouseEvent>
#include "pxwindow.h"
#include "lib/mover.h"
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

	mv = new Mover(this);

    QRect rec = scre->geometry();

	move(rec.width()/2, rec.height()/2);

	QPalette pal = palette();
	pal.setColor(backgroundRole(), BG_DARK);
	setPalette(pal);
	setAutoFillBackground(true);

	setWindowTitle("Pixel Meter");
	setWindowOpacity(WIN_OPACITY);
	setCursor(Qt::SizeAllCursor);

    gui();
	show();
    resize(50, 50);
}

void PxWindow::gui()
{
	rules = new PxRules(WIN_OPACITY);
	msize = new PxSize(this);
}

void PxWindow::keyPressEvent(QKeyEvent* kev)
{
	switch (kev->key()) {
		case Qt::Key_Left:
			if (kev->modifiers() & Qt::ControlModifier) mv->findLeft();
			else if (kev->modifiers() & Qt::ShiftModifier) mv->uResizeRight(1);
			else mv->moveLeft();
			break;
		case Qt::Key_Home:
			if (kev->modifiers() & Qt::ShiftModifier) mv->uResizeRight(50);
			else mv->moveLeft(50);
			break;
		case Qt::Key_Right:
			if (
				(kev->modifiers() & Qt::ShiftModifier) &&
				(kev->modifiers() & Qt::ControlModifier)
			) mv->stretchRight();
			else if (kev->modifiers() & Qt::ShiftModifier) mv->resizeRight();
			else mv->moveRight();
			break;
		case Qt::Key_End:
			if (kev->modifiers() & Qt::ShiftModifier) mv->resizeRight(50);
			else mv->moveRight(50);
			break;
		case Qt::Key_Up:
			if (kev->modifiers() & Qt::ControlModifier) {
				mv->findUp();
			} else if (kev->modifiers() & Qt::ShiftModifier) {
				mv->uResizeDown(1);
			} else {
				mv->moveUp();
			}
			break;
		case Qt::Key_PageUp:
			if (kev->modifiers() & Qt::ShiftModifier) mv->uResizeDown(50);
			else mv->moveUp(50);
			break;
		case Qt::Key_Down:
			if (
				(kev->modifiers() & Qt::ShiftModifier) &&
				(kev->modifiers() & Qt::ControlModifier)
			) mv->stretchDown();
			else if (kev->modifiers() & Qt::ShiftModifier) mv->resizeDown(1);
			else mv->moveDown();
			break;
		case Qt::Key_PageDown:
			if (kev->modifiers() & Qt::ShiftModifier) mv->resizeDown(50);
			else mv->moveDown(50);
			break;
		case Qt::Key_F10: case Qt::Key_X:
			QApplication::exit();
			break;
        case Qt::Key_Q:
            if (kev->modifiers() & Qt::ShiftModifier) {
                delColorInfo();
            } else {
                if (!colorinfo) {
                    colorinfo = new PxColorInfo(this);
                }
                updColorInfo();
                activateWindow();
            }
			break;
		case Qt::Key_Z:
            if (kev->modifiers() & Qt::ShiftModifier) {
                delInfo();
            } else {
                if (!info) {
                    info = new PxInfo(this);
                }
                updMagnify();
                activateWindow();
            }
			break;
		case Qt::Key_C:
			recolor();
			break;
		case Qt::Key_V:
			mv->quickVert();
			break;
		case Qt::Key_W:
			if (kev->modifiers() & Qt::ControlModifier) {
				mv->setSizeDlg(false);
			}
			break;
		case Qt::Key_H:
			if (kev->modifiers() & Qt::ControlModifier) {
				mv->setSizeDlg(true);
			} else mv->quickHor();
			break;
		case Qt::Key_B:
			mv->quickMin();
			break;
		case Qt::Key_M:
			mv->moveToCursor();
			break;
		case Qt::Key_D:
			if (kev->modifiers() & Qt::ControlModifier) {
				qDebug() << "debug image";
				mv->debugImg();
			}
			break;
		case Qt::Key_N:
			mv->setBig();
			break;
		case Qt::Key_L:
			toggleLines();
			break;
		case Qt::Key_O:
			if (!opac) {
				opac = new PxOpacity(this);
			} else {
				delOpacity();
			}
			break;
		default:
			break;
	}
}

void PxWindow::recolor() {
	QPalette pal = palette();
	QColor cb = pal.color(backgroundRole());
	if (cb == BG_DARK) pal.setColor(backgroundRole(), BG_LIGHT);
	else pal.setColor(backgroundRole(), BG_DARK);
	setPalette(pal);
	rules->recolor();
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
	if (opac) {
		delete opac;
		opac = nullptr;
	}
}

void PxWindow::updMagnify()
{
    if (!info) return;

    info->updateMagnify(mv->getLeftPoint(), mv->getRightPoint());
}

void PxWindow::updColorInfo()
{
    if (!colorinfo) return;

    QPoint po = mv->getLeftPoint();
    colorinfo->updateColorInfo(po);
}

void PxWindow::toggleLines()
{
	rules->toggleLines();
	callMove();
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
