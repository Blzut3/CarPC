#include "mediaplayer.h"

#include <cstdlib>
#include <vlc/vlc.h>
#include <QDebug>
#include <QThread>
#include <QMutex>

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
};

class VLCThread : public QThread
{
public:
	VLCThread(MediaPlayer * const mp) : mp(mp)
	{
	}

	static void handlePositionChanged(const libvlc_event_t *event, void *data)
	{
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

void MediaPlayer::playMedia(const QString &url, const QString &options, float start, float end)
{
	d->vlcMutex.lock();

	if(d->media)
	{
		libvlc_media_release(d->media);
	}

	d->media = libvlc_media_new_location(d->vlc, url.toAscii());
	if(!options.isEmpty())
		libvlc_media_add_option(d->media, options.toAscii());
	libvlc_media_player_set_media(d->mp, d->media);
	libvlc_media_player_play(d->mp);
	libvlc_media_player_set_position(d->mp, start);

	d->vlcMutex.unlock();
}
