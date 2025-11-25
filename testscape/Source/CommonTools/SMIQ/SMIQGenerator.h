#ifndef SMIQGENERATOR_H
#define SMIQGENERATOR_H
#include <qobject.h>
#include <qstring.h>
#include <qpixmap.h>

class SMIQGenerator : public QObject
{
    Q_OBJECT
public:
	SMIQGenerator (QString genName = QString::null, int genAddr = 0);

	~SMIQGenerator ();

	bool isValid();
	bool setAddr(int addr);
	int addr();

	QPixmap& statusDisplay();

	static bool IsGenerator(int addr);
	static bool IsAvailable(int addr);
	static void InitGPIB();

public slots:
	void updateStatus();

signals:
	void statusUpdated(const QPixmap& statusDisplay);
	void statusMsgUpdated(const char* statusMsg);
	void tmpFileCreated(const QString& name);

private:
	static int GPIB0;
	static bool mGpib0Present;

	static const char mNoGeneratorFile[];
	static const char mOldGeneratorFile[];
	static const char mNoGPIBFile[];

	static QPixmap* mNoGeneratorPixmap;
	static QPixmap* mOldGeneratorPixmap;
	static QPixmap* mNoGPIBPixmap;

	static void LoadPixmaps();

	int mAddr;
	int mHandle;
	bool mTimeOutFlag;
	bool mIsValid;
	enum GEN_STATE {
	  GEN_OK,
	  GEN_OLD,
	  GEN_MISSING,	
	  GEN_NO_GPIB,
	  GEN_UNKNOWN
	};
	  
	GEN_STATE mState;
	char mStatusMsg[128];

	QPixmap mStatusDisplay;

	void GetHandle();
	void finishStatusUpdate();
	bool ErrInIbStatus(int ibStatus, const char *subStr);

};


#endif // SMIQGENERATOR_H
