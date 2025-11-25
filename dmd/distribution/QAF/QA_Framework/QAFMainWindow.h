#ifndef _QAFMAINWINDOW_
#define _QAFMAINWINDOW_

#include <QMainWindow>
#include <QTabWidget>
#include <QCloseEvent>
#include <QLineEdit>
#include "QAFMenu.h"
#include "QAFToolBar.h"
#include "QAFTabWidget.h"
#include "QAFTable.h"
#include "QAFPushButton.h"
#include "QfcFileParser.h"
#include <map>
class QfcFileParser;
class QAction;
class QAFMenu;
class QToolBar;
class QTabWidget;
class QAFTabWidget;
class QAFTable;
class QLineEdit;
class QLabel;
class QAFPushButton;
class QSplitter;

extern std::string g_strUitTestName;
extern std::vector<QAFTable*> g_vecTable;
typedef std::map<const std::string, const std::string> LoadBoard;

extern LoadBoard g_mapLoadBoard;

class QAFMainWindow :public QMainWindow
{
    Q_OBJECT

public:
    QAFMainWindow(QWidget *parent = 0); 
    virtual ~QAFMainWindow();    // {;}
    
    const std::string GetFilePathText() const { return m_ptrFilePath->text().toStdString(); }
    QAFMenu *GetQAFMenu() const               { return  m_ptrMenu; }
    QAFTabWidget *GetQAFOutputTabs() const    { return m_ptrTabOutput; }
    QAFTabWidget *GetQAFFilterTabs() const    { return m_ptrTabWidget; }
    QAFTabWidget *GetQAFTabTable() const      { return m_ptrTabTable; }
    QLineEdit *GetLineEditFilePath() const    { return m_ptrFilePath; }
    QAFTable *GetQAFTable() const;      //{ return m_ptrTabTable->GetTableTab(); } // anii
    QfcFileParser *GetGUIOptions() const;
    
    void SetStatusBarLabelText(const QString &a_str, bool Force = 0);
    void SetCurrentFilePath ( const std::string &a_strFilePath);
    QAFTabWidget *m_ptrTabWidget;
    QAFMenu *m_ptrMenu;

protected :
    virtual void closeEvent(QCloseEvent* event);

private slots:
    void OnBrowseButtonClicked();
    void OnFilePathChanged();
private:
    void CreateWidgets();
    void CreateSplitter();
    virtual void CreateEvents();
    
    QfcFileParser *m_ptrGUIOptions;
    
    QLabel *m_ptrStatusBarLabel;
    QLineEdit *m_ptrFilePath;
    QLabel *m_ptrTestCaseDirLabel; 
    QAFPushButton *m_ptrBrowseButton;  
    QSplitter *m_ptrSplitter;
    QAFTabWidget *m_ptrTabOutput;
    QAFTabWidget *m_ptrTabTable;
    
    QAFTable *m_ptrTable;
    
    QAFToolBar *m_ptrToolBar;
    QStatusBar *m_ptrStatusBar;
    
};
    
    
    
#endif // _QAFMAINWINDOW_


