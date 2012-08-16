#include <cassert>
#include <iostream>
#include <QCoreApplication>

#include "picoLCD.h"

unsigned char displayBuffer[SCREEN_W*SCREEN_H];

using namespace std;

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

	/*drv_pLG_blit(displayBuffer, 0, 0, 256, 64);

	while(true)
	{
		int backlight;
		cin >> backlight;
		if(backlight == -1)
			break;
		cout << "Setting contrast to: " << backlight << '\n';
		drv_pLG_contrast(backlight);
	}*/

	qApp->exec();

	drv_pLG_close();
	if(freeApp)
		delete qApp;
	return 0;
}
