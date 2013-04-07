#pragma once

#include <QObject>

class PulseAudio : public QObject
{
	Q_OBJECT

public:
	PulseAudio();
	~PulseAudio();

	static void startPulse();
	static inline PulseAudio &instance() { return *staticPulse; }

public slots:
	void setVolume(int volume, bool relative);

protected slots:
	void lcdButtonPressed(int button);

private:
	friend class PACallbacks;

	struct Private;
	Private *d;

	static PulseAudio *staticPulse;
};
