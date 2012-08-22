#pragma once

#include <QObject>

class QImage;

class LCDDisplay : public QObject
{
	Q_OBJECT

public:
	LCDDisplay();
	~LCDDisplay();

	void drawImage(const QImage &image, unsigned int x, unsigned int y);
	void fillRect(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, bool color);

	static LCDDisplay &instance();
	static void startDisplay();

public slots:
	void update();

protected:
	void makeDirty(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2);

private:
	struct Private;
	Private *d;
};
