#pragma once

class QString;

class MediaPlayer
{
public:
	MediaPlayer();
	~MediaPlayer();

	static void startPlayer();
	static inline MediaPlayer &instance() { return *staticPlayer; }

protected:
	friend class Media;
	friend class CDRipper;

	void playMedia(const QString &url, const QString &options, float start, float end);

private:
	friend class VLCThread;

	struct Private;
	Private *d;

	static MediaPlayer *staticPlayer;
};
