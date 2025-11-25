#ifndef _QFC_EDITOR_
#define _QFC_EDITOR_

#include <QDialog>
#include "QAFMainWindow.h"
#include "QAFListBox.h"

class QLineEdit;
class QLabel;
class QPushButton;
class QComboBox;
class QCheckBox;
class QSpinBox;

class QfcFileEditor : public QDialog
{
    Q_OBJECT
public:
    QfcFileEditor(QAFMainWindow *a_ptrMainWindow, QWidget *a_ptrParent = 0);
        //QfcFileEditor()    { ; }

    void AddItemToComboBox(QComboBox* a_comboBox, const std::string& a_str);
        virtual ~QfcFileEditor(); 

protected :
    virtual void closeEvent(QCloseEvent* event);
private slots:
    /*virtual*/ void OnOkButtonClicked();
    /*virtual*/ void OnEditTesterModeButtonClicked();
    /*virtual*/ void OnEditTesterTypeButtonClicked();
    /*virtual*/ void OnEditFixtureTypeButtonClicked();
    /*virtual*/ void OnEditTestResultTypeButton1Clicked();
    /*virtual*/ void OnEditTestResultTypeButton2Clicked();
    ///*virtual*/ void OnCancelButtonClicked();

private:
    
    void CreateWidgets();
    void CreateEvents();
    void InitUseLogForCompare();
    void InitCommandScript();
    void InitMinSWVersion();
    void InitMaxSWVersion();
    void InitTestStatus();
    void InitTestType();
    void InitTesterType();
    void InitTesterMode();
    void InitTestResultType();
    void InitTestResultTypeLineEdits();
    void InitFixtureType();
    void InitProgramType();
    void InitCurrentState();
    void SaveCurrentState();
    bool isCurrentStateChanged();	
    
    bool isEqual (std::string a_str1, std::string a_str2);
    QLineEdit *m_ptrTestName;
    QLabel    *m_ptrTestNameLabel;
    
    QLineEdit *m_ptrTestDescription;
    QLabel	  *m_ptrTestDescriptionLabel;
    
    QComboBox *m_ptrCommandScript;
    QLabel	  *m_ptrCommandScriptLabel;
    
    QComboBox *m_ptrUseLogForCompare;
    QLabel	  *m_ptrUseLogForCompareLabel;
    
    QComboBox *m_ptrMinSWVersion;
    QLabel	  *m_ptrMinSWVersionLabel;
    
    QComboBox *m_ptrMaxSWVersion;
    QLabel	  *m_ptrMaxSWVersionLabel;
    
    QComboBox *m_ptrTestStatus;
    QLabel	  *m_ptrTestStatusLabel;
   
    QComboBox *m_ptrTestType;
    QLabel	  *m_ptrTestTypeLabel;
    
    QAFListBox *m_ptrTesterType;
    QPushButton *m_ptrEditTesterTypeButton;
    QLineEdit   *m_ptrTesterTypeLineEdit;
    QLabel    *m_ptrTesterTypeLabel;
    
    QAFListBox *m_ptrTesterMode;
    QPushButton *m_ptrEditTesterModeButton;
    QLineEdit   *m_ptrTesterModeLineEdit;
    QLabel	  *m_ptrTesterModeLabel;
    
    QLineEdit   *m_ptrTestResultTypeLineEdit1;
    QPushButton *m_ptrEditTestResultTypeButton1;
    
    QLineEdit   *m_ptrTestResultTypeLineEdit2;
    QPushButton *m_ptrEditTestResultTypeButton2;
    
    QAFListBox *m_ptrTestResultType; // QComboBox;
    QLabel	  *m_ptrTestResultTypeLabel;
    
    QAFListBox  *m_ptrFixtureType;
    QPushButton *m_ptrEditFixtureTypeButton;
    QLineEdit   *m_ptrFixtureTypeLineEdit;
    QLabel	    *m_ptrFixtureTypeLabel;
    
    QComboBox *m_ptrProgramType;
    QLabel	  *m_ptrProgramTypeLabel;
    
    QSpinBox  *m_ptrMaxTestTime;
    QLabel	  *m_ptrMaxTestTimelabel;
    
    QDialogButtonBox *m_ptrButtonBox;
    QAFMainWindow *m_ptrMainWindow;
    QfcFileParser *m_ptrParser;
    
    std::string m_strCurrentFileName;
    std::string m_strCurrentTestName;
    std::string m_strCurrentTestDescription;
    std::string m_strCurrentCommandScript;
    std::string m_strCurrentUseLogForCompare;
    std::string m_strCurrentMinSWVersion;
    std::string m_strCurrentMaxSWVersion;
    std::string m_strCurrentTestStatus;
    std::string m_strCurrentTestType;
    std::string m_strCurrentTesterType;
    std::string m_strCurrentTesterMode;
    std::string m_strCurrentTestResultType;
    std::string m_strCurrentFixtureType;
    std::string m_strCurrentProgramType;
    std::string m_strCurrentMaxTestTime;

};
#endif // _QFC_EDITOR_


