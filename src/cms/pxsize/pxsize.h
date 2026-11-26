#ifndef PXSIZE_H
#define PXSIZE_H

#include <QLabel>
#include "../pxutils/pxdragger.h"

class PxSize: public PxDragger
{
	Q_OBJECT

	private:
		const int MY_SIZE = 0;
		QLabel *lbl;

	public:
		explicit PxSize(QWidget *parent = nullptr);
		void setInfoSize(int w_in, int h_in, int bas_in);

	protected:
		void callRelease() override;
};

#endif // PXSIZE_H
