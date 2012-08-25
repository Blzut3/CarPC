#include <cassert>
#include <QApplication>
#include <QTimer>

#include "uicontroller.h"
#include "lcddisplay.h"
#include "picoLCD.h"

int main(int argc, char* argv[])
{
	bool freeApp = false;
	drv_pLG_start();
	if(!qApp)
	{
		freeApp = true;
		QApplication *app = new QApplication(argc, argv, false);
	}
	assert(qApp);

	{
		LCDDisplay::startDisplay();
		UIController::startController();

		qApp->exec();
	}

	drv_pLG_close();
	if(freeApp)
		delete qApp;
	return 0;
}
