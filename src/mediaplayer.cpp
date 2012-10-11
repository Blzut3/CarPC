#include "mediaplayer.h"

#include <cstdlib>
#include <vlc/vlc.h>
#include <QDebug>
#include <QThread>

class VLCThread;

struct MediaPlayer::Private
{
public:
	libvlc_instance_t *vlc;
	libvlc_media_player_t *mp;

	VLCThread *thread;
};

class VLCThread : public QThread
{
public:
	VLCThread(MediaPlayer * const mp) : mp(mp)
	{
	}

	void run()
	{
		mp->d->vlc = libvlc_new(0, NULL);
		mp->d->mp = libvlc_media_player_new(mp->d->vlc);
		qDebug() << "VLC has started!";

		exec();
	}

private:
	MediaPlayer * const mp;
};

MediaPlayer::MediaPlayer() : d(new Private)
{
	qDebug() << "Starting VLC media player:" << libvlc_get_version();

	d->vlc = NULL;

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
