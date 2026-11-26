#ifndef PXDRAGGER_H
#define PXDRAGGER_H

#include <QMouseEvent>
#include <QWidget>

class PxDragger: public QWidget
{
	private:
		int mclick_x = -1;
		int mclick_y = -1;

	public:
		explicit PxDragger(QWidget *parent = nullptr);
		virtual ~PxDragger() = 0;

	protected:
		virtual void callRelease();
		virtual void mousePressEvent(QMouseEvent *ev) override;
		virtual void mouseMoveEvent(QMouseEvent *ev) override;
		virtual void mouseReleaseEvent(QMouseEvent *ev) override;
};

#endif // PXDRAGGER_H
