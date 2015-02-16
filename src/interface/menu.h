#pragma once

#include <QObject>

#include "dptr.h"
#include "mouse.h"
#include "interface/interface.h"

class AbstractMenuItemModel;

/**
 * Defines a menu within the interface. Provides a list of options to pick from
 * handling large collections.
 */
class Menu : public QObject, public Interface::Page
{
	Q_OBJECT

public:
	class Item
	{
	public:
		Item(const QString &name);

		const QString &name() const;

	private:
		DPtr<Item> d;
	};

	Menu(const QString &menuTitle);
	~Menu();

	void draw();
	AbstractMenuItemModel *model() const;
	void mouseButtonPressed(Mouse::Button button);
	void mouseMoved(qint8 x, qint8 y);
	void tick();
	QString title() const;
	void setModel(AbstractMenuItemModel *model);

signals:
	void itemSelected(const Menu::Item &item);

protected:
	unsigned int getSelected() const;

private:
	DPtr<Menu> d;
};
