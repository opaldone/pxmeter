#ifndef PXRULE_H
#define PXRULE_H

#include <QWidget>

class PxRule: public QWidget
{
	Q_OBJECT

	private:
		const QColor BG_DARK = QColor(231, 75, 75);
		const QColor BG_LIGHT = QColor(255, 225, 75);

	public:
		explicit PxRule(bool isVert, double opacity);
		void recolor();
};

#endif // PXRULE_H
