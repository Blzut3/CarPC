#include "lcddisplay.h"
#include "picoLCD.h"

#include <cassert>
#include <QDebug>
#include <QImage>
#include <QFont>
#include <QFontMetrics>
#include <QPainter>
#include <QTimer>

#define TARGET_FRAMERATE 8

struct LCDDisplay::Private
{
	QFont font[2];
	QTimer refresher;

	unsigned short dirtyx1, dirtyx2, dirtyy1, dirtyy2;
};

LCDDisplay *LCDDisplay::staticInstance = NULL;
static unsigned char buffer[LCDDisplay::WIDTH*LCDDisplay::HEIGHT];

LCDDisplay::LCDDisplay() : d(new Private())
{
	assert(LCDDisplay::WIDTH == SCREEN_W && LCDDisplay::HEIGHT == SCREEN_H);

	d->font[0] = QFont("Helvetica", 12, QFont::Bold);
	d->font[0].setCapitalization(QFont::SmallCaps);
	d->font[1] = QFont("Times", 24, QFont::Bold);
	d->font[1].setCapitalization(QFont::SmallCaps);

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

void LCDDisplay::drawImage(const QImage &source, unsigned int x, unsigned int y, bool masked)
{
	QImage image(source);

	// Ensure 1bpp
	if(image.format() != QImage::Format_Mono)
		image.convertToFormat(QImage::Format_Mono);

	unsigned char* rowStart = &buffer[(y*WIDTH)+x];
	unsigned char* out = rowStart;
	const unsigned int w = image.width();
	const unsigned int h = image.height();

	makeDirty(x, y, x+w, y+h);

	for(y = 0;y < h;++y)
	{
		const uchar* line = image.scanLine(y);
		for(x = 0;x < w;x += 8)
		{
			unsigned char value = *line++;
			if(w-x < 8)
				value >>= 8-(w-x);

			if(masked)
			{
				for(unsigned short i = qMin<unsigned short>(8, w-x);i-- > 0;)
				{
					if((value>>i)&1)
						++out;
					else
						*out++ ^= 1;
				}
			}
			else
			{
				for(unsigned short i = qMin<unsigned short>(8, w-x);i-- > 0;)
					*out++ = !((value>>i)&1);
			}
		}
		out = (rowStart += WIDTH);
	}
}

void LCDDisplay::drawText(const QString &text, unsigned int x, unsigned int y, FontType fontType, TextAlignment align)
{
	QFontMetrics metrics(d->font[fontType]);

	const unsigned int width = metrics.boundingRect(text).width();
	const unsigned int height = d->font[fontType].pointSize();

	QImage image(width, height, QImage::Format_Mono);
	image.fill(qRgb(255, 255, 255));

	QPainter painter(&image);
	painter.setFont(d->font[fontType]);
	painter.drawText(0, height, text);

	switch(align)
	{
		default: break;
		case ALIGN_RIGHT:
			x -= width;
			break;
		case ALIGN_CENTER:
			x -= width/2;
			break;
	}

	drawImage(image, x, y, true);
}

void LCDDisplay::fillRect(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, bool color)
{
	if(x1 >= WIDTH)
		x1 = WIDTH-1;
	if(y1 >= HEIGHT)
		y1 = HEIGHT-1;
	if(x2 >= WIDTH)
		x2 = WIDTH-1;
	if(y2 >= HEIGHT)
		y2 = HEIGHT-1;

	makeDirty(x1, y1, x2, y2);

	unsigned char* rowStart = &buffer[(y1*WIDTH)+x1];
	for(unsigned int y = y2-y1+1;y-- > 0;)
	{
		memset(rowStart, color, x2-x1);
		rowStart += WIDTH;
	}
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
	staticInstance = new LCDDisplay();
}

void LCDDisplay::update()
{
	// Check to see if there has been anything drawn
	if((d->dirtyx1|d->dirtyx2|d->dirtyy1|d->dirtyy2) == 0)
		return;

	drv_pLG_blit(buffer, d->dirtyx1, d->dirtyy1, d->dirtyx2-d->dirtyx1, d->dirtyy2-d->dirtyy1);

	d->dirtyx1 = d->dirtyx2 = d->dirtyy1 = d->dirtyy2 = 0;
}
