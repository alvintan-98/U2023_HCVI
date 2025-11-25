#ifndef _QAF_CHOOSE_NEW_BUILD_
#define _QAF_CHOOSE_NEW_BUILD_

#include <QMainWindow>
#include "QAFPushButton.h"

class QAction;
class QAFPushButton;
class QComboBox;
class QLabel;
class QAFCommandLine;
class QAFTextEdit;

class QAFChooseNewBuild : public QDialog
{
    Q_OBJECT
public:
    QAFChooseNewBuild(QWidget *parent = 0);
    virtual ~QAFChooseNewBuild(); 

    std::string GetBuildVersion()const;
    std::string GetBuildVersionPath () const;
    std::string GetViewName() const;
//     std::string GetStageName() const;
   
private slots:
    void OnCreateButtonClicked();
    void OnCancelButtonClicked();
    void OnCheckStatusButtonClicked();
    void OnBuildVersionsCurrentIndexChanged();
    void OnViewListCurrentIndexChanged();
   //void OnStageListCurrentIndexChanged();
private:
    void CreateWidgets();
    virtual void CreateEvents();
    template< class T > 
    void FindFiles(T *a_ptrObject, const char *a_cDirName);
    template< class T >
    void FillOutViews(T *a_ptrObject);
    int ChooseBuild() const;
    void AppendTextEdit(int a_iStatus = 1);
    
    QComboBox *m_ptrBuildVersions;
    QComboBox *m_ptrViewList;
//     QComboBox *m_ptrStageList;
    QLabel *m_ptrBuildVersionLabel;
    QLabel *m_ptrViewListLabel;
//     QLabel *m_ptrStageListLabel;

    QAFPushButton *m_ptrCancelButton;
    QAFPushButton *m_ptrCreateButton;
    QAFPushButton *m_ptrCheckStatus;
    QAFCommandLine *m_ptrCommand;
    
    QAFTextEdit *m_ptrEditBuildStatus;
    QSize m_dlgSize;
    mutable std::string m_ptrBuildVersionPath;
    
    mutable int m_iErrorStatus;
};

#endif // _QAF_CHOOSE_NEW_BUILD_


