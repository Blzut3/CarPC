#include <cassert>
#include <QCoreApplication>
#include <QTimer>

#include "interface/interface.h"
#include "lcddisplay.h"
#include "picoLCD.h"

int main(int argc, char* argv[])
{
	bool freeApp = false;
	drv_pLG_start();
	if(!qApp)
	{
		freeApp = true;
		QCoreApplication *app = new QCoreApplication(argc, argv);
	}
	assert(qApp);

	{
		LCDDisplay::startDisplay();
		Interface interface;
		interface.draw();

		qApp->exec();
	}

	drv_pLG_close();
	if(freeApp)
		delete qApp;
	return 0;
}
