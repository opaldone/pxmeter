#include <QScreen>
#include <QBoxLayout>
#include "pxcolorinfo.h"
#include "../pxcoloric/pxcoloric.h"

PxColorInfo::PxColorInfo(QWidget *parent): PxDragger(parent)
{
	setGeometry(0, 0, 150, 50);
	setCursor(Qt::ClosedHandCursor);
	scrLeftTop = new PxColoric(this);
    QBoxLayout *box = new QBoxLayout(QBoxLayout::LeftToRight);
    box->addWidget(scrLeftTop);
    setLayout(box);

	show();
}

void PxColorInfo::updateColorInfo(QPoint top_left)
{
    QScreen *scre = parentWidget()->screen();
	scrLeftTop->show_px(top_left, scre);
}

void PxColorInfo::callRelease()
{
	parentWidget()->activateWindow();
}
