#include <QApplication>
#include "cms/pxwindow/pxwindow.h"

int main (int argc, char** argv) {
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");

	QApplication app(argc, argv);

    QPalette dp;
    dp.setColor(QPalette::Window, QColor(30, 30, 36));
    dp.setColor(QPalette::WindowText, QColor(230, 230, 235));
    dp.setColor(QPalette::Base, QColor(24, 24, 29));
    dp.setColor(QPalette::AlternateBase, QColor(38, 38, 46));
    dp.setColor(QPalette::Text, QColor(230, 230, 235));
    dp.setColor(QPalette::Button, QColor(45, 45, 54));
    dp.setColor(QPalette::ButtonText, QColor(230, 230, 235));
    dp.setColor(QPalette::Highlight, QColor(79, 140, 255));
    dp.setColor(QPalette::HighlightedText, Qt::white);
    app.setPalette(dp);

    PxWindow *pxwin = new PxWindow();
    pxwin->show();
	return app.exec();
}
