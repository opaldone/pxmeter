#include "pxrules.h"
#include "../pxrule/pxrule.h"

PxRules::PxRules(double opa_in)
{
    opa = opa_in;
}

bool PxRules::isvis()
{
    return !(
        ln_top == nullptr &&
        ln_left == nullptr &&
        ln_bottom == nullptr &&
        ln_right == nullptr
    );
}

void PxRules::move(QRect* gm)
{
	if (!isvis()) return;

	int gx = gm->x();
	int gy = gm->y();

	ln_top->move(ln_top->x(), gy);
	ln_left->move(gx, ln_left->y());

	ln_bottom->move(ln_bottom->x(), gy + gm->height() - 1);
	ln_right->move(gx + gm->width() - 1, ln_right->y());
}

void PxRules::resa_lines()
{
    ln_top->resa();
    ln_left->resa();
    ln_bottom->resa();
    ln_right->resa();

	ln_top->show();
	ln_left->show();
	ln_bottom->show();
	ln_right->show();
}

void PxRules::add_lines(QRect* gm)
{
	ln_top = new PxRule(false, opa);
	ln_left = new PxRule(true, opa);
	ln_bottom = new PxRule(false, opa);
	ln_right = new PxRule(true, opa);

    resa_lines();
    move(gm);
}

void PxRules::remove_lines()
{
	delete ln_top;
    ln_top = nullptr;

	delete ln_left;
    ln_left = nullptr;

	delete ln_bottom;
    ln_bottom = nullptr;

	delete ln_right;
    ln_right = nullptr;
}

void PxRules::toggle_lines(QRect* gm)
{
    if (isvis()) {
        remove_lines();
        return;
    }

    add_lines(gm);
}
