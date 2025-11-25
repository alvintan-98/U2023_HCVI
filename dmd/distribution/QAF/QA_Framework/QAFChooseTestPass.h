#ifndef _QAF_CHOOSE_TESTER_
#define _QAF_CHOOSE_TESTER_

#include <QMainWindow>
#include "QAFPushButton.h"
#include "QAFCheckBox.h"
#include "QAFMenu.h"

class QAction;
class QAFPushButton;
class QComboBox;
class QLabel;
class QAFCommandLine;
class QAFTextEdit;

class QAFChooseTestPass : public QDialog
{
	Q_OBJECT
public:
	QAFChooseTestPass(QAFMenu *parent_obj, bool for_load, QDialog *parent = 0);
	virtual ~QAFChooseTestPass(); 
	
	void CreateWidgets();
	void CreateEvents();
	void Connection_Failed();
	void FillOutTestPassID();
	void FillOutTesterName();
	void UpdateTPInfo();
        std::string GetTestPassID() const;
        std::string GetTesterName() const;
	bool OnlyNotRunIsChecked() const;
	bool is_PUT_test_pass(std::string test_pass_id);
	std::string GetJSON();
	int get_test_status(std::string, std::string);

private slots:
	const int CommandStringStream(const std::string a_strCommand, std::stringstream &ss_buf);
	void OnOkButtonClicked();
	void OnCancelButtonClicked();
	void OnShowTPButtonClicked();
	void OnTestPassIDChanged();
	void OnTesterNameChanged();
	
private:
	QComboBox *m_ptrTestPassID;
	QComboBox *m_ptrTesterName;
	bool m_for_load;
	std::string json_text;
	
	QLabel *m_ptrTestPassIDLabel;
	QLabel *m_ptrTesterNameLabel;
	QLabel *m_ptrCompletedLabel;
	
	QAFCheckBox *m_ptrOnlyNotRun;
	
	QAFPushButton *m_ptrCancelButton;
	QAFPushButton *m_ptrOkButton;
	QAFPushButton *m_ptrShowTestPassButton;
	
	QSize m_dlgSize;
	QAFMenu *m_parent;
};

#endif // _QAF_CHOOSE_TESTER_

