#include "interface/interface.h"
#include "interface/menu.h"
#include "lcddisplay.h"

#include <QIcon>
#include <QLinkedList>

DClass<Interface>
{
	QLinkedList<Interface::Page *> pages;
};

DPointered(Interface)

Interface::Interface()
{
	LCDDisplay::instance().fillRect(0, 0, LCDDisplay::WIDTH, LCDDisplay::HEIGHT, 0);
}

Interface::~Interface()
{
	foreach(Page *page, d->pages)
		delete page;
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
		Page &currentPage = *d->pages.last();

		if(!noInterface)
			display.drawText(currentPage.title(), 0, 0);

		// Ensure our pages don't write over the info areas
		display.pushClip(QRect(0, INFO_MARGINS+1, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-2*INFO_MARGINS-1));
		currentPage.draw();
		display.popClip();
	}
}

void Interface::pushPage(Page *page)
{
	d->pages.append(page);
}
