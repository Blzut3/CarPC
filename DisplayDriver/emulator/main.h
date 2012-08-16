#include <QMainWindow>
#include <QWidget>

class Emulator : public QWidget
{
	public:
		Emulator(QWidget *parent=NULL);
		~Emulator();

		void blit(const uchar *buf, unsigned int x, unsigned int y, unsigned int w, unsigned int h);

	protected:
		void paintEvent(class QPaintEvent *event);

	private:
		class EmulatorPrivate;
		EmulatorPrivate *d;
};

class EmulatorWindow : public QMainWindow
{
	public:
		EmulatorWindow();
		~EmulatorWindow();

		void blit(const uchar *buf, unsigned int x, unsigned int y, unsigned int w, unsigned int h);

	private:
		class EmulatorWindowPrivate;
		EmulatorWindowPrivate *d;
};
