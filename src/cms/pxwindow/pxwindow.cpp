#include <QApplication>
#include <QScreen>
#include <QMenu>
#include <QKeySequence>
#include <qnamespace.h>
#include "pxwindow.h"
#include "../mover/mover.h"
#include "../pxrules/pxrules.h"
#include "../pxinfo/pxinfo.h"
#include "../pxopacity/pxopacity.h"
#include "../pxsize/pxsize.h"
#include "../pxcolorinfo/pxcolorinfo.h"

struct ActionSpec {
    QString caption;
    QKeySequence shortcut;
    std::function<void()> handler;
};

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

    ctx_menu();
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

void PxWindow::ctx_menu()
{
    cmenu = new QMenu(this);
    cmenu->setStyleSheet(
        QString("QMenu::separator{height:1px;background-color:%1;}")
        .arg("#474e55"));

    const ActionSpec actions[] = {
        {"Move to cursor",  Qt::Key_F, [this]() {
            mv->moveToCursor();
        }},
        {"Quick vertical size",  Qt::Key_V, [this]() {
            mv->quickVert();
        }},
        {"Quick horizontal size",  Qt::Key_G, [this]() {
            mv->quickHor();
        }},
        {"Reset size",  Qt::Key_S, [this]() {
            mv->resetSize();
        }},
        {"Toggle size",  Qt::Key_D, [this]() {
            mv->toggleSmallSize();
        }},
        {"Toggle color",  Qt::Key_C, [this]() {
            recolor();
        }},
        {"Toggle lines",  Qt::Key_M, [this]() {
            toggleLines();
            activateWindow();
        }},
        {"", {}, nullptr},
        {"Color window...",  Qt::Key_Q, [this]() {
            if (colorinfo) {
                delColorInfo();
            } else {
                colorinfo = new PxColorInfo(this);
                activateWindow();
            }
        }},
        {"Zoom window...",  Qt::Key_W, [this]() {
            if (info) {
                delInfo();
            } else {
                info = new PxInfo(this);
                activateWindow();
            }
        }},
        {"Opacity window...",  Qt::Key_E, [this]() {
			if (opac) {
                delOpacity();
			} else {
				opac = new PxOpacity(this);
                activateWindow();
			}
        }},
        {"Set width...",  Qt::Key_R, [this]() {
            mv->sizeDlg(false);
        }},
        {"Set height...",  Qt::Key_T, [this]() {
            mv->sizeDlg(true);
        }},
        {"", {}, nullptr},
        {"Left",  Qt::Key_H, [this]() {
            mv->moveHor(-1);
        }},
        {"Big left",  QKeySequence(Qt::ALT | Qt::Key_H), [this]() {
            mv->moveHor(-1 * BIG_STEP);
        }},
        {"Resize left", QKeySequence(Qt::SHIFT | Qt::Key_H), [this]() {
            mv->resizeHor(-1);
        }},
        {"Big resize left", QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_H), [this]() {
            mv->resizeHor(-1 * BIG_STEP);
        }},
        {"Find left", QKeySequence(Qt::CTRL | Qt::Key_H), [this]() {
            mv->findLeft();
        }},
        {"", {}, nullptr},
        {"Right",  Qt::Key_L, [this]() {
            mv->moveHor(1);
        }},
        {"Big right",  QKeySequence(Qt::ALT | Qt::Key_L), [this]() {
            mv->moveHor(BIG_STEP);
        }},
        {"Resize right", QKeySequence(Qt::SHIFT | Qt::Key_L), [this]() {
            mv->resizeHor(1);
        }},
        {"Big resize right", QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_L), [this]() {
            mv->resizeHor(BIG_STEP);
        }},
        {"Stretch right", QKeySequence(Qt::CTRL | Qt::Key_L), [this]() {
            mv->stretchRight();
        }},
        {"", {}, nullptr},
        {"Up",  Qt::Key_K, [this]() {
            mv->moveVer(-1);
        }},
        {"Big up",  QKeySequence(Qt::ALT | Qt::Key_K), [this]() {
            mv->moveVer(-1 * BIG_STEP);
        }},
        {"Resize up",  QKeySequence(Qt::SHIFT | Qt::Key_K), [this]() {
            mv->resizeVer(-1);
        }},
        {"Big resize up",  QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_K), [this]() {
            mv->resizeVer(-1 * BIG_STEP);
        }},
        {"Find up",  QKeySequence(Qt::CTRL | Qt::Key_K), [this]() {
            mv->findUp();
        }},
        {"", {}, nullptr},
        {"Down",  Qt::Key_J, [this]() {
            mv->moveVer(1);
        }},
        {"Big down",  QKeySequence(Qt::ALT | Qt::Key_J), [this]() {
            mv->moveVer(BIG_STEP);
        }},
        {"Resize down",  QKeySequence(Qt::SHIFT | Qt::Key_J), [this]() {
            mv->resizeVer(1);
        }},
        {"Big resize down",  QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_J), [this]() {
            mv->resizeVer(BIG_STEP);
        }},
        {"Stretch down",  QKeySequence(Qt::CTRL | Qt::Key_J), [this]() {
            mv->stretchDown();
        }},
        {"", {}, nullptr},
        {"Debug image",  QKeySequence(Qt::ALT | Qt::Key_I), [this]() {
            qDebug() << "debug image";
            mv->debugImg();
        }},
        {"", {}, nullptr},
        {"Exit",  Qt::Key_X, [=]() {
            QApplication::exit();
        }},
    };

    for (const auto &spe : actions) {
        if (spe.caption.isEmpty()) {
            cmenu->addSeparator();
            continue;
        }

        QAction *act = cmenu->addAction(spe.caption, spe.shortcut, this, spe.handler);
        addAction(act);
    }
}

void PxWindow::contextMenuEvent(QContextMenuEvent* ev)
{
    cmenu->exec(ev->globalPos());
}
