#include "cdripper.h"
#include "dbus/device.h"
#include "mediaplayer.h"

#include <QDebug>
#include <QProcess>
#include <QTextStream>
#include <QUrl>

enum RipState
{
	// First stage. Rip without paranoia so that we can play the disc.
	RIP_QUICK,

	// Second stage. Rip with paranoia for storage into database.
	RIP_PARANOIA,

	// Third stage, encoding
	RIP_OPUS,

	// Forth stage, committing
	RIP_COMMIT,

	// If QUICK or PARANOIA stage fails, go to this state where we just tell VLC to play the disc.
	RIP_FAIL
};

struct CDRipper::Private
{
public:
	MediaDevice *dev;
	CDMedia *media;

	RipState state;
	QProcess cdparanoia;
};

CDRipper::CDRipper(MediaDevice *dev) : d(new Private())
{
	d->dev = dev;
	dev->reference(this, SLOT(discRemoved()));

	d->media = new CDMedia(this);

	connect(&d->cdparanoia, SIGNAL(readyReadStandardError()), SLOT(paranoiaProgress()));
	connect(&d->cdparanoia, SIGNAL(finished(int, QProcess::ExitStatus)), SLOT(paranoiaFinished(int, QProcess::ExitStatus)));
	d->state = RIP_QUICK;

	startRip();
}

CDRipper::~CDRipper()
{
	qDebug() << "Destroying CDRipper";

	if(d->cdparanoia.state() == QProcess::Running)
		d->cdparanoia.terminate();

	delete d->media;
	delete d;
}

void CDRipper::discRemoved()
{
	if(d->cdparanoia.state() == QProcess::Running)
	{
		d->state = RIP_FAIL;
		d->cdparanoia.terminate();
	}

	d->dev->release(this);

	delete this;
}

void CDRipper::startRip()
{
	// Ensure we want to do a rip
	if(d->state != RIP_QUICK && d->state != RIP_PARANOIA)
		return;

	QStringList params;
	params << "-e";

	if(d->state == RIP_QUICK)
		params << "-Y";

	params << d->dev->discTimeCodes();
	params << QString("/tmp/%1%2.wav").arg(d->dev->discInfo().discid).arg(d->state == RIP_PARANOIA ? "paranoia" : "");

	qDebug() << "Ripping params:" << params;
	d->cdparanoia.start("cdparanoia", params, QIODevice::ReadOnly);
}

void CDRipper::paranoiaFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
	qDebug() << "Rip finished:" << exitCode << exitStatus;

	if(exitStatus == QProcess::CrashExit || exitCode != 0)
	{
		d->state = RIP_FAIL;
		return;
	}

	if(d->state == RIP_QUICK)
	{
		d->state = RIP_PARANOIA;
		startRip();
	}
	else
	{
		d->state = RIP_OPUS;
	}
}

void CDRipper::paranoiaProgress()
{
	QByteArray data = d->cdparanoia.readAllStandardError();
	if(data[0] != '#' || data[1] != '#')
		return;

	const MediaDevice::AudioDiscInfo &discInfo = d->dev->discInfo();
	QTextStream stream(data);
	QStringList lines;
	while(!stream.atEnd())
		lines << stream.readLine();

	foreach(QString line, lines)
	{
		stream.setString(&line, QIODevice::ReadOnly);
		int type, sector;
		QString name;

		stream.seek(4);
		stream >> type >> name;
		stream.skipWhiteSpace();
		stream.read(1);
		stream >> sector;

		if(type == -2)
		{
			sector /= 1176;
			//qDebug() << "Progress: " << double(sector)/discInfo.lastSector;

			// Start playing after we made some arbitrary amount of progress
			if(sector*1000/discInfo.lastSector >= 4 && !d->media->isPlaying())
				d->media->play();
		}
	}
}

//------------------------------------------------------------------------------

struct CDMedia::Private
{
public:
	CDRipper *ripper;
};

CDMedia::CDMedia(CDRipper *ripper) : Media(), d(new Private())
{
	d->ripper = ripper;
}

CDMedia::~CDMedia()
{
	qDebug() << "Destroying CDMedia";
	delete d;
}

void CDMedia::play()
{
	const MediaDevice::AudioDiscInfo &discInfo = d->ripper->d->dev->discInfo();

	QString urlString = QString("file:///tmp/%1.wav").arg(discInfo.discid);

	doPlay(QUrl(urlString), "", 0.0, 1.0);
}

void CDMedia::finish()
{
	if(d->ripper->d->state == RIP_FAIL)
	{
	}

	emit finished();
}
