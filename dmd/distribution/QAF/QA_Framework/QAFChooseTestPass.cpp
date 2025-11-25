#include <stdio.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <QtGui>
#include <dirent.h>
#include "QAFChooseTestPass.h"
#include "QAFCheckBox.h"

/////// JSON -->

const int RunCommand(const std::string a_strCommand, std::stringstream &ss_buf)
{
	if( a_strCommand.empty() ) return 0;
	
	char buf[2048] = "";
	ss_buf.str( "" );
	
	FILE* file = popen( a_strCommand.c_str(), "r" );
	while( file && fgets( buf, 2048, file )) {
		int len = strlen( buf );
		if( buf[len-1] == '\n' ) buf[len-1] = '\0';
		ss_buf << buf << " ";
	}
	if( file ) pclose( file );
	return 1;
}

std::string get_JSON(std::string url)
{
	std::stringstream ss_buf;
	std::string command, json_text;
	command = "wget \'" + url + "\' -O /tmp/put_json.txt";
	RunCommand(command, ss_buf);
	std::ifstream json("/tmp/put_json.txt");
	getline(json, json_text);
	return json_text;
}

int find_count(std::string str, std::string substr)
{
	int count = 0;
	int found = str.find(substr);
	while (found != std::string::npos) {
		str = str.substr(found + 1);
		found = str.find(substr);
		count++;
	}
	return count;
}

int completed_count(std::string str)
{
	return find_count(str, "success") + find_count(str, "danger");
}

std::string get_test_part(std::string str, std::string test)
{
	std::string substr, substr1, substr2;
	int tmp, found, pos1, pos2, i;
	found = str.find(test);
	if (found != std::string::npos) {
		substr1 = str.substr(0, found);
		pos1 = str.find_last_of("{", found);
		pos2 = str.find_first_of("}", found + 1);
		if (pos1 != std::string::npos && pos2 != std::string::npos) {
			substr = str.substr(pos1, pos2 - pos1 + 1);
		}
	}
	return substr;
}

int get_test_status(std::string str, std::string test)
{
	std::string part = get_test_part(str, test);
	if (find_count(part, "danger") > 0) {
		return -1;
	} else if (find_count(part, "success") > 0) {
		return 1;
	}
	return 0;
}

///////// JSON <--

int QAFChooseTestPass::get_test_status(std::string str, std::string test)
{
	std::string part = get_test_part(str, test);
	if (find_count(part, "danger") > 0) {
		return -1;
	} else if (find_count(part, "success") > 0) {
		return 1;
	}
	return 0;
}

std::string QAFChooseTestPass::GetJSON()
{
	return json_text;
}

const int QAFChooseTestPass::CommandStringStream(const std::string a_strCommand, std::stringstream &ss_buf)
{
	if( a_strCommand.empty() ) return 0;
	
	char buf[2048] = "";
	ss_buf.str( "" );
	
	FILE* file = popen( a_strCommand.c_str(), "r" );
	while( file && fgets( buf, 2048, file )) {
		int len = strlen( buf );
		if( buf[len-1] == '\n' ) buf[len-1] = '\0';
		ss_buf << buf << " ";
	}
	if( file ) pclose( file );
	return 1;
}

QAFChooseTestPass::QAFChooseTestPass(QAFMenu *parent_obj, bool for_load, QDialog *parent) : QDialog(parent)
{
	m_for_load = for_load;
	m_parent = parent_obj;
	if (m_for_load) {
		setWindowTitle(tr("Select Test Pass to Load To SQARD"));
	} else {
		setWindowTitle(tr("Select Test Pass to Upload To SQARD"));
	}
	setModal(true);
	setSizeGripEnabled(true);
	CreateWidgets();
	CreateEvents();
//	resize(400,180);
	m_dlgSize = size();
	show();
}

QAFChooseTestPass::~QAFChooseTestPass()
{
}

