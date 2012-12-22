#include "media.h"

#include <QFile>

struct Media::Private
{
};

Media::Media(const QFile &file) : d(new Private())
{
}

Media::~Media()
{
	delete d;
}

void Media::play()
{
}

void Media::stop()
{
}
