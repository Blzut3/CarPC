#pragma once

#include <QObject>

class Media;
class QUrl;

class MediaPlayer : public QObject
{
	Q_OBJECT

public:
	MediaPlayer();
	~MediaPlayer();

	static void startPlayer();
	static inline MediaPlayer &instance() { return *staticPlayer; }

public slots:
	void stop();

signals:
	void trackFinished();

protected:
	friend class Media;
	friend class CDRipper;

	void playMedia(const QUrl &url, const QString &options, float start, float end);
	void setMediaObject(Media *mediaObject);

private:
	friend class VLCThread;

	void signalNextTrack();

	struct Private;
	Private *d;

	static MediaPlayer *staticPlayer;
};
