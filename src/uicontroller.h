#pragma once

#include <QObject>

/**
 * Main logic controller for the interface.
 */
class UIController : public QObject
{
	Q_OBJECT

public:
	static UIController &instance() { return *staticInstance; }
	static void startController();

public slots:
	void doAnimations();

protected:
	UIController();
	~UIController();

	void start();

private:
	static UIController *staticInstance;

	struct Private;
	Private *d;
};
