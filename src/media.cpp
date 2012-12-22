#include "media.h"
#include "mediaplayer.h"

#include <QFile>

struct Media::Private
{
public:
	bool playing;
};

Media::Media(const QFile &file) : d(new Private())
{
	d->playing = false;
}

Media::Media() : d(new Private())
{
}

Media::~Media()
{
	if(d->playing)
	{
		MediaPlayer::instance().stop();
		// If for some reason this doesn't stop the media object, please do so
		if(d->playing)
			stop();
	}
	delete d;
}

bool Media::isPlaying() const
{
	return d->playing;
}

void Media::doPlay(const QUrl &url, const QString &options, float start, float end)
{
	d->playing = true;

	MediaPlayer::instance().setMediaObject(this);
	MediaPlayer::instance().playMedia(url, options, start, end);
}

void Media::play()
{
}

void Media::stop()
{
	d->playing = false;
}

void Media::finish()
{
	emit finished();
}

void Media::starve()
{
	emit starved();
}