void QAFChooseTestPass::CreateWidgets()
{
// Test Pass ID Combo Box
	m_ptrTestPassID = new QComboBox();
	m_ptrTestPassID->setEditable(false);
	m_ptrTestPassID->setMaxVisibleItems(10);
	m_ptrTestPassID->setMinimumWidth(150);
	m_ptrTestPassID->setWindowTitle("Test Pass ID");
	FillOutTestPassID();
	
	m_ptrTestPassIDLabel = new QLabel(tr("Test Pass ID"));
	m_ptrTestPassIDLabel->setBuddy(m_ptrTestPassID);
	
// Test Pass Status	
	m_ptrCompletedLabel = new QLabel(tr(""));
	m_ptrCompletedLabel->setMinimumWidth(100);
	
// Tester Name Combo Box
	m_ptrTesterName = new QComboBox();
	m_ptrTesterName->setEditable(false);
	m_ptrTesterName->setWindowTitle("Tester Name");
	m_ptrTesterName->setEnabled(false);
	
	m_ptrTesterNameLabel = new QLabel(tr("Tester Name"));
	m_ptrTesterNameLabel->setMinimumWidth(100);
	m_ptrTesterNameLabel->setBuddy(m_ptrTesterName);
	
	if (m_for_load) {
		m_ptrOnlyNotRun = new QAFCheckBox("Load \"Not Run\" Tests Only", "Load \"Not Run\" Tests Only.");
	} else {
		m_ptrOnlyNotRun = new QAFCheckBox("Upload \"Not Run\" Tests Only", "Load \"Not Run\" Tests Only.");
	}
	m_ptrOnlyNotRun->setChecked(true);
	
// Create Buttons
	
	m_ptrOkButton = new QAFPushButton(tr("OK"));
	m_ptrOkButton->setEnabled(false);
	m_ptrOkButton->setDefault(false);
	
	m_ptrCancelButton = new QAFPushButton(tr("Cancel"));
	m_ptrCancelButton->setEnabled(true);
	m_ptrCancelButton->setDefault(true);
	
	m_ptrShowTestPassButton = new QAFPushButton(tr("Show TP"));
	m_ptrShowTestPassButton->setEnabled(false);
	m_ptrShowTestPassButton->setDefault(false);

// Creating Layouts
	QVBoxLayout *a1_layout = new QVBoxLayout();
	a1_layout->setSizeConstraint(QLayout::SetFixedSize);
	a1_layout->addWidget(m_ptrTestPassIDLabel);
	a1_layout->addWidget(m_ptrTesterNameLabel);
	
	QVBoxLayout *a2_layout = new QVBoxLayout();
	a2_layout->addWidget(m_ptrTestPassID);
	a2_layout->addWidget(m_ptrTesterName);
	
	QVBoxLayout *a3_layout = new QVBoxLayout();
	a3_layout->addWidget(m_ptrCompletedLabel);
	a3_layout->setAlignment(Qt::AlignCenter);
	
	QHBoxLayout *b1_layout = new QHBoxLayout();
	b1_layout->addLayout(a1_layout);
	b1_layout->addLayout(a2_layout);
	b1_layout->addLayout(a3_layout);
	
	QHBoxLayout *b2_layout = new QHBoxLayout();
	b2_layout->addWidget(m_ptrOnlyNotRun);
	
	QHBoxLayout *b3_layout = new QHBoxLayout();
	b3_layout->addWidget(m_ptrOkButton);
	b3_layout->addWidget(m_ptrCancelButton);
	b3_layout->addWidget(m_ptrShowTestPassButton);
	
	QVBoxLayout *b_layout = new QVBoxLayout();
	b_layout->addLayout(b1_layout);
	b_layout->addLayout(b2_layout);
	b_layout->addLayout(b3_layout);
	b_layout->addStretch();

	QHBoxLayout *c_layout = new QHBoxLayout();
	c_layout->addLayout(b_layout);
	c_layout->addStretch();

	setLayout(c_layout);
}

void QAFChooseTestPass::CreateEvents()
{
	connect (m_ptrOkButton, SIGNAL(clicked()), this, SLOT(OnOkButtonClicked()));
	connect (m_ptrCancelButton, SIGNAL(clicked()), this, SLOT(OnCancelButtonClicked()));
	connect (m_ptrShowTestPassButton, SIGNAL(clicked()), this, SLOT(OnShowTPButtonClicked()));
	connect (m_ptrTestPassID, SIGNAL(currentIndexChanged(int)), this, SLOT(OnTestPassIDChanged()));
	connect (m_ptrTesterName, SIGNAL(currentIndexChanged(int)), this, SLOT(OnTesterNameChanged()));
}

