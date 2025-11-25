#ifndef _QAF_TESTER_FILTER_TAB_
#define _QAF_TESTER_FILTER_TAB_
#include <QMainWindow>
#include "QAFMainWindow.h"
#include "QAFCheckBox.h"

class QAction;
class QAFMainWindow;
class QAFCheckBox;

class  QAFTesterFilterTab : public QWidget
{
	Q_OBJECT
public:
	QAFTesterFilterTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);

	virtual ~QAFTesterFilterTab() {;}
private slots:
	
    /*virtual*/ void OnCheckBoxD10StateChanged();
    /*virtual*/ void OnCheckBoxXSeriesStateChanged();
    /*virtual*/ void OnCheckBoxPhoenixStateChanged();
    /*virtual*/ void OnCheckBoxSimulatorStateChanged();
private:
	void CreateWidgets();
	void CreateEvents();
	QAFMainWindow *m_ptrMainWindow;   
	QAFCheckBox* m_ptrD10;
	QAFCheckBox* m_ptrXSeries;
	QAFCheckBox* m_ptrPhoenix;
	QAFCheckBox* m_ptrSimulator;
};

#endif // _QAF_TESTER_FILTER_TAB_


