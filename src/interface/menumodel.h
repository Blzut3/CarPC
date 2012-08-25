#pragma once

#include "interface/menu.h"

class QStringList;

class AbstractMenuItemModel
{
public:
	virtual ~AbstractMenuItemModel() {}

	virtual unsigned int count() const=0;
	virtual Menu::Item *item(unsigned int row) const=0;
};

class BasicMenuModel : public AbstractMenuItemModel
{
public:
	BasicMenuModel();
	~BasicMenuModel();

	void clear();
	unsigned int count() const;
	Menu::Item *item(unsigned int row) const;
	void setItems(const QStringList &list);

private:
	struct Private;
	Private *d;
};
