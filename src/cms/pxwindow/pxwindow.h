#ifndef PXWINDOW_H
#define PXWINDOW_H

#include "../pxutils/pxdragger.h"

class Mover;
class QMouseEvent;
class PxRules;
class PxInfo;
class PxOpacity;
class PxSize;
class PxColorInfo;

class PxWindow: public PxDragger
{
	Q_OBJECT

	private:
		const double WIN_OPACITY = 0.99;
		const QColor BG_DARK = QColor(0, 0, 0);
		const QColor BG_LIGHT = QColor(255, 255, 255);

		Mover* mv = nullptr;
		PxRules* rules = nullptr;
		PxInfo* info = nullptr;
		PxOpacity* opac = nullptr;
		PxSize* msize = nullptr;
		PxColorInfo* colorinfo = nullptr;

		void posMe();
		void gui();

		void updMagnify();
		void updColorInfo();
		void recolor();
		void delColorInfo();
		void delInfo();
		void delOpacity();
		void toggleLines();

	public:
		explicit PxWindow(QWidget* parent = nullptr);

	protected:
		void callMove();
		virtual void keyPressEvent(QKeyEvent* kev);
		virtual void resizeEvent(QResizeEvent* re);
		virtual void moveEvent(QMoveEvent*);
};

#endif // PXWINDOW_H