void QAFChooseTestPass::FillOutTestPassID()
{
	m_parent->m_ptrMainWindow->SetStatusBarLabelText("Loading...", true);
	std::string Query, Result;
	Query = "mysql -u " + m_parent->mysql_user + " -p" + m_parent->mysql_password + " -h " + m_parent->mysql_host + " " + m_parent->mysql_db + " -N -s -e 'SELECT DISTINCT Test_pass_id FROM test_passes WHERE Test_pass_state = \"Current\" ORDER BY 1 DESC;' ";
	std::stringstream ss_buf;
	CommandStringStream(Query, ss_buf);
	while (ss_buf >> Result) {
		m_ptrTestPassID->addItem(Result.c_str());
	}
	m_ptrTestPassID->setCurrentIndex(-1);
	m_parent->m_ptrMainWindow->SetStatusBarLabelText("Done", true);
}

void QAFChooseTestPass::FillOutTesterName()
{
	m_parent->m_ptrMainWindow->SetStatusBarLabelText("Loading...", true);
	std::string Query, Result, test_pass_id, tester_series, tmp_file_name = "/tmp/qf.txt";
	test_pass_id = m_ptrTestPassID->currentText().toStdString();
	Query = "mysql -u " + m_parent->mysql_user + " -p" + m_parent->mysql_password + " -h " + m_parent->mysql_host + " " + m_parent->mysql_db + " -N -s -e 'SELECT DISTINCT Tester_name FROM test_pass_results WHERE Test_pass_id = \"" + test_pass_id + "\";' > " + tmp_file_name;
	std::stringstream ss_buf;
	CommandStringStream(Query, ss_buf);
	std::ifstream is(tmp_file_name.c_str());
	while (getline(is, Result)) {
		m_ptrTesterName->addItem(Result.c_str());
	}
	m_ptrTesterName->setCurrentIndex(-1);
	m_parent->m_ptrMainWindow->SetStatusBarLabelText("Done", true);
}

void QAFChooseTestPass::UpdateTPInfo()
{
	m_parent->m_ptrMainWindow->SetStatusBarLabelText("Loading...", true);
	std::string test_pass_id, Query, Completed_str, All_str, Percent_str, text, text1, text2;
	double Percent_double;
	int Completed_int, All_int, Percent_int;
	std::stringstream ss_buf, ss_buf1, ss_buf2;
	test_pass_id = m_ptrTestPassID->currentText().toStdString();
	Query = "mysql -u " + m_parent->mysql_user + " -p" + m_parent->mysql_password + " -h " + m_parent->mysql_host + " " + m_parent->mysql_db + " -N -s -e 'SELECT COUNT(Test_case_id) FROM test_pass_results WHERE Test_pass_id = \"" + test_pass_id + "\";'";
	CommandStringStream(Query, ss_buf);
	ss_buf >> All_str;
	All_int = atoi(All_str.c_str());
	if (!is_PUT_test_pass(test_pass_id)) {
		Query = "mysql -u " + m_parent->mysql_user + " -p" + m_parent->mysql_password + " -h " + m_parent->mysql_host + " " + m_parent->mysql_db + " -N -s -e 'SELECT COUNT(Test_case_id) FROM test_pass_results WHERE Test_pass_id = \"" + test_pass_id + "\" AND test_pass_results.Status = 1;'";
		CommandStringStream(Query, ss_buf);
		ss_buf >> Completed_str;
		Completed_int = atoi(Completed_str.c_str());
	} else {
		std::string url = "http://srv-mysql1-nor/put/json/entries/?sqa=1&testpass_id=" + test_pass_id;
		json_text = get_JSON(url);
		Completed_int = completed_count(json_text);
		ss_buf2 << Completed_int;
		ss_buf2 >> Completed_str;
	}
	Percent_double = 100.0 * Completed_int / All_int;
	Percent_int = int(Percent_double);
	ss_buf1 << Percent_int;
	ss_buf1 >> Percent_str;

	text1 = "Completed";
	text2 = Percent_str + "% ( " + Completed_str + " / " + All_str + " )";
	if (Percent_int == 100) {
		text1 = "<font color='green'>" + text1 + "</font>";
		text2 = "<font color='green'>" + text2 + "</font>";
	} else {
		text1 = "<font color='blue'>" + text1 + "</font>";
		text2 = "<font color='blue'>" + text2 + "</font>";
	}
	text = "<CENTER>" + text1 + "<BR>" + text2 + "</CETNER>";
	m_ptrCompletedLabel->setText(text.c_str());
	m_parent->m_ptrMainWindow->SetStatusBarLabelText("Done", true);
}

