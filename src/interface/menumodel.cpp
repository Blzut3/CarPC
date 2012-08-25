#include "interface/menumodel.h"

#include <QList>
#include <QStringList>

struct BasicMenuModel::Private
{
	QList<Menu::Item *> items;
};

BasicMenuModel::BasicMenuModel() : d(new Private())
{
}

BasicMenuModel::~BasicMenuModel()
{
	clear();
	delete d;
}

void BasicMenuModel::clear()
{
	foreach(Menu::Item *item, d->items)
		delete item;
	d->items.clear();
}

unsigned int BasicMenuModel::count() const
{
	return d->items.size();
}

Menu::Item *BasicMenuModel::item(unsigned int row) const
{
	return d->items[row];
}

void BasicMenuModel::setItems(const QStringList &list)
{
	clear();
	foreach(const QString &str, list)
		d->items.append(new Menu::Item(str));
}
