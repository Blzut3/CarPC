#include "interface/playerpage.h"
#include "lcddisplay.h"
#include "mediaplayer.h"

#include <QDebug>
#include <QString>

DClass<PlayerPage>
{
public:
	Media *mediaObject;

	bool metaUpdated;
	QString location;
	QString track;
};

DPointered(PlayerPage)

PlayerPage::PlayerPage(QObject *parent) : InterfacePage(parent)
{
	d->mediaObject = NULL;
	d->metaUpdated = false;

	MediaPlayer &mp = MediaPlayer::instance();
	connect(&mp, SIGNAL(mediaChanged(Media *)), SLOT(mediaChanged(Media *)));
}

PlayerPage::~PlayerPage()
{
	if(d->mediaObject)
		d->mediaObject->dereference();
}

void PlayerPage::draw(bool fullupdate)
{
	LCDDisplay &display = LCDDisplay::instance();

	if(fullupdate)
		d->metaUpdated = true;

	if(d->metaUpdated)
	{
		d->metaUpdated = false;

		qDebug() << d->location;
		display.fillRect(0, Interface::INFO_MARGINS+1, LCDDisplay::WIDTH, LCDDisplay::HEIGHT-Interface::INFO_MARGINS-1, 0);
		display.drawText(d->location, 0, 14);
		display.drawText(d->track, 0, 27, LCDDisplay::BIGFONT);
	}

	if(d->mediaObject)
	{
		MediaPlayer &mp = MediaPlayer::instance();
		TimeCode tc = mp.trackTime();
		display.fillRect(140, Interface::INFO_MARGINS+1, LCDDisplay::WIDTH, Interface::INFO_MARGINS+13, 0);
		display.drawText(QString("%1:%2:%3").arg(tc.hours(), 1, 10, QChar('0')).arg(tc.minutes(), 2, 10, QChar('0')).arg(tc.seconds(), 2, 10, QChar('0')), 256, 14, LCDDisplay::SMALLFONT, LCDDisplay::ALIGN_RIGHT);
	}
}

void PlayerPage::mediaChanged(Media *mediaObject)
{
	if(d->mediaObject)
		d->mediaObject->dereference();

	d->mediaObject = mediaObject;
	if(d->mediaObject)
	{
		mediaObject->reference();
		connect(mediaObject, SIGNAL(metaChanged(Media::MetaInformation)), SLOT(updateMeta(Media::MetaInformation)));

		d->metaUpdated = true;
		d->location = mediaObject->getMeta(Media::LOCATION).toString();
		d->track = mediaObject->getMeta(Media::TRACK).toString();
	}
	else
	{
		d->metaUpdated = true;
		d->location = QString();
		d->track = QString();
	}
}

QString PlayerPage::title() const
{
	return "Now Playing";
}

void PlayerPage::updateMeta(Media::MetaInformation meta)
{
	d->metaUpdated = true;
	switch(meta)
	{
		default: break;
		case Media::LOCATION:
			d->location = d->mediaObject->getMeta(meta).toString();
			break;
		case Media::TRACK:
			d->track = d->mediaObject->getMeta(meta).toString();
			break;
	}
}
