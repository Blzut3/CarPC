#pragma once

#include <QObject>

class QDBusObjectPath;

class DBus : public QObject
{
	Q_OBJECT

public:
	DBus();
	~DBus();

public slots:
	void checkEjectableDrive(const QDBusObjectPath &device);
	bool deviceAdded(const QDBusObjectPath &device);
	void deviceRemoved(const QDBusObjectPath &device);

private:
	struct Private;
	Private *d;
};
