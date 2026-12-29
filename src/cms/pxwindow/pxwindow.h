#ifndef PXWINDOW_H
#define PXWINDOW_H

#include <QTimer>
#include "../pxutils/pxdragger.h"

class Mover;
class PxRules;
class PxInfo;
class PxOpacity;
class PxSize;
class PxColorInfo;
class QMenu;

class PxWindow: public PxDragger
{
	Q_OBJECT

	private:
		const double WIN_OPACITY = 0.99;
		const QColor BG_DARK = QColor("#000000");
		const QColor BG_LIGHT = QColor("#ffffff");
        const int BIG_STEP = 50;

        QTimer *timer_motion;
		Mover *mv = nullptr;
		PxRules *rules = nullptr;
		PxInfo *info = nullptr;
		PxOpacity *opac = nullptr;
		PxSize *msize = nullptr;
		PxColorInfo *colorinfo = nullptr;
        QMenu *cmenu = nullptr;

		void updMagnify();
		void updColorInfo();
		void recolor();
		void delColorInfo();
		void delInfo();
		void delOpacity();
		void toggleLines();
        void check_pos();
        void ctx_menu();

    private slots:
        void timer_motion_finished();

	public:
		explicit PxWindow(QWidget *parent = nullptr);

	protected:
		virtual void resizeEvent(QResizeEvent *ev) override;
		virtual void moveEvent(QMoveEvent *ev) override;
        virtual void contextMenuEvent(QContextMenuEvent* pe) override;
};

#endif // PXWINDOW_H
