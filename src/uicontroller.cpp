#include "lcddisplay.h"
#include "mouse.h"
#include "uicontroller.h"
#include "interface/interface.h"
#include "interface/menu.h"
#include "interface/menumodel.h"

#include <QDebug>
#include <QStringList>

UIController *UIController::staticInstance;

struct UIController::Private
{
	Private() : mouse("/dev/input/mice") {}

	Interface interface;
	Menu *mainMenu;
	Mouse mouse;
};

UIController::UIController() : d(new Private())
{
	connect(&LCDDisplay::instance(), SIGNAL(vsync()), SLOT(doAnimations()));

	d->mainMenu = new Menu(QObject::tr("Main Menu"));

	QStringList mainMenuItems;
	mainMenuItems << "Play Music"
		<< "Manage Bluetooth"
		<< "Settings";
	BasicMenuModel *model = new BasicMenuModel();
	model->setItems(mainMenuItems);
	d->mainMenu->setModel(model);

	d->interface.pushPage(d->mainMenu);
}

UIController::~UIController()
{
}

void UIController::doAnimations()
{
	if(d->mouse.hasMouseMoved())
	{
		quint8 x = d->mouse.axisRate(Mouse::AXIS_X);
		quint8 y = d->mouse.axisRate(Mouse::AXIS_Y);
		d->mainMenu->mouseMoved(x, y);
	}
	d->mainMenu->tick();

	d->interface.draw(true);
}

void UIController::start()
{
	d->interface.draw();
}

void UIController::startController()
{
	staticInstance = new UIController();

	staticInstance->start();
}
