#ifndef PXCOLORIC_H
#define PXCOLORIC_H

#include <QLabel>

class QPixmap;
class QScreen;

class PxColoric: public QLabel
{
	Q_OBJECT

	private:
		void update_lbl(QPixmap *pix);

	public:
		explicit PxColoric(QWidget *parent = nullptr);
		void show_px(QPoint pnt, QScreen *screen);
};

#endif // PXCOLORIC_H
