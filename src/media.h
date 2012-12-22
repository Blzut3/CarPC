#pragma once

#include <QObject>

class QFile;
class QUrl;

class Media : public QObject
{
	Q_OBJECT

public:
	Media(const QFile &file);
	virtual ~Media();

	bool isPlaying() const;

public slots:
	virtual void play();
	virtual void stop();

signals:
	/**
	 * Emitted when control should be reverted back to the playlist.
	 */
	void finished();
	void starved();

protected:
	Media();

	void doPlay(const QUrl &url, const QString &options, float start, float end);

protected slots:
	friend class MediaPlayer;

	/**
	 * Called when the media player has completed the play call.
	 */
	virtual void finish();
	/**
	 * Called when the media player finishes before reaching the end point.
	 */
	virtual void starve();

private:
	struct Private;
	Private *d;
};
