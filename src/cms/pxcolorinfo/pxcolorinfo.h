#ifndef PXCOLORINFO_H
#define PXCOLORINFO_H

#include "../pxutils/pxdragger.h"

class QLabel;
class PxColoric;

class PxColorInfo: public PxDragger
{
		Q_OBJECT

	private:
		PxColoric* scrLeftTop;
		void posMe();
		void gui();

	public:
		explicit PxColorInfo(QWidget *parent = nullptr);
		void updateColorInfo(QPoint top_left);

	protected:
		void callRelease();

};

#endif // PXCOLORINFO_H
