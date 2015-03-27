#include "lcddisplay.h"
#include "mouse.h"
#include "uicontroller.h"
#include "interface/interface.h"
#include "interface/mainmenumodel.h"
#include "interface/menu.h"
#include "interface/menumodel.h"
#include "interface/playerpage.h"

#include <QDebug>
#include <QStringList>

QScopedPointer<UIController> UIController::staticInstance;

DClass<UIController>
{
	Private() : mouse("/dev/input/mice") {}

	Interface interface;
	Menu *mainMenu;
	PlayerPage *playerPage;
	Mouse mouse;
};

DPointeredNoCopy(UIController)

UIController::UIController()
{
	connect(&LCDDisplay::instance(), SIGNAL(vsync()), SLOT(doAnimations()));

	d->mainMenu = new Menu(QObject::tr("Main Menu"), this);
	MainMenuModel *model = new MainMenuModel();
	d->mainMenu->setModel(model);

	d->interface.pushPage(d->mainMenu);

	d->playerPage = new PlayerPage(this);
	//d->interface.pushPage(d->playerPage);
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
	staticInstance.reset(new UIController());

	staticInstance->start();
}
