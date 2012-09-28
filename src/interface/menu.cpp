#include "interface/menu.h"
#include "interface/menumodel.h"
#include "lcddisplay.h"

struct Menu::Item::Private
{
	QString label;
};

Menu::Item::Item(const QString &name) : d(new Private())
{
	d->label = name;
}

Menu::Item::~Item()
{
	delete d;
}

const QString &Menu::Item::name() const
{
	return d->label;
}

////////////////////////////////////////////////////////////////////////////////

struct Menu::Private
{
	QString title;
	AbstractMenuItemModel *model;
	int scroll;
};

Menu::Menu(const QString &menuTitle) : d(new Private())
{
	d->title = menuTitle;
	d->model = new BasicMenuModel();
	d->scroll = 0;
}

Menu::~Menu()
{
	delete d->model;
	delete d;
}

void Menu::draw()
{
	static const unsigned int INDEX_WIDTH = 32;
	static const unsigned int SELECTION_Y1 = (LCDDisplay::HEIGHT/2)-7;
	static const unsigned int SELECTION_Y2 = (LCDDisplay::HEIGHT/2)+6;
	LCDDisplay &display = LCDDisplay::instance();
	AbstractMenuItemModel *mdl = model();

	// Draw UI elements
	display.fillRect(0, Interface::INFO_MARGINS+1, INDEX_WIDTH, LCDDisplay::HEIGHT-Interface::INFO_MARGINS-1, 1);
	display.fillRect(INDEX_WIDTH, Interface::INFO_MARGINS+1, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-Interface::INFO_MARGINS-1, 0);
	display.fillRect(INDEX_WIDTH, SELECTION_Y1, LCDDisplay::WIDTH, SELECTION_Y2, 1);

	// Draw items
	unsigned int y = SELECTION_Y1+1;
	for(unsigned int i = 0;i < mdl->count();++i)
	{
		const QString &label = mdl->item(i)->name();
		display.drawText(label, INDEX_WIDTH+1, y+d->scroll);
		y += 13;

		if(i == 0)
			display.drawText(label.left(1), INDEX_WIDTH/2, Interface::INFO_MARGINS+8, LCDDisplay::BIGFONT, LCDDisplay::ALIGN_CENTER);
	}
}

AbstractMenuItemModel *Menu::model() const
{
	return d->model;
}

QString Menu::title() const
{
	return d->title;
}

void Menu::mouseButtonPressed(Mouse::Button button)
{
}

void Menu::mouseMoved(qint8 x, qint8 y)
{
	d->scroll += y;
}

void Menu::setModel(AbstractMenuItemModel *model)
{
	if(!model)
		return;

	delete d->model;
	d->model = model;
}
