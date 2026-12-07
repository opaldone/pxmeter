#include <QApplication>
#include <QStyleFactory>
#include "cms/pxwindow/pxwindow.h"


void _set_style(QApplication &app) {
    app.setStyle(QStyleFactory::create("Fusion"));

    QPalette palette;

    const QColor windowBg("#303841");      // blue3: main background
    const QColor baseBg("#272e35");        // darker slate: text inputs & lists
    const QColor altBaseBg("#2b333b");     // alternating row background
    const QColor buttonBg("#3b444f");      // elevated slate for controls
    const QColor textFg("#d8dee9");        // white3: primary foreground text
    const QColor brightText("#ffffff");    // white: high-contrast text
    const QColor mutedText("#a6acb9");     // blue6: placeholders & disabled text
    const QColor borderCol("#596673");     // blue2: borders & midtones
    const QColor highlightBg("#5c99d6");   // blue-vibrant: selection & focus
    const QColor linkBlue("#6699cc");      // blue: hyperlinks
    const QColor visitedPink("#c695c6");   // pink: visited links

    // Active & Inactive Window/Widget Surfaces
    palette.setColor(QPalette::Window, windowBg);
    palette.setColor(QPalette::WindowText, textFg);
    palette.setColor(QPalette::Base, baseBg);
    palette.setColor(QPalette::AlternateBase, altBaseBg);
    palette.setColor(QPalette::ToolTipBase, baseBg);
    palette.setColor(QPalette::ToolTipText, textFg);

    // Text & Placeholders
    palette.setColor(QPalette::Text, textFg);
    palette.setColor(QPalette::BrightText, brightText);
    palette.setColor(QPalette::PlaceholderText, mutedText);

    // Buttons & 3D Bevels
    palette.setColor(QPalette::Button, buttonBg);
    palette.setColor(QPalette::ButtonText, textFg);
    palette.setColor(QPalette::Light, borderCol.lighter(120));
    palette.setColor(QPalette::Midlight, borderCol);
    palette.setColor(QPalette::Mid, windowBg.darker(115));
    palette.setColor(QPalette::Dark, baseBg.darker(130));
    palette.setColor(QPalette::Shadow, QColor("#000000"));

    // Selections & Links
    palette.setColor(QPalette::Highlight, highlightBg);
    palette.setColor(QPalette::HighlightedText, brightText);
    palette.setColor(QPalette::Link, linkBlue);
    palette.setColor(QPalette::LinkVisited, visitedPink);

    // Disabled State Overrides
    palette.setColor(QPalette::Disabled, QPalette::WindowText, mutedText);
    palette.setColor(QPalette::Disabled, QPalette::Text, mutedText);
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, mutedText);
    palette.setColor(QPalette::Disabled, QPalette::Button, windowBg);
    palette.setColor(QPalette::Disabled, QPalette::Highlight, borderCol);
    palette.setColor(QPalette::Disabled, QPalette::HighlightedText, mutedText);

    app.setPalette(palette);
}

int main (int argc, char** argv) {
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");

	QApplication app(argc, argv);
    _set_style(app);

    PxWindow *pxwin = new PxWindow();
    pxwin->show();
	return app.exec();
}
