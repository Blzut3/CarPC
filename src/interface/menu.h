#pragma once

#include "interface/interface.h"

/**
 * Defines a menu within the interface. Provides a list of options to pick from
 * handling large collections.
 */
class Menu : public Interface::Page
{
public:
	void draw();
	QString title() const;
};
