#ifndef PXSIZE_H
#define PXSIZE_H

#include "../pxutils/pxdragger.h"

class QMouseEvent;
class QLabel;

class PxSize: public PxDragger
{
	Q_OBJECT

	private:
		const int MY_SIZE = 0;
		QLabel* lbl;

		void posMe();
		void gui();

	public:
		explicit PxSize(QWidget* parent = nullptr);
		void setInfoSize(int w_in, int h_in, int bas_in);

	protected:
		void callRelease();
};

#endif // PXSIZE_H