void QAFChooseTestPass::OnOkButtonClicked()
{
	int old_tp_status, tp_status = 1, tmp;
	std::string test_pass_id = m_parent->m_ptrTester->GetTestPassID();
	std::string Query = "mysql -u " + m_parent->mysql_user + " -p" + m_parent->mysql_password + " -h " + m_parent->mysql_host + " " + m_parent->mysql_db + " -N -s -e 'SELECT COUNT(Test_pass_id) FROM test_passes WHERE Test_pass_id = \"" + test_pass_id + "\" AND is_put_test_pass > 0;'";
//	std::cout << Query;
	std::stringstream ss_buf;
	CommandStringStream(Query, ss_buf);
	ss_buf >> tmp;
	if (tmp > 0) {
		tp_status = 2;
	}
	old_tp_status = m_parent->GetTestPassLoadStatus();
	if (m_parent->m_ptrMainWindow->GetQAFTable()->rowCount() > 0) {
		if (((old_tp_status != 2) && (tp_status == 2)) || ((old_tp_status == 2) && (tp_status != 2))) {
			if (m_parent->m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->m_ptrAdd->isChecked()) {
				QMessageBox msgBoxError;
				std::string errMessage = "Cannot merge TestCases from PUT and non-PUT TestPasses.<BR>Please, clean the grid.";
				msgBoxError.setIcon(QMessageBox::Critical);
				msgBoxError.setText( errMessage.c_str() );
				msgBoxError.exec();
				return;
			}
		}
	}
	m_parent->SetTestPassLoadStatus(tp_status);
	m_parent->SetOnlyNotRun(OnlyNotRunIsChecked());
	if (!m_for_load) {
		m_parent->UploadAllToSQARD();
	} else {
		m_parent->LoadFromSQARD();
	}
	reject();
}

void QAFChooseTestPass::OnCancelButtonClicked()
{
	m_parent->m_ptrMainWindow->SetStatusBarLabelText("Ready", true);
	reject();
}

void QAFChooseTestPass::OnShowTPButtonClicked()
{
	std::cout << m_parent->mysql_url << "\n";
	std::string url_s = "http://vmcnt5-dev2.ltx-credence.com/sqard/" + m_parent->mysql_url + "/test_passes/show/" + m_ptrTestPassID->currentText().toStdString();
	QUrl url(url_s.c_str());
	QDesktopServices::openUrl(url);
}

void QAFChooseTestPass::OnTestPassIDChanged()
{
	m_ptrTesterName->clear();
	m_ptrTesterName->setEnabled(true);
	FillOutTesterName();
	m_ptrShowTestPassButton->setEnabled(true);
	m_ptrShowTestPassButton->show();
	m_ptrOkButton->setEnabled(false);
	UpdateTPInfo();
}

void QAFChooseTestPass::OnTesterNameChanged()
{
	m_ptrOkButton->setEnabled(true);
}

std::string QAFChooseTestPass::GetTestPassID() const 
{
	return m_ptrTestPassID->currentText().toStdString();
}

bool QAFChooseTestPass::is_PUT_test_pass(std::string test_pass_id)
{
	bool status = false;
	int tmp;
	std::string Query = "mysql -u " + m_parent->mysql_user + " -p" + m_parent->mysql_password + " -h " + m_parent->mysql_host + " " + m_parent->mysql_db + " -N -s -e 'SELECT COUNT(Test_pass_id) FROM test_passes WHERE Test_pass_id = \"" + test_pass_id + "\" AND is_put_test_pass > 0; '";
	std::stringstream ss_buf;
	CommandStringStream(Query, ss_buf);
	ss_buf >> tmp;
	if (tmp > 0) {
		status = true;
	}

	return status;
}

std::string QAFChooseTestPass::GetTesterName() const 
{
	return m_ptrTesterName->currentText().toStdString();
}

bool QAFChooseTestPass::OnlyNotRunIsChecked() const
{
	return m_ptrOnlyNotRun->isChecked();
}


