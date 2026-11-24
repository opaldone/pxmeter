#include <QApplication>
#include "cms/pxwindow/pxwindow.h"

int main (int argc, char** argv) {
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");

	QApplication app(argc, argv);
    new PxWindow();
	return app.exec();
}
