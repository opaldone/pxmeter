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

		QWidget* wid;
		QImage img_desk;

	public:
		explicit Mover(QWidget* widget);
		void doImg();
		QRgb getPx(int x_in, int y_in);

		int doMoveX(int x_in, int y_in, int st, bool do_screen);
		int doMoveY(int x_in, int y_in, int st, bool do_screen);

		QPoint getTopPoint();
		QPoint getBottomPoint();
		QPoint getLeftPoint();
		QPoint getRightPoint();
		QPoint getRBottomPoint();

		void moveUp(int st = 1);
		void moveDown(int st = 1);
		void moveLeft(int st = 1);
		void moveRight(int st = 1);

		void resizeRight(int st = 1);
		void uResizeRight(int st = 1);
		void resizeUp();
		void uResizeUp();
		void resizeDown(int st = 1);
		void uResizeDown(int st = 1);

		void findUp();
		void findLeft();

		void stretchRight();
		void stretchDown();

		void quickVert();
		void quickHor();
		void quickMin();

		void setBig();
		void moveToCursor();

		void setSizeDlg(bool isVert);

		void debugImg();
};

#endif // IMGFR_H
