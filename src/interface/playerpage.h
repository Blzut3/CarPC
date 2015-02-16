#pragma once

#include "dptr.h"
#include "media.h"
#include "interface/interface.h"

#include <QObject>

/**
 * Main page.  Displays the current playing track and what not.
 */
class PlayerPage : public QObject, public Interface::Page
{
	Q_OBJECT

public:
	PlayerPage();
	~PlayerPage();

	void draw();
	QString title() const;

protected slots:
	void updateMeta(Media::MetaInformation meta);
	void mediaChanged(Media *mediaObject);

private:
	DPtr<PlayerPage> d;
};
