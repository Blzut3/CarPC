#pragma once

#include "dptr.h"
#include <QObject>

class QString;

class InterfacePage : public QObject
{
	Q_OBJECT

public:
	using QObject::QObject;
	virtual ~InterfacePage() {}

	virtual void draw()=0;
	virtual void inputPadSwipe(int velx, int vely) {}
	virtual QString title() const=0;
};

/**
 * Interface manager. Keeps track of the stack and serves as a starting point
 * for drawing. Also handles drawing info above and below the pages.
 */
class Interface : public QObject
{
	Q_OBJECT

public:
	static const unsigned int INFO_MARGINS = 13;

	Interface(QObject *parent=nullptr);
	~Interface();

	void draw(bool noInterface=false);
	void pushPage(InterfacePage *page);

private:
	DPtr<Interface> d;
};
