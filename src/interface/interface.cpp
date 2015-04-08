#include "interface/interface.h"
#include "interface/menu.h"
#include "lcddisplay.h"
#include "dbus.h"

#include <QIcon>
#include <QList>

DClass<Interface>
{
	QList<InterfacePage *> pages;

	double slidePos;
	double lastSlidePos;
	bool cdStatus;
	bool updateIndicators;
	bool updateStatus;
};

DPointered(Interface)

Interface::Interface(QObject *parent) : QObject(parent)
{
	LCDDisplay::instance().fillRect(0, 0, LCDDisplay::WIDTH, LCDDisplay::HEIGHT, 0);

	d->slidePos = d->lastSlidePos = 0;
	d->cdStatus = DBus::instance().cdInDrive();
	d->updateIndicators = d->updateStatus = true;

	connect(&DBus::instance(), SIGNAL(cdStatusChanged(bool)), SLOT(setCDStatus(bool)));
}

Interface::~Interface()
{
}

bool Interface::atRoot() const
{
	return d->pages.size() <= 1;
}

void Interface::draw(bool noInterface)
{
	LCDDisplay &display = LCDDisplay::instance();
	display.setOrigin(0, 0);

	if(!noInterface)
	{
		if(d->updateIndicators)
		{
			display.fillRect(0, INFO_MARGINS, LCDDisplay::WIDTH, INFO_MARGINS, 1);
			display.fillRect(0, 0, LCDDisplay::WIDTH, INFO_MARGINS-1, 0);

			if(d->cdStatus)
			{
				QImage cdicon(":/cdin.png");
				display.drawImage(cdicon, LCDDisplay::WIDTH-12, 0);
			}
		}

		if(d->updateStatus)
		{
			display.fillRect(0, LCDDisplay::HEIGHT-INFO_MARGINS, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-INFO_MARGINS, 1);
			display.fillRect(0, LCDDisplay::HEIGHT-INFO_MARGINS+1, LCDDisplay::WIDTH, LCDDisplay::HEIGHT, 0);

			display.drawText("Track 1", 0, LCDDisplay::HEIGHT-INFO_MARGINS+1);
			display.drawText("0:01:32", 256, LCDDisplay::HEIGHT-INFO_MARGINS+1, LCDDisplay::SMALLFONT, LCDDisplay::ALIGN_RIGHT);
		}
	}

	if(!d->pages.isEmpty())
	{
		InterfacePage &currentPage = *d->pages.last();

		if(d->updateIndicators)
			display.drawText(currentPage.title(), 0, 0);

		// Ensure our pages don't write over the info areas
		display.pushClip(QRect(0, INFO_MARGINS+1, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-2*INFO_MARGINS-1));

		if(qAbs(d->slidePos) >= 1.0/LCDDisplay::WIDTH)
		{
			if(d->pages.size() > 1)
			{
				InterfacePage &lastPage = *d->pages[d->pages.size()-2];
				lastPage.draw(false);
			}
			else
				display.fillRect(0, INFO_MARGINS+1, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-INFO_MARGINS-1, 0);
			display.setOrigin(d->slidePos*LCDDisplay::WIDTH, 0);
			currentPage.draw(true);
		}
		else
			currentPage.draw(d->lastSlidePos != d->slidePos);

		d->lastSlidePos = d->slidePos;

		display.popClip();
	}

	d->updateIndicators = d->updateStatus = false;
}

void Interface::pushPage(InterfacePage *page)
{
	d->pages.append(page);
}

InterfacePage *Interface::popPage()
{
	return d->pages.takeLast();
}

void Interface::setCDStatus(bool indrive)
{
	d->cdStatus = indrive;
	d->updateIndicators = true;
}

void Interface::setSlide(double pos)
{
	d->slidePos = pos;
}

double Interface::slide() const
{
	return d->slidePos;
}
