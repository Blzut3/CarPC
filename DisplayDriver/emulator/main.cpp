#include "emulator/main.h"
#include "picoLCD.h"

#include <QImage>
#include <QPainter>

class Emulator::EmulatorPrivate
{
public:
	uchar buffer[SCREEN_W*SCREEN_H];
};

Emulator::Emulator(QWidget *parent) : QWidget(parent)
{
	d = new EmulatorPrivate;
	memset(d->buffer, 0, SCREEN_W*SCREEN_H);
}

Emulator::~Emulator()
{
	delete d;
}

void Emulator::blit(const uchar *buf, unsigned int x, unsigned int y, unsigned int w, unsigned int h)
{
	for (unsigned int r = y; r < y + h; r++) {
		memcpy(d->buffer + r*SCREEN_W + x, buf + r*SCREEN_W + x, w);
    }
	repaint();
}

void Emulator::paintEvent(QPaintEvent *event)
{
	QPainter painter(this);
	QImage image(d->buffer, SCREEN_W, SCREEN_H, SCREEN_W, QImage::Format_Indexed8);
	image.setNumColors(2);
	image.setColor(0, qRgb(127, 203, 229));
	image.setColor(1, qRgb(0, 102, 202));
	painter.drawImage(QRect(QPoint(0,0), size()), image);
}

////////////////////////////////////////////////////////////////////////////////

class EmulatorWindow::EmulatorWindowPrivate
{
public:
	Emulator *central;
};

EmulatorWindow::EmulatorWindow()
{
	d = new EmulatorWindowPrivate;

	d->central = new Emulator(this);
	d->central->setMaximumSize(512, 128);
	d->central->setMinimumSize(512, 128);

	setCentralWidget(d->central);
}

EmulatorWindow::~EmulatorWindow()
{
	delete d;
}

void EmulatorWindow::blit(const uchar *buf, unsigned int x, unsigned int y, unsigned int w, unsigned int h)
{
	d->central->blit(buf, x, y, w, h);
}
