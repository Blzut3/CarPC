#include "lcddisplay.h"
#include "picoLCD.h"

#include <QDebug>
#include <QImage>
#include <QTimer>

#define TARGET_FRAMERATE 8

struct LCDDisplay::Private
{
	QTimer refresher;

	unsigned short dirtyx1, dirtyx2, dirtyy1, dirtyy2;
};

static LCDDisplay *instance;
static unsigned char buffer[SCREEN_W*SCREEN_H];

LCDDisplay::LCDDisplay()
{
	d = new Private();

	connect(&d->refresher, SIGNAL(timeout()), SLOT(update()));
	d->refresher.setInterval(1000/TARGET_FRAMERATE);
	d->refresher.start();

	d->dirtyx1 = d->dirtyx2 = d->dirtyy1 = d->dirtyy2 = 0;

	QImage logo(":/logo.png");
	drawImage(logo, 0, 0);
}

LCDDisplay::~LCDDisplay()
{
	delete d;
}

void LCDDisplay::drawImage(const QImage &source, unsigned int x, unsigned int y)
{
	QImage image(source);

	// Ensure 1bpp
	if(image.format() != QImage::Format_Mono)
		image.convertToFormat(QImage::Format_Mono);

	unsigned char* rowStart = &buffer[(y*SCREEN_W)+x];
	unsigned char* out = rowStart;
	const unsigned int w = image.width();
	const unsigned int h = image.height();

	makeDirty(x, y, x+w, y+h);

	for(y = 0;y < h;++y)
	{
		const uchar* line = image.scanLine(y);
		for(x = 0;x < w;x += 8)
		{
			for(unsigned short i = qMin<unsigned short>(8, w-x);i-- > 0;)
				*out++ = ((*line)>>i)&1;
			++line;
		}
		out = (rowStart += SCREEN_W);
	}
}

void LCDDisplay::fillRect(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, bool color)
{
	makeDirty(x1, y1, x2, y2);

	unsigned char* rowStart = &buffer[(y1*SCREEN_W)+x1];
	for(unsigned int y = y2-y1;y-- > 0;)
	{
		memset(rowStart, color, x2-x1);
		rowStart += SCREEN_W;
	}
}

LCDDisplay &LCDDisplay::instance()
{
	return *::instance;
}

void LCDDisplay::makeDirty(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2)
{
	d->dirtyx1 = qMin(x1, d->dirtyx1);
	d->dirtyx2 = qMax(x2, d->dirtyx2);

	d->dirtyy1 = qMin(y1, d->dirtyy1);
	d->dirtyy2 = qMax(y2, d->dirtyy2);
}

void LCDDisplay::startDisplay()
{
	::instance = new LCDDisplay();
}

void LCDDisplay::update()
{
	// Check to see if there has been anything drawn
	if(d->dirtyx1 == d->dirtyx2 || d->dirtyy1 == d->dirtyy2)
		return;

	drv_pLG_blit(buffer, d->dirtyx1, d->dirtyy1, d->dirtyx2-d->dirtyx1, d->dirtyy2-d->dirtyy1);

	d->dirtyx1 = d->dirtyx2 = d->dirtyy1 = d->dirtyy2 = 0;
}
