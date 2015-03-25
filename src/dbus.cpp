#include "dbus.h"
#include "udisksinterface.h"
#include "dbus/device.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDebug>
#include <QSet>

using namespace org::freedesktop;

DClass<DBus>
{
public:
	UDisks *udisks;

	QHash<QString, MediaDevice *> activeDevices;
	QSet<QString> ejectableSet;
};

DPointered(DBus)

DBus::DBus()
{
	d->udisks = new UDisks("org.freedesktop.UDisks", "/org/freedesktop/UDisks", QDBusConnection::systemBus(), this);
	QDBusPendingReply<QList<QDBusObjectPath> > enumeration = d->udisks->EnumerateDevices();

	connect(d->udisks, SIGNAL(DeviceAdded(const QDBusObjectPath &)), SLOT(deviceAdded(const QDBusObjectPath &)));
	connect(d->udisks, SIGNAL(DeviceRemoved(const QDBusObjectPath &)), SLOT(deviceRemoved(const QDBusObjectPath &)));
	connect(d->udisks, SIGNAL(DeviceChanged(const QDBusObjectPath &)), SLOT(checkEjectableDrive(const QDBusObjectPath &)));
	qDebug() << "DBus ready!" << d->udisks->daemonVersion();

	enumeration.waitForFinished();
	foreach(const QDBusObjectPath &path, enumeration.value())
	{
		if(deviceAdded(path))
		{
			// Handle CD drive
			qDebug() << "Device is CD drive.";
			d->ejectableSet.insert(path.path());
		}
	}
}

DBus::~DBus()
{
	// Release our media devices!
	QHash<QString, MediaDevice *>::iterator iter = d->activeDevices.begin();
	while(iter != d->activeDevices.end())
	{
		delete *iter;
		++iter;
	}

	delete d->udisks;
}

void DBus::checkEjectableDrive(const QDBusObjectPath &device)
{
	// Do CD Drive Stuff
	if(!d->ejectableSet.contains(device.path()))
		return;

	deviceAdded(device);
}

bool DBus::deviceAdded(const QDBusObjectPath &device)
{
	bool retEjectable = false;
	MediaDevice *dev = NULL;

	try
	{
		dev = new MediaDevice(device);
		retEjectable = dev->isEjectable();
	}
	catch(bool isEjectable)
	{
		qDebug() << "Device" << device.path() << "rejected!";
		retEjectable = isEjectable;
	}

	if(dev)
	{
		d->activeDevices.insert(device.path(), dev);
	}

	return retEjectable;
}

void DBus::deviceRemoved(const QDBusObjectPath &device)
{
	if(d->ejectableSet.contains(device.path()))
		d->ejectableSet.remove(device.path());

	if(d->activeDevices.contains(device.path()))
	{
		MediaDevice *dev = d->activeDevices.take(device.path());
		dev->remove();
	}
}
