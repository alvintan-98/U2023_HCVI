#ifndef SMIQMAINFORM_H
#define SMIQMAINFORM_H
#include "SMIQMainBase.h"
#include "GenForm.h"
#include "ScanGenDlg.h"

class QWorkspace;
class QTabWidget;

class SMIQMainForm : public SMIQMainBase
{
    Q_OBJECT

public:
    SMIQMainForm( QWidget* parent = 0, const char* name = 0, WFlags fl = 0 );
    ~SMIQMainForm();

public slots:
    void helpIndex();
    void helpContents();
    void helpAbout();

	void onGenAddAction();
	void onGenEditAction();
	void onGenDeleteAction();
	void onGenFindOneAction();
	void onGenFindAllAction();
	void onRefreshRateAction();
    void onRefreshBoxClick(int);
    void onRefreshNowClick();
    void currentGenChanged(QWidget*);

//	void onRefreshStateAction(QAction* action);
	void onStopScanBtnClick();

//	void onRefreshTimerTick();
	void WriteConfigFile();
	void ReadConfigFile();

	void CleanupFiles();
	void RegisterTmpFile(const QString& name);
private:
//    QWorkspace* ws;
	ScanGenDlg* mScanDlg;
	QTimer* mTimer;
	QStringList mTmpFiles;

//	QTabWidget* tabWidget;

	int mTimerInterval;
	int mStartAddr;

	void setRefreshRate(int rate);
	GenForm* FindGenForm(int addr);
	GenForm* CurGenForm(); 

	void AddGenerator(const QString& name, int addr);
	ScanGenDlg* ShowScanDlg();
	void DisableGeneratorActions();
	void EnableGeneratorActions();

};

#endif // SMIQMAINFORM_H
