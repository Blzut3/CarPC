#include "interface/interface.h"
#include "interface/menu.h"
#include "lcddisplay.h"

#include <QIcon>
#include <QLinkedList>

DClass<Interface>
{
	QLinkedList<InterfacePage *> pages;

	double slidePos;
};

DPointered(Interface)

Interface::Interface(QObject *parent) : QObject(parent)
{
	LCDDisplay::instance().fillRect(0, 0, LCDDisplay::WIDTH, LCDDisplay::HEIGHT, 0);

	d->slidePos = 0;
}

Interface::~Interface()
{
}

void Interface::draw(bool noInterface)
{
	LCDDisplay &display = LCDDisplay::instance();

	if(!noInterface)
	{
		display.fillRect(0, INFO_MARGINS, LCDDisplay::WIDTH, INFO_MARGINS, 1);
		display.fillRect(0, LCDDisplay::HEIGHT-INFO_MARGINS, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-INFO_MARGINS, 1);

		//QImage icon(":/btconn.png");
		//display.drawImage(icon, LCDDisplay::WIDTH-12, 0);
	}

	if(!d->pages.isEmpty())
	{
		InterfacePage &currentPage = *d->pages.last();

		if(!noInterface)
			display.drawText(currentPage.title(), 0, 0);

		// Ensure our pages don't write over the info areas
		display.pushClip(QRect(0, INFO_MARGINS+1, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-2*INFO_MARGINS-1));
		display.setOrigin((1.0-d->slidePos)*256, 0);
		d->slidePos = qMin<double>(d->slidePos+0.1, 1.0);
		currentPage.draw();
		display.popClip();
	}
}

void Interface::pushPage(InterfacePage *page)
{
	d->pages.append(page);
	d->slidePos = 0;
}
