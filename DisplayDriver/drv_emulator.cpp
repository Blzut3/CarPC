#include "emulator/main.h"
#include "picoLCD.h"

#include <QApplication>

static int argc = 1;
static char arg1[11] = {'.','/','e','m','u','l','a','t','o','r',0};
static char* argv[1] = { arg1 };

static QApplication *app;
static EmulatorWindow *window;

extern "C" {
	int drv_pLG_start()
	{
		app = new QApplication(argc, argv);
		window = new EmulatorWindow();
		window->show();
	}

	int drv_pLG_close()
	{
		delete window;
		delete app;
	}

	int drv_pLG_contrast(int contrast)
	{
	}
	int drv_pLG_backlight(int backlight)
	{
	}

	void drv_pLG_blit(const unsigned char * const buffer, const unsigned int row, const unsigned int col, const unsigned int width, const unsigned int height)
	{
		window->blit(buffer, row, col, width, height);
	}
	int drv_pLG_gpi()
	{
	}
}
