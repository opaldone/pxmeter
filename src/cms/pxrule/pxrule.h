#ifndef PXRULE_H
#define PXRULE_H

#include <QWidget>

class PxRule: public QWidget
{
	Q_OBJECT

	private:
        bool is_vert;
		const QColor BG_LINE = QColor("#5985ff");

	public:
		explicit PxRule(bool isVert, double opacity);
        void resa();
};

#endif // PXRULE_H
