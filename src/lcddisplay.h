#pragma once

#include <QObject>

class QImage;

/**
 * Display buffer handler. Manages the content of the LCD and tells the driver
 * where pixels have changed.
 *
 * There should only be one instance of this class which can be retrieved by
 * LCDDisplay::instance().
 */
class LCDDisplay : public QObject
{
	Q_OBJECT

public:
	static const unsigned int WIDTH = 256;
	static const unsigned int HEIGHT = 64;

	enum TextAlignment
	{
		ALIGN_LEFT,
		ALIGN_RIGHT,
		ALIGN_CENTER
	};

	enum FontType
	{
		SMALLFONT,
		BIGFONT
	};

	LCDDisplay();
	~LCDDisplay();

	void drawImage(const QImage &image, unsigned int x, unsigned int y, bool masked=false);
	void drawText(const QString &text, unsigned int x, unsigned int y, FontType fontType=SMALLFONT, TextAlignment align=ALIGN_LEFT);
	void fillRect(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, bool color);

	static inline LCDDisplay &instance() { return *staticInstance; }
	static void startDisplay();

public slots:
	void update();

protected:
	void makeDirty(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2);

private:
	static LCDDisplay *staticInstance;

	struct Private;
	Private *d;
};
