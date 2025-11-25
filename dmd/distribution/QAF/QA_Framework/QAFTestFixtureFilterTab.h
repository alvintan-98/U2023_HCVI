#ifndef _QAF_TEST_FIXTURE_FILTER_TAB_
#define _QAF_TEST_FIXTURE_FILTER_TAB_

#include <QMainWindow>
#include "QAFMainWindow.h"
// #include "QAFRadioButton.h"

class QAction;
class QAFMainWindow;
class QAFCheckBox;

class  QAFTestFixtureFilterTab : public QWidget
{
	Q_OBJECT
public:
	QAFTestFixtureFilterTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
	virtual ~QAFTestFixtureFilterTab() {;}
	std::vector<QAFCheckBox*> m_vecLoadBoard;
	const std::string GetLoadBoardFileDir() const;
	
private:
	void CreateWidgets();
	virtual void CreateEvents();
	int ReadLoadBoardQfcFile(const std::string &a_strQfcFile);
	void InitQfcFileLoadBoardAttribute(const std::string &a_strTagName, const std::string &a_strTagText);
//	const std::string GetLoadBoardFileDir() const;
	
//	std::map<const std::string, const std::string> m_mapLoadBoard;
	QAFCheckBox *m_ptrLoadBoard;
	
	QAFMainWindow *m_ptrMainWindow;
};

#endif // _QAF_TEST_FIXTURE_FILTER_TAB_

