#include "pxrules.h"
#include "../pxrule/pxrule.h"

PxRules::PxRules(double opacity)
{
	ln_top = new PxRule(false, opacity);
	ln_left = new PxRule(true, opacity);
	ln_bottom = new PxRule(false, opacity);
	ln_right = new PxRule(true, opacity);
}


void PxRules::toggleLines()
{
	if (vis_lines) {
		ln_top->hide();
		ln_left->hide();
		ln_bottom->hide();
		ln_right->hide();
		vis_lines = false;
		return;
	}
	ln_top->show();
	ln_left->show();
	ln_bottom->show();
	ln_right->show();
	vis_lines = true;
}

void PxRules::recolor()
{
	ln_top->recolor();
	ln_left->recolor();
	ln_bottom->recolor();
	ln_right->recolor();
}

void PxRules::move(QRect* gm)
{
	if (!vis_lines) return;

	int gx = gm->x();
	int gy = gm->y();

	ln_top->move(ln_top->x(), gy);
	ln_left->move(gx, ln_left->y());

	ln_bottom->move(ln_bottom->x(), gy + gm->height() - 1);
	ln_right->move(gx + gm->width() - 1, ln_right->y());
}
