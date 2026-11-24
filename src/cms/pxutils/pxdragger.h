#ifndef PXDRAGGER_H
#define PXDRAGGER_H

#include <QWidget>

class QMouseEvent;

class PxDragger: public QWidget
{
	private:
		int mclick_x = -1;
		int mclick_y = -1;

	public:
		explicit PxDragger(QWidget* parent = nullptr);
		virtual ~PxDragger() = 0;

	protected:
		virtual void callRelease();
		virtual void mousePressEvent(QMouseEvent* event);
		virtual void mouseMoveEvent(QMouseEvent* event);
		virtual void mouseReleaseEvent(QMouseEvent*);
};

#endif // PXDRAGGER_H
