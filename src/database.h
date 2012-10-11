#pragma once

class QStringList;

class Database
{
public:
	Database();
	~Database();

	QStringList artistNames() const;
private:
	struct Private;
	Private *d;
};
