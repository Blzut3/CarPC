#pragma once

#include <QObject>

class QFile;

class Media : public QObject
{
	Q_OBJECT

public:
	Media(const QFile &file);
	virtual ~Media();

public slots:
	virtual void play();
	virtual void stop();

signals:
	void finished();
	void starved();

private:
	struct Private;
	Private *d;
};
