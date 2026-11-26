#ifndef PXCOLORINFO_H
#define PXCOLORINFO_H

#include "../pxutils/pxdragger.h"

class QLabel;
class PxColoric;

class PxColorInfo: public PxDragger
{
		Q_OBJECT

	private:
		PxColoric *scrLeftTop;

	public:
		explicit PxColorInfo(QWidget *parent = nullptr);
		void updateColorInfo(QPoint top_left);

	protected:
		void callRelease() override;

};

#endif // PXCOLORINFO_H
