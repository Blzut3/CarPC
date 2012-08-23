#include "interface/menu.h"
#include "lcddisplay.h"

void Menu::draw()
{
	static const unsigned int INDEX_WIDTH = 32;
	static const unsigned int SELECTION_Y1 = (LCDDisplay::HEIGHT/2)-6;
	static const unsigned int SELECTION_Y2 = (LCDDisplay::HEIGHT/2)+6;

	LCDDisplay &display = LCDDisplay::instance();
	display.fillRect(0, Interface::INFO_MARGINS+1, INDEX_WIDTH, LCDDisplay::HEIGHT-Interface::INFO_MARGINS-1, 1);
	display.fillRect(INDEX_WIDTH, SELECTION_Y1, LCDDisplay::WIDTH, SELECTION_Y2, 1);

	display.drawText("W", INDEX_WIDTH/2, Interface::INFO_MARGINS+8, LCDDisplay::BIGFONT, LCDDisplay::ALIGN_CENTER);
}

QString Menu::title() const
{
	return "Main Menu";
}
