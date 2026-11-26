#ifndef PXOPACITY_H
#define PXOPACITY_H

#include <QWidget>
#include "../pxutils/pxdragger.h"

class QSlider;
class QLabel;

class PxOpacity: public PxDragger
{
	Q_OBJECT

	private:
		const int MY_SIZE = 300;
		QSlider *slider;
		QLabel *label;
		void posMe();
		void gui();
		void initSlider();

	public:
		explicit PxOpacity(QWidget *parent);

	public slots:
		void changeValue(int val);

	protected:
		void callRelease() override;
};

#endif // PXOPACITY_H
