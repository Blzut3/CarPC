#pragma once

class MediaPlayer
{
public:
	MediaPlayer();
	~MediaPlayer();

private:
	friend class VLCThread;

	struct Private;
	Private *d;
};
