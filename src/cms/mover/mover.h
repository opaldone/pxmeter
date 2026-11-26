#ifndef IMGFR_H
#define IMGFR_H

#include <QImage>
#include <QRgb>

class QWidget;
class QPoint;

class Mover
{
	private:
		const int MIN_SIZE = 1;

		QWidget *wid;
		QImage img_desk;

	public:
		explicit Mover(QWidget *widget);
		void doImg();
		QRgb getPx(int x_in, int y_in);

		int doMoveX(int x_in, int y_in, int st, bool do_screen);
		int doMoveY(int x_in, int y_in, int st, bool do_screen);

		QPoint getTopPoint();
		QPoint getBottomPoint();
		QPoint getLeftPoint();
		QPoint getRightPoint();
		QPoint getRBottomPoint();

		void moveHor(int st);
		void moveVer(int st);

		void resizeHor(int st);
		void resizeVer(int st);

		void findUp();
		void findLeft();

		void stretchRight();
		void stretchDown();

		void quickVert();
		void quickHor();

		void moveToCursor();
		void toggleSmallSize();
		void resetSize();

		void sizeDlg(bool isVert);

		void debugImg();
};

#endif // IMGFR_H
