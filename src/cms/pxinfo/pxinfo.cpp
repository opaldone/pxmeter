#include <QApplication>
#include <QGuiApplication>
#include <QScreen>
#include <QGridLayout>
#include "pxinfo.h"
#include "../pxzoomic/pxzoomic.h"

PxInfo::PxInfo(QWidget *parent): PxDragger(parent)
{
	posMe();
}

void PxInfo::posMe()
{
    QRect rec = screen()->geometry();

	setGeometry(rec.width() - MY_SIZE, 0, MY_SIZE, MY_SIZE);
	setCursor(Qt::SizeAllCursor);
	gui();
	show();
}

void PxInfo::gui() {
	scrLeftTop = new PxZoomic(this);
	scrRightTop = new PxZoomic(this);
	// scrLeftBottom = new PxZoomic(this);
	// scrRightBottom = new PxZoomic(this);
	QGridLayout* grid = new QGridLayout();
	grid->addWidget(scrLeftTop, 0, 0);
	grid->addWidget(scrRightTop, 0, 1);
	// grid->addWidget(scrLeftBottom, 1, 0);
	// grid->addWidget(scrRightBottom, 1, 1);
	grid->setSpacing(1);
    grid->setContentsMargins(1, 1, 1, 1);
	setLayout(grid);
}

// void PxInfo::updateMagnify(QPoint top_left, QPoint top_right, QPoint bottom_left, QPoint bottom_right) {
void PxInfo::updateMagnify(QPoint top_left, QPoint top_right) {
    QScreen *scre = QGuiApplication::primaryScreen();

	scrLeftTop->show_desk(top_left, 0.11, 0.1, scre);
	scrRightTop->show_desk(top_right, 0.2, 0.1, scre);
	// scrLeftBottom->show_desk(bottom_left, 0.115, 0.2, scre);
	// scrRightBottom->show_desk(bottom_right, 0.19, 0.2, scre);
}

void PxInfo::callRelease()
{
	parentWidget()->activateWindow();
}
