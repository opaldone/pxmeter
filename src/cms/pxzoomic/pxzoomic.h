#ifndef PXZOOMIC_H
#define PXZOOMIC_H

#include <QWidget>
#include <QPixmap>
#include <QScreen>

class PxZoomic: public QWidget
{
	Q_OBJECT

	private:
		QPixmap pix;

	public:
		explicit PxZoomic(QWidget *parent = nullptr);
		void show_desk(QPoint pnt, qreal x_off, qreal y_off, QScreen *screen);

	protected:
		virtual void paintEvent(QPaintEvent *ev) override;
};

#endif // PXZOOMIC_H
