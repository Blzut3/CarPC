#include "interface/mainmenumodel.h"

#include <QScopedPointer>

enum { ITEM_PLAYMUSIC, ITEM_BLUETOOTH, ITEM_SETTINGS, NUM_FIXED_ITEMS };

DClass<MainMenuModel>
{
	QScopedPointer<Menu::Item> fixedItems[NUM_FIXED_ITEMS];
};

DPointeredNoCopy(MainMenuModel)

MainMenuModel::MainMenuModel(QObject *parent) : AbstractMenuItemModel(parent)
{
	d->fixedItems[ITEM_PLAYMUSIC].reset(new Menu::Item("Play Music"));
	d->fixedItems[ITEM_BLUETOOTH].reset(new Menu::Item("Manage Bluetooth"));
	d->fixedItems[ITEM_SETTINGS].reset(new Menu::Item("Settings"));
}

MainMenuModel::~MainMenuModel()
{
}

unsigned int MainMenuModel::count() const
{
	return 3;
}

Menu::Item *MainMenuModel::item(unsigned int row) const
{
	return d->fixedItems[row].data();
}
