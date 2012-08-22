#include <cassert>
#include <QCoreApplication>
#include <QTimer>

#include "display.h"
#include "picoLCD.h"

unsigned char displayBuffer[SCREEN_W*SCREEN_H];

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
		Display::startDisplay();

		qApp->exec();
	}

	drv_pLG_close();
	if(freeApp)
		delete qApp;
	return 0;
}
