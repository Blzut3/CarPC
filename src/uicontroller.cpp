#include "uicontroller.h"
#include "interface/interface.h"
#include "interface/menu.h"
#include "interface/menumodel.h"

#include <QStringList>

struct UIController::Private
{
	Interface interface;
	Menu *mainMenu;
};

UIController::UIController() : d(new Private())
{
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

void UIController::start()
{
	d->interface.draw();
}

void UIController::startController()
{
	UIController controller;

	controller.start();
}
