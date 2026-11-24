#ifndef PXRULES_H
#define PXRULES_H

class PxRule;
class QRect;

class PxRules
{
	private:
        double opa;
        bool is_dark;
		PxRule *ln_top = nullptr;
		PxRule *ln_left = nullptr;
		PxRule *ln_bottom = nullptr;
		PxRule *ln_right = nullptr;

	public:
		explicit PxRules(double opacity);
        bool isvis();
		void move(QRect* gm);
        void resa_lines();
        void add_lines(QRect* gm);
        void remove_lines();
		void toggle_lines(QRect* gm);
};

#endif // PXRULES_H
