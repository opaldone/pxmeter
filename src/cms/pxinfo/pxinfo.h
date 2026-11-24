#ifndef PXINFO_H
#define PXINFO_H

#include "../pxutils/pxdragger.h"

class QLabel;
class PxZoomic;

class PxInfo: public PxDragger
{
	private:
		const int MY_SIZE = 300;
		PxZoomic* scrLeftTop;
		PxZoomic* scrRightTop;
		// PxZoomic* scrLeftBottom;
		// PxZoomic* scrRightBottom;

		void posMe();
		void gui();

	public:
		explicit PxInfo(QWidget* parent = nullptr);
		// void updateMagnify(QPoint top_left, QPoint top_right, QPoint bottom_left, QPoint bottom_right);
		void updateMagnify(QPoint top_left, QPoint top_right);

	protected:
		void callRelease();
};

#endif // PXINFO_H
