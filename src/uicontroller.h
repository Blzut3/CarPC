#pragma once

/**
 * Main logic controller for the interface.
 */
class UIController
{
public:
	static void startController();

protected:
	UIController();
	~UIController();

	void start();

private:
	struct Private;
	Private *d;
};
