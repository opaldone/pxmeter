#include "pxrules.h"
#include "../pxrule/pxrule.h"

PxRules::PxRules(QWidget *windo_in, double opa_in)
{
    windo = windo_in;
    opa = opa_in;
}

bool PxRules::isvis()
{
    return !(
        ln_ver == nullptr &&
        ln_hor == nullptr
    );
}

void PxRules::change_position()
{
	if (!isvis()) return;

    QRect gm = windo->geometry();

	int gx = gm.x();
	int gy = gm.y();

	ln_ver->move(gx, ln_ver->y());
    ln_hor->move(ln_hor->x(), gy);
}

void PxRules::resa_lines()
{
    ln_ver->resa();
    ln_hor->resa();

	ln_ver->show();
	ln_hor->show();
}

void PxRules::add_lines()
{
	ln_ver = new PxRule(true, opa);
	ln_hor = new PxRule(false, opa);

    resa_lines();
    change_position();
}

void PxRules::remove_lines()
{
	delete ln_ver;
    ln_ver = nullptr;

	delete ln_hor;
    ln_hor = nullptr;
}

void PxRules::toggle_lines()
{
    if (isvis()) {
        remove_lines();
        return;
    }

    add_lines();
}
