#pragma once

#include "dptr.h"

#include <QObject>

class Media;
class QFileInfo;
class QUrl;

class TimeCode
{
public:
	TimeCode(unsigned int hour, unsigned int min, unsigned int sec)
	{
		time = (hour<<12)|((min&0x3F)<<6)|(sec&0x3F);
	}

	inline unsigned int hours() const { return time>>12; }
	inline unsigned int minutes() const { return (time>>6)&0x3F; }
	inline unsigned int seconds() const { return time&0x3F; }
private:
	unsigned int time;
};

class MediaMetaInfo
{
public:
	QString fileName;
	QString track;
	QString album;
	QString artist;
	QString tracknum;
	bool valid;
};

class MediaPlayer : public QObject
{
	Q_OBJECT

public:
	MediaPlayer();
	~MediaPlayer();

	MediaMetaInfo checkFileForMedia(const QFileInfo &fi) const;
	Media *mediaObject() const;
	TimeCode trackTime() const;

	static void startPlayer();
	static inline MediaPlayer &instance() { return *staticPlayer; }

public slots:
	void stop();

signals:
	void mediaChanged(Media *mediaObject);
	void trackFinished();

protected:
	friend class Media;
	friend class CDRipper;

	void playMedia(const QUrl &url, const QString &options, quint64 start, quint64 end);
	void setMediaObject(Media *mediaObject);

protected slots:
	void buttonPressed(int button);

private:
	friend class VLCThread;

	void signalNextTrack();

	DPtr<MediaPlayer> d;

	static QScopedPointer<MediaPlayer> staticPlayer;
};
