#include "media.h"
#include "mediaplayer.h"

#include <cstdlib>
#include <vlc/vlc.h>
#include <QDebug>
#include <QThread>
#include <QMutex>
#include <QUrl>

class VLCThread;

MediaPlayer *MediaPlayer::staticPlayer = NULL;

struct MediaPlayer::Private
{
public:
	QMutex vlcMutex;

	libvlc_instance_t *vlc;
	libvlc_media_player_t *mp;
	libvlc_media_t *media;

	VLCThread *thread;

	float watchPoint;
	Media *currentMediaObject;
};

class VLCThread : public QThread
{
public:
	VLCThread(MediaPlayer * const mp) : mp(mp)
	{
	}

	static void handlePositionChanged(const libvlc_event_t *event, void *data)
	{
		if(reinterpret_cast<VLCThread *>(data)->mp->d->watchPoint <= event->u.media_player_position_changed.new_position)
			reinterpret_cast<VLCThread *>(data)->mp->signalNextTrack();
		qDebug() << event->u.media_player_position_changed.new_position;
	}

	void run()
	{
		mp->d->vlc = libvlc_new(0, NULL);
		mp->d->mp = libvlc_media_player_new(mp->d->vlc);
		qDebug() << "VLC has started!";

		libvlc_event_manager_t *em = libvlc_media_player_event_manager(mp->d->mp);
		libvlc_event_attach(em, libvlc_MediaPlayerPositionChanged, handlePositionChanged, this);

		mp->d->vlcMutex.unlock();
		exec();
	}

private:
	MediaPlayer * const mp;
};

MediaPlayer::MediaPlayer() : d(new Private)
{
	d->vlcMutex.lock();

	qDebug() << "Starting VLC media player:" << libvlc_get_version();

	d->vlc = NULL;
	d->media = NULL;
	d->currentMediaObject = NULL;
	d->watchPoint = -1.0f;

	d->thread = new VLCThread(this);
	d->thread->start();
}

MediaPlayer::~MediaPlayer()
{
	d->thread->quit();
	d->thread->wait();

	libvlc_media_player_release(d->mp);
	libvlc_release(d->vlc);

	delete d->thread;
	delete d;
}

void MediaPlayer::startPlayer()
{
	staticPlayer = new MediaPlayer();
}

void MediaPlayer::stop()
{
	d->vlcMutex.lock();
	if(d->currentMediaObject)
	{
		d->currentMediaObject->stop();
		setMediaObject(NULL);
	}
	libvlc_media_player_stop(d->mp);
	d->vlcMutex.unlock();
}

void MediaPlayer::playMedia(const QUrl &url, const QString &options, float start, float end)
{
	d->vlcMutex.lock();

	if(d->media)
	{
		libvlc_media_release(d->media);
	}

	d->media = libvlc_media_new_location(d->vlc, url.toString().toAscii());
	d->watchPoint = end;
	if(!options.isEmpty())
		libvlc_media_add_option(d->media, options.toAscii());
	libvlc_media_player_set_media(d->mp, d->media);
	libvlc_media_player_play(d->mp);
	libvlc_media_player_set_position(d->mp, start);

	d->vlcMutex.unlock();
}

void MediaPlayer::setMediaObject(Media *mediaObject)
{
	if(d->currentMediaObject == mediaObject)
		return;

	if(d->currentMediaObject)
	{
		disconnect(d->currentMediaObject);
		d->currentMediaObject->stop();
		d->currentMediaObject = NULL;
		stop();
	}

	d->currentMediaObject = mediaObject;
	if(d->currentMediaObject)
	{
		d->currentMediaObject->connect(this, SIGNAL(trackFinished()), SLOT(finished()));
	}
}

void MediaPlayer::signalNextTrack()
{
	emit trackFinished();
}
