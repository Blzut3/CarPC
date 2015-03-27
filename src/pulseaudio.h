#pragma once

#include "dptr.h"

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

	DPtr<PulseAudio> d;

	static QScopedPointer<PulseAudio> staticPulse;
};
