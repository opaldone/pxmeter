#include <QScreen>
#include <QBoxLayout>
#include "pxcolorinfo.h"
#include "../pxcoloric/pxcoloric.h"

PxColorInfo::PxColorInfo(QWidget* parent): PxDragger(parent)
{
	posMe();
}

void PxColorInfo::posMe()
{
	setGeometry(0, 0, 150, 50);
	setCursor(Qt::ClosedHandCursor);
	show();
	gui();
}

void PxColorInfo::gui() {
	scrLeftTop = new PxColoric(this);
    QBoxLayout *box = new QBoxLayout(QBoxLayout::LeftToRight);
    box->addWidget(scrLeftTop);
    setLayout(box);
}

void PxColorInfo::updateColorInfo(QPoint top_left) {
    QScreen *scre = QGuiApplication::primaryScreen();
	scrLeftTop->show_px(top_left, scre);
}

void PxColorInfo::callRelease()
{
	parentWidget()->activateWindow();
}
