#ifndef PXRULES_H
#define PXRULES_H

class PxRule;
class QRect;

class PxRules
{
	private:
		bool vis_lines = false;
		PxRule* ln_top;
		PxRule* ln_left;
		PxRule* ln_bottom;
		PxRule* ln_right;


	public:
		explicit PxRules(double opacity);
		void toggleLines();
		void recolor();
		void move(QRect* gm);
};

#endif // PXRULES_H
