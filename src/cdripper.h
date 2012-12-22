#pragma once

#include <QObject>

class MediaDevice;

class CDRipper : public QObject
{
	Q_OBJECT

public:
	CDRipper(MediaDevice *dev);
	~CDRipper();

public slots:
	void discRemoved();

protected:
	void startRip();

protected slots:
	void paranoiaFinished(int);
	void paranoiaProgress();

private:
	struct Private;
	Private *d;
};
