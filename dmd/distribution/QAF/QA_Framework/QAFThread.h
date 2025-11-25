#ifndef _QAF_TREADE_
#define _QAF_TREADE_

#include <QThread>
#include <QMessageBox>
#include <QWaitCondition>
//#include "QAFRunTestTab.h"
//class QThread;
class QAFRunTestTab;
//class QWaitCondition;

class QAFThread : public QThread
{
	Q_OBJECT

	QAFRunTestTab *m_ptrObject;
public:
	explicit QAFThread(QObject *parent = 0);
	void init(QAFRunTestTab *a_ptrObject);
	void setAbort(int a_iAbort);
	void wakeAllTreads();
	void GetEnvProfiler();
	void SetEnvProfiler(bool);
	void UndoEnvProfiler();
	bool m_env_profiler;

protected:
	void run();

signals:
	void ThreadMessageBox(const QString&);

private:
//     bool m_isReady;
//   QMutex mutex;
	int m_iAbort;
	QWaitCondition ob;
	std::string m_current_loadboard;
	int m_current_loadboard_number;
};
//------------------------------------- 

#endif //_QAF_TREADE_

