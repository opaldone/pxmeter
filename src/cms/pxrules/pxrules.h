#ifndef PXRULES_H
#define PXRULES_H

#include <QWidget>

class PxRule;
class QRect;

class PxRules
{
	private:
        double opa;
        bool is_dark;
        QWidget *windo = nullptr;
		PxRule *ln_ver = nullptr;
        PxRule *ln_hor = nullptr;

	public:
		explicit PxRules(QWidget *windo_in, double opacity);
        bool isvis();
		void change_position();
        void resa_lines();
        void add_lines();
        void remove_lines();
		void toggle_lines();
};

#endif // PXRULES_H
