#include <QtGui>
#include <sstream>
//#include <QxtGui>
#include "QfcFileEditor.h"
#include "QAFListBox.h"
typedef std::map<std::string, std::string>::iterator ITER;
typedef std::map<const std::string,const std::string>::const_iterator CONST_ITER;
QfcFileEditor::
QfcFileEditor (QAFMainWindow *a_ptrMainWindow, QWidget *a_ptrParent) : QDialog(a_ptrParent), m_ptrMainWindow(a_ptrMainWindow) 
{
	m_ptrParser = new QfcFileParser();
	setWindowTitle("Qfc File Editor");
	//setMaximumHeight(700);
	setModal(true);
	InitCurrentState();
	CreateWidgets();
	CreateEvents();
}

void QfcFileEditor::
CreateWidgets()
{

// Bottom buttons
	m_ptrButtonBox = new QDialogButtonBox(QDialogButtonBox::Ok
	                                | QDialogButtonBox::Cancel);
 

// Test Name field
	m_ptrTestName = new QLineEdit();
	m_ptrTestName->adjustSize();
	m_ptrTestName->setText(m_strCurrentTestName.c_str());
	m_ptrTestNameLabel = new QLabel(tr("TestName: "));

//Test Description field
	m_ptrTestDescription = new QLineEdit();
	m_ptrTestDescription->adjustSize();
	m_ptrTestDescription->setText(m_strCurrentTestDescription.c_str());
	m_ptrTestDescriptionLabel = new QLabel(tr("TestDescription: "));


//Minimum Software Version field	
	m_ptrMinSWVersion = new QComboBox();
	AddItemToComboBox(m_ptrMinSWVersion, m_strCurrentMaxSWVersion.c_str());
	InitMinSWVersion();
	m_ptrMinSWVersionLabel = new QLabel(tr("MinSWVersion: "));

//Maximum Software Version field
	m_ptrMaxSWVersion = new QComboBox();
	AddItemToComboBox(m_ptrMaxSWVersion, m_strCurrentMaxSWVersion.c_str());
	InitMaxSWVersion();
	m_ptrMaxSWVersionLabel = new QLabel(tr("MaxSWVersion: "));

//Test Status field
	m_ptrTestStatus = new QComboBox();
	AddItemToComboBox(m_ptrTestStatus, m_strCurrentTestStatus.c_str());
	InitTestStatus();
	m_ptrTestStatusLabel = new QLabel(tr("TestStatus: "));
	
//Test Type field
	m_ptrTestType = new QComboBox();
	AddItemToComboBox(m_ptrTestType, m_strCurrentTestType.c_str());
	InitTestType();
	m_ptrTestTypeLabel = new QLabel(tr("TestType: "));

//Maximum Test Time or Revision field
	m_ptrMaxTestTime = new QSpinBox();
	m_ptrMaxTestTime->setRange(0, 100);
	m_ptrMaxTestTime->setValue(atoi(m_strCurrentMaxTestTime.c_str()));
	m_ptrMaxTestTimelabel = new QLabel(tr("Revision: "));

//Tester Mode field
	m_ptrEditTesterModeButton = new QPushButton(tr("..."));
	m_ptrEditTesterModeButton->setMaximumWidth(45);
	
	m_ptrTesterModeLineEdit = new QLineEdit();
	m_ptrTesterModeLineEdit->adjustSize();
	m_ptrTesterModeLineEdit->setText(m_strCurrentTesterMode.c_str());
	
	m_ptrTesterModeLabel = new QLabel(tr("TesterMode: "));

//Tester Type field	
	m_ptrEditTesterTypeButton = new QPushButton(tr("..."));
	m_ptrEditTesterTypeButton->setMaximumWidth(45);
	
	m_ptrTesterTypeLineEdit = new QLineEdit();
	m_ptrTesterTypeLineEdit->adjustSize();
	m_ptrTesterTypeLineEdit->setText(m_strCurrentTesterType.c_str());
	
	m_ptrTesterTypeLabel = new QLabel(tr("TesterType: "));

//Test Result Type field
	m_ptrTestResultTypeLineEdit1 = new QLineEdit();
	m_ptrEditTestResultTypeButton1 = new QPushButton(tr("..."));
	m_ptrEditTestResultTypeButton1->setMaximumWidth(45);

	m_ptrTestResultTypeLineEdit2 = new QLineEdit();
	m_ptrEditTestResultTypeButton2 = new QPushButton(tr("..."));
	m_ptrEditTestResultTypeButton2->setMaximumWidth(45);
	
	InitTestResultTypeLineEdits();
	//m_ptrTestResultType = new QComboBox();
	//AddItemToComboBox(m_ptrTestResultType, m_strCurrentTestResultType.c_str());
	//InitTestResultType();
	m_ptrTestResultTypeLabel = new QLabel(tr("TestResultType: "));

//Load Board Type field	 multiple choice is allowed
	m_ptrEditFixtureTypeButton = new QPushButton(tr("..."));
	m_ptrEditFixtureTypeButton->setMaximumWidth(45);
 
 	m_ptrFixtureTypeLineEdit = new QLineEdit();
	m_ptrFixtureTypeLineEdit->adjustSize();
	m_ptrFixtureTypeLineEdit->setText(m_strCurrentFixtureType.c_str());
	
	m_ptrFixtureTypeLabel = new QLabel(tr("FixtureType: "));

//Program Type field
	m_ptrProgramType = new QComboBox();
	AddItemToComboBox(m_ptrProgramType, m_strCurrentProgramType.c_str());
	InitProgramType();
	m_ptrProgramTypeLabel = new QLabel(tr("ProgramType: "));

//Command Script field
	m_ptrCommandScript = new QComboBox();
	AddItemToComboBox(m_ptrCommandScript, m_strCurrentCommandScript.c_str());
	InitCommandScript();
	m_ptrCommandScriptLabel = new QLabel(tr("CommandScript: "));
// Use Log For Compare field
	m_ptrUseLogForCompare = new QComboBox();
	AddItemToComboBox(m_ptrUseLogForCompare, m_strCurrentUseLogForCompare.c_str());
	InitUseLogForCompare();
	m_ptrUseLogForCompareLabel = new QLabel(tr("UseLogForCompare: "));

// layout qfc file fields

	
	
	//QHBoxLayout *testName = new QHBoxLayout();
	//testName->addWidget(m_ptrTestName);
	//QGroupBox *testNameGB = new QGroupBox(tr("TestName"));
	//testNameGB->setMaximumHeight(100);
	//testNameGB->setLayout(testName);
	//
	//QHBoxLayout *testDescription = new QHBoxLayout();
	//testDescription->addWidget(m_ptrTestDescription);
	//QGroupBox *testDescriptionGB = new QGroupBox(tr("TestDescription"));
	//testDescriptionGB->setMaximumHeight(100);
	//testDescriptionGB->setLayout(testDescription);

	//QHBoxLayout *testerMode = new QHBoxLayout();
	//testerMode->addWidget(m_ptrTesterMode);
	//QGroupBox *testerModeGB = new QGroupBox(tr("TesterMode"));
	//testerModeGB->setMaximumHeight(100);
	//testerModeGB->setLayout(testerMode);

	//QHBoxLayout *minSWVersion = new QHBoxLayout();
	//minSWVersion->addWidget(m_ptrMinSWVersion);
	//QGroupBox *minSWVersionGB = new QGroupBox(tr("MinSWVersion"));
	//minSWVersionGB->setMaximumHeight(100);
	//minSWVersionGB->setLayout(minSWVersion);

	//QHBoxLayout *maxSWVersion = new QHBoxLayout();
	//maxSWVersion->addWidget(m_ptrMaxSWVersion);
	//QGroupBox *maxSWVersionGB = new QGroupBox(tr("MaxSWVersion"));
	//maxSWVersionGB->setMaximumHeight(100);
	//maxSWVersionGB->setLayout(maxSWVersion);
	//
	//QHBoxLayout *maxTestTime = new QHBoxLayout();
	//maxTestTime->addWidget(m_ptrMaxTestTime);
	//QGroupBox *maxTestTimeGB = new QGroupBox(tr("Revision"));
	//maxTestTimeGB->setMaximumHeight(100);
	//maxTestTimeGB->setLayout(maxTestTime);
	//
	//QHBoxLayout *testStatus = new QHBoxLayout();
	//testStatus->addWidget(m_ptrTestStatus);
	//QGroupBox *testStatusGB = new QGroupBox(tr("TestStatus"));
	//testStatusGB->setMaximumHeight(100);
	//testStatusGB->setLayout(testStatus);

	//QHBoxLayout *testType = new QHBoxLayout();
	//testType->addWidget(m_ptrTestType);
	//QGroupBox *testTypeGB = new QGroupBox(tr("TestType"));
	//testTypeGB->setMaximumHeight(100);
	//testTypeGB->setLayout(testType);

	//QHBoxLayout *testerType = new QHBoxLayout();
	//testerType->addWidget(m_ptrTesterType);
	//QGroupBox *testerTypeGB = new QGroupBox(tr("TesterType"));
	//testerTypeGB->setMaximumHeight(100);
	//testerTypeGB->setLayout(testerType);

	//QHBoxLayout *testResultType = new QHBoxLayout();
	//testResultType->addWidget(m_ptrTestResultType);
	//QGroupBox *testResultTypeGB = new QGroupBox(tr("TestResultType"));
	//testResultTypeGB->setMaximumHeight(100);
	//testResultTypeGB->setLayout(testResultType);

	//QHBoxLayout *fixtureType = new QHBoxLayout();
	//fixtureType->addWidget(m_ptrFixtureType);
	//QGroupBox *fixtureTypeGB = new QGroupBox(tr("FixtureType"));
	//fixtureTypeGB->setMaximumHeight(100);
	//fixtureTypeGB->setLayout(fixtureType);

	//QHBoxLayout *programType = new QHBoxLayout();
	//programType->addWidget(m_ptrProgramType);
	//QGroupBox *programTypeGB = new QGroupBox(tr("ProgramType"));
	//programTypeGB->setMaximumHeight(100);
	//programTypeGB->setLayout(programType);

	//QHBoxLayout *commandScript = new QHBoxLayout();
	//commandScript->addWidget(m_ptrCommandScript);
	//QGroupBox *commandScriptGB = new QGroupBox(tr("CommandScript"));
	//commandScriptGB->setMaximumHeight(100);
	//commandScriptGB->setLayout(commandScript);

	//QHBoxLayout *useLogForCompare = new QHBoxLayout();
	//useLogForCompare->addWidget(m_ptrUseLogForCompare);
	//QGroupBox *useLogForCompareGB = new QGroupBox(tr("UseLogForCompare"));
	//useLogForCompareGB->setMaximumHeight(100);
	//useLogForCompareGB->setLayout(useLogForCompare);

	int iColumn = 0, iRow = 0;
	QGridLayout *fieldLayout = new QGridLayout();
	fieldLayout->addWidget(m_ptrTestNameLabel, iRow, iColumn);
	fieldLayout->addWidget(m_ptrTestName,iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrTestDescriptionLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrTestDescription, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrMinSWVersionLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrMinSWVersion, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrMaxSWVersionLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrMaxSWVersion, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrTestStatusLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrTestStatus, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrTestTypeLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrTestType, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrMaxTestTimelabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrMaxTestTime, iRow, iColumn + 1);


	//fieldLayout->addWidget(testNameGB, iRow, iColumn);
	//fieldLayout->addWidget(testerModeGB, ++iRow, iColumn);
	//fieldLayout->addWidget(minSWVersionGB, ++iRow, iColumn);
	//fieldLayout->addWidget(maxSWVersionGB, ++iRow, iColumn);
	//fieldLayout->addWidget(testStatusGB, ++iRow, iColumn);
	//fieldLayout->addWidget(testTypeGB, ++iRow, iColumn);
	//fieldLayout->addWidget(maxTestTimeGB, ++iRow, iColumn);

	//iRow = 0;
	//iColumn = 2;
	QHBoxLayout *pfLayout = new QHBoxLayout();
	pfLayout->addWidget(m_ptrTestResultTypeLineEdit1);
	pfLayout->addWidget(m_ptrEditTestResultTypeButton1);

	QHBoxLayout *cmpLayout = new QHBoxLayout();
	cmpLayout->addWidget(m_ptrTestResultTypeLineEdit2);
	cmpLayout->addWidget(m_ptrEditTestResultTypeButton2);
	
	QVBoxLayout *labelLayout = new QVBoxLayout();
	labelLayout->addStretch();
	labelLayout->addWidget(m_ptrTestResultTypeLabel);
	labelLayout->addStretch();

	QVBoxLayout *rLayout = new QVBoxLayout();
	rLayout->addLayout(pfLayout);
	rLayout->addLayout(cmpLayout);
	
	//QHBoxLayout *testResultLayout = new QHBoxLayout();
	//testResultLayout->addLayout(labelLayout);
	//testResultLayout->addLayout(rLayout);
	
	fieldLayout->addLayout(labelLayout, ++iRow, iColumn);
	fieldLayout->addLayout(rLayout, iRow, iColumn + 1);
	//fieldLayout->addWidget(m_ptrTestResultTypeLabel, ++iRow, iColumn);
	//fieldLayout->addWidget(m_ptrTestResultTypeLineEdit1, iRow, iColumn + 1);
	//fieldLayout->addWidget(m_ptrEditTestResultTypeButton1, iRow, iColumn + 2);
	//fieldLayout->addWidget(m_ptrTestResultTypeLineEdit2, iRow, iColumn + 3);
	//fieldLayout->addWidget(m_ptrEditTestResultTypeButton2, iRow, iColumn + 4);
	
	fieldLayout->addWidget(m_ptrProgramTypeLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrProgramType, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrCommandScriptLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrCommandScript, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrUseLogForCompareLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrUseLogForCompare, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrTesterModeLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrTesterModeLineEdit, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrEditTesterModeButton, iRow, iColumn + 2);
	fieldLayout->addWidget(m_ptrTesterTypeLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrTesterTypeLineEdit, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrEditTesterTypeButton, iRow, iColumn + 2);
	fieldLayout->addWidget(m_ptrFixtureTypeLabel, ++iRow, iColumn);
	fieldLayout->addWidget(m_ptrFixtureTypeLineEdit, iRow, iColumn + 1);
	fieldLayout->addWidget(m_ptrEditFixtureTypeButton, iRow, iColumn + 2);


	//fieldLayout->addWidget(testDescriptionGB, iRow, iColumn + 1);
	//fieldLayout->addWidget(testerTypeGB, ++iRow, iColumn + 1);
	//fieldLayout->addWidget(testResultTypeGB, ++iRow, iColumn + 1);
	//fieldLayout->addWidget(fixtureTypeGB, ++iRow, iColumn + 1);
	//fieldLayout->addWidget(programTypeGB, ++iRow, iColumn + 1);
	//fieldLayout->addWidget(commandScriptGB, ++iRow, iColumn + 1);
	//fieldLayout->addWidget(useLogForCompareGB, ++iRow, iColumn + 1);

	QHBoxLayout *buttonLayout = new QHBoxLayout();
	buttonLayout->addStretch();
	buttonLayout->addWidget(m_ptrButtonBox);
	buttonLayout->addStretch();
	
	QVBoxLayout *mainLayout = new QVBoxLayout();
	//mainLayout->addStretch();
	mainLayout->addLayout(fieldLayout);
	mainLayout->addLayout(buttonLayout);
	mainLayout->addStretch();
	
	setLayout(mainLayout);
	
}

void QfcFileEditor::
InitCurrentState()
{
	std::string strParentDir  = m_ptrMainWindow->GetFilePathText();
	//std::cout << strParentDir << std::endl;
	//if (strParentDir.find_last_of('/') == strParentDir.size())	{
	//	strParentDir.erase(strParentDir.end() -1 );
	//}	
	const std::string strQfcFile = strParentDir + (m_ptrMainWindow->GetQAFTable()->item(m_ptrMainWindow->GetQAFTable()->currentRow(), 0))->text().toStdString();
        m_ptrParser->ReadQfcFile(strQfcFile);
	//std::cout << strQfcFile << std::endl;
	m_strCurrentFileName = m_ptrParser->GetFileName();
	m_strCurrentTestName = m_ptrParser->GetTestName();
	m_strCurrentTestDescription = m_ptrParser->GetTestDescription();
	m_strCurrentCommandScript = m_ptrParser->GetCommandScript();
	m_strCurrentUseLogForCompare = m_ptrParser->GetUseLogForCompare();
	m_strCurrentMinSWVersion = m_ptrParser->GetMinSWVersion();
	m_strCurrentMaxSWVersion = m_ptrParser->GetMaxSWVersion();
	m_strCurrentTestStatus = m_ptrParser->GetTestStatus();
	m_strCurrentTestType = m_ptrParser->GetTestTypeName();
	m_strCurrentTesterType = m_ptrParser->GetTesterTypeName();
	m_strCurrentTesterMode = m_ptrParser->GetTesterModeName();
	m_strCurrentTestResultType = m_ptrParser->GetTestResultTypeName();
	m_strCurrentFixtureType = m_ptrParser->GetLoadBoardName();
	m_strCurrentProgramType = m_ptrParser->GetProgramTypeName();
	m_strCurrentMaxTestTime = m_ptrParser->GetMaxTestTime();
	
}
void QfcFileEditor::
InitCommandScript()
{
	
	AddItemToComboBox(m_ptrCommandScript, "False");
	AddItemToComboBox(m_ptrCommandScript, "True");
	m_ptrCommandScript->setEditable(true);
	int iCount = m_ptrCommandScript->count();
	QStringList strList;
	for ( int i = 0; i <= iCount; ++i) {
		strList << m_ptrCommandScript->itemText(i);
	}
	QCompleter *completer = new QCompleter(strList, this);
	m_ptrCommandScript->setCompleter(completer);

}

void QfcFileEditor::
InitUseLogForCompare()
{
	AddItemToComboBox(m_ptrUseLogForCompare, "False");
	AddItemToComboBox(m_ptrUseLogForCompare, "True");
	m_ptrUseLogForCompare->setEditable(true);
	int iCount = m_ptrUseLogForCompare->count();
	QStringList strList;
	for ( int i = 0; i <= iCount; ++i) {
		strList << m_ptrUseLogForCompare->itemText(i);
	}
	QCompleter *completer = new QCompleter(strList, this);
	m_ptrUseLogForCompare->setCompleter(completer);
}
void QfcFileEditor::InitMinSWVersion()
{
	m_ptrMinSWVersion->setEditable(true);
	int iCount = m_ptrMinSWVersion->count();
	QStringList strList;
	for ( int i = 0; i <= iCount; ++i) {
		strList << m_ptrMinSWVersion->itemText(i);
	}
	QCompleter *completer = new QCompleter(strList, this);
	m_ptrMinSWVersion->setCompleter(completer);
}
void QfcFileEditor::
InitMaxSWVersion()
{
	m_ptrMaxSWVersion->setEditable(true);
	int iCount = m_ptrMaxSWVersion->count();
	QStringList strList;
	for ( int i = 0; i <= iCount; ++i) {
		strList << m_ptrMaxSWVersion->itemText(i);
	}
	QCompleter *completer = new QCompleter(strList, this);
	m_ptrMaxSWVersion->setCompleter(completer);
}
void QfcFileEditor::
InitTestStatus()
{
	AddItemToComboBox(m_ptrTestStatus, "False");
	AddItemToComboBox(m_ptrTestStatus, "True");
	m_ptrTestStatus->setEditable(true);
	int iCount = m_ptrTestStatus->count();
	QStringList strList;
	for ( int i = 0; i <= iCount; ++i) {
		strList << m_ptrTestStatus->itemText(i);
	}
	QCompleter *completer = new QCompleter(strList, this);
	m_ptrTestStatus->setCompleter(completer);
}
void QfcFileEditor::
InitTestType()
{
	std::map<std::string, std::string> mapTestType = m_ptrParser->GetTestTypeNameMap();
	for (ITER it = mapTestType.begin(); it != mapTestType.end(); ++it) {
		AddItemToComboBox(m_ptrTestType, (*it).second.c_str() );
	}
	m_ptrTestType->setEditable(true);
	int iCount = m_ptrTestType->count();
	QStringList strList;
	for ( int i = 0; i <= iCount; ++i) {
		strList << m_ptrTestType->itemText(i);
	}
	QCompleter *completer = new QCompleter(strList, this);
	m_ptrTestType->setCompleter(completer);
}
void QfcFileEditor::
InitTesterType()
{
	std::map<std::string, std::string> mapTesterType = m_ptrParser->GetTesterTypeNameMap();
	for (ITER it = mapTesterType.begin(); it != mapTesterType.end(); ++it) {
		m_ptrTesterType->AddItem(new QListWidgetItem( ((*it).second).c_str()), "right");
	}
	//m_ptrTesterType->setCurrentLeftItems(m_ptrTesterType->getLeftListWidget()->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard));
}
void QfcFileEditor::
InitTesterMode()
{
	std::map<std::string, std::string> mapTesterMode = m_ptrParser->GetTesterModeNameMap();
	for (ITER it = mapTesterMode.begin(); it != mapTesterMode.end(); ++it) {
		//std::cout << ((*it).second).c_str() << "   fdgfg"  << std::endl;
	 	m_ptrTesterMode->AddItem(new QListWidgetItem (((*it).second).c_str()), "right" );
	}
	//m_ptrTesterMode->setCurrentLeftItems(m_ptrTesterMode->getLeftListWidget()->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard));
}
void QfcFileEditor::
InitTestResultTypeLineEdits()
{
	QString str = m_strCurrentTestResultType.c_str();
	QStringList strList = str.split(QString(","), QString::SkipEmptyParts);
	QString str1 = "", str2 = "";
	for (int i = 0; i < strList.size(); ++i) {
		if (strList[i].contains("cmp", Qt::CaseInsensitive)) {
			str2.append(strList[i]);
			str2.append(",");
		} else {
			str1.append(strList[i]);
		}
	}
	if  ( str2 == "") {
		m_ptrTestResultTypeLineEdit2->setText("NoCmp");
	} else {
		std::string stdStr = str2.toStdString();
		stdStr = stdStr.substr(0, stdStr.find_last_of(','));
		str2 = stdStr.c_str();
		m_ptrTestResultTypeLineEdit2->setText(str2);
	}
	m_ptrTestResultTypeLineEdit1->setText(str1);

}
void QfcFileEditor::
InitTestResultType()
{
//	std::map<std::string, std::string> mapTestResultType = m_ptrParser->GetTestResultTypeNameMap();
//	for (ITER it = mapTestResultType.begin(); it != mapTestResultType.end(); ++it) {
//		//std::cout << (*it).second << "   fdgfg"  << std::endl;
//		AddItemToComboBox(m_ptrTestResultType, (*it).second.c_str() );
//	}
//	m_ptrTestResultType->setEditable(true);
//	int iCount = m_ptrTestResultType->count();
//	QStringList strList;
//	for ( int i = 0; i <= iCount; ++i) {
//		strList << m_ptrTestResultType->itemText(i);
//	}
//	QCompleter *completer = new QCompleter(strList, this);
//	//completer->setCompletionMode(QCompleter::InlineCompletion);
//	m_ptrTestResultType->setCompleter(completer);
}
void QfcFileEditor::
InitFixtureType()
{
	std::map<const std::string, const std::string> mapLBList = m_ptrParser->GetLoadBoardNameMap();
	QStringList strList;
	for (CONST_ITER it = mapLBList.begin(); it != mapLBList.end(); ++it) {
		//std::cout << (*it).second << "   fdgfg"  << (*it).first << std::endl;
		m_ptrFixtureType->AddItem(new QListWidgetItem(((*it).second).c_str()), "right" );
	}
}
void QfcFileEditor::
InitProgramType()
{
	std::map<std::string, std::string> mapProgramType = m_ptrParser->GetProgramTypeNameMap();
	for (ITER it = mapProgramType.begin(); it != mapProgramType.end(); ++it) {
		AddItemToComboBox(m_ptrProgramType, (*it).second.c_str() );
	}
	m_ptrProgramType->setEditable(true);
	int iCount = m_ptrProgramType->count();
	QStringList strList;
	for ( int i = 0; i <= iCount; ++i) {
		strList << m_ptrProgramType->itemText(i);
	}
	QCompleter *completer = new QCompleter(strList, this);
	m_ptrProgramType->setCompleter(completer);
}
void QfcFileEditor::
CreateEvents()
{
    connect(m_ptrButtonBox, SIGNAL(accepted()), this, SLOT(OnOkButtonClicked()));
       connect(m_ptrButtonBox, SIGNAL(rejected()), this, SLOT(reject()));
    
       connect(m_ptrEditTesterModeButton, SIGNAL(clicked()), this, SLOT(OnEditTesterModeButtonClicked()));
       connect(m_ptrEditTesterTypeButton, SIGNAL(clicked()), this, SLOT(OnEditTesterTypeButtonClicked()));
       connect(m_ptrEditFixtureTypeButton, SIGNAL(clicked()), this, SLOT(OnEditFixtureTypeButtonClicked()));
       connect(m_ptrEditTestResultTypeButton1, SIGNAL(clicked()), this, SLOT(OnEditTestResultTypeButton1Clicked()));
       connect(m_ptrEditTestResultTypeButton2, SIGNAL(clicked()), this, SLOT(OnEditTestResultTypeButton2Clicked()));
}
void QfcFileEditor::
OnEditTestResultTypeButton1Clicked()
{
	m_ptrTestResultType = new QAFListBox("radioButton");
	std::map<std::string, std::string> mapTestResultType = m_ptrParser->GetTestResultTypeNameMap();
	for (ITER it = mapTestResultType.begin(); it != mapTestResultType.end(); ++it) {
		QString str = (*it).second.c_str();
		if (! str.contains("cmp", Qt::CaseInsensitive)) {
			m_ptrTestResultType->AddRadioItem(new QListWidgetItem(str));
		}
	}
	m_ptrTestResultType->setCurrentItem(m_ptrTestResultTypeLineEdit1->text().toStdString());
	if( m_ptrTestResultType->exec()) {
		m_ptrTestResultTypeLineEdit1->setText(m_ptrTestResultType->getCurrentItem().c_str());
	}
	delete m_ptrTestResultType;
}
void QfcFileEditor::
OnEditTestResultTypeButton2Clicked()
{
	m_ptrTestResultType = new QAFListBox("checkBox");
	std::map<std::string, std::string> mapTestResultType = m_ptrParser->GetTestResultTypeNameMap();
	for (ITER it = mapTestResultType.begin(); it != mapTestResultType.end(); ++it) {
		QString str = (*it).second.c_str();
		if ( str.contains("cmp", Qt::CaseInsensitive)) {
			m_ptrTestResultType->AddCheckBoxItem(new QListWidgetItem(str));
		}
	}
	if (! m_ptrTestResultTypeLineEdit2->text().contains("NoCmp", Qt::CaseInsensitive)) {
		m_ptrTestResultType->setCurrentItemToCheckBox(m_ptrTestResultTypeLineEdit2->text().toStdString());
	}
	if( m_ptrTestResultType->exec()) {
		m_ptrTestResultTypeLineEdit2->setText(m_ptrTestResultType->getCurrentItemFromCheckBox().c_str());
		if (m_ptrTestResultTypeLineEdit2->text().isEmpty()) {
			m_ptrTestResultTypeLineEdit2->setText("NoCmp");
		}
	}
	delete m_ptrTestResultType;
}
void QfcFileEditor::
OnEditTesterModeButtonClicked()
{
	m_ptrTesterMode = new QAFListBox();
	QString str = m_ptrTesterModeLineEdit->text();
	QStringList strList = str.split(QString(","), QString::SkipEmptyParts);
	for ( int i = 0; i < strList.size(); ++i) {
		m_ptrTesterMode->AddItem(new QListWidgetItem(strList[i]), "left");
	}	
	InitTesterMode();
	if (m_ptrTesterMode->exec()) {
		m_ptrTesterModeLineEdit->setText((m_ptrTesterMode->getLeftListWidgetText()).c_str());	
		//return;
	}
	delete m_ptrTesterMode;
}

void QfcFileEditor::
OnEditTesterTypeButtonClicked()
{
    m_ptrTesterType = new QAFListBox();
    QString str = m_ptrTesterTypeLineEdit->text();
    QStringList strList = str.split(QString(","), QString::SkipEmptyParts);
    for ( int i = 0; i < strList.size(); ++i) {
        m_ptrTesterType->AddItem(new QListWidgetItem(strList[i]), "left");
    }
    InitTesterType();
    if (m_ptrTesterType->exec()) {
        m_ptrTesterTypeLineEdit->setText((m_ptrTesterType->getLeftListWidgetText()).c_str());	
        //return;
    }
    delete m_ptrTesterType;
    
}

void QfcFileEditor::
OnEditFixtureTypeButtonClicked()
{
    m_ptrFixtureType = new QAFListBox();
    QString str = m_ptrFixtureTypeLineEdit->text();
    QStringList strList = str.split(QString(","), QString::SkipEmptyParts);
    for ( int i = 0; i < strList.size(); ++i) {
        m_ptrFixtureType->AddItem(new QListWidgetItem(strList[i]), "left");
    }
    InitFixtureType();
    if (m_ptrFixtureType->exec()) {
        m_ptrFixtureTypeLineEdit->setText((m_ptrFixtureType->getLeftListWidgetText()).c_str());	
    //  return;
    }
    delete m_ptrFixtureType;
}

void QfcFileEditor::
OnOkButtonClicked()
{
    std::string strQfcFileName = m_strCurrentFileName.substr((m_strCurrentFileName.find_last_of('/') + 1), m_strCurrentFileName.size());
    
    if (isCurrentStateChanged()) {
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Question );
        msgBox.setText(tr("The %1 file has been changed.\n Do you want to save changes ?\n" ).arg(strQfcFileName.c_str()));
        msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard);
        msgBox.setDefaultButton(QMessageBox::Discard);
        
        if (QMessageBox::Discard == msgBox.exec()) {
        reject();
        } else  { //if (QMessageBox::Save == msgBox.exec() ) {
            SaveCurrentState();
            //saveFile
            accept();
        }
        
    } else {
        accept();
    }
}

bool QfcFileEditor::
isCurrentStateChanged()
{
//	std::cout << m_ptrTestName->text().toStdString() << " => " << m_strCurrentTestName << std::endl;
	QStringList strList;
	QString strTestResult = "";
	if (m_ptrTestResultTypeLineEdit2->text().toStdString() == "NoCmp") {
		strTestResult = m_ptrTestResultTypeLineEdit1->text();
	} else {
		strList  << m_ptrTestResultTypeLineEdit1->text() << m_ptrTestResultTypeLineEdit2->text();	
		strTestResult = strList.join(",");
	}
	return !((m_ptrTestName->text().toStdString() ==  m_strCurrentTestName )  &&
		(isEqual(m_ptrTestDescription->text().toStdString() , m_strCurrentTestDescription )) &&
		(isEqual(m_ptrMinSWVersion->currentText().toStdString() , m_strCurrentMinSWVersion )) &&
		(isEqual(m_ptrMaxSWVersion->currentText().toStdString() , m_strCurrentMaxSWVersion )) &&
		(m_ptrMaxTestTime->value() == atoi(m_strCurrentMaxTestTime.c_str()) ) &&
		(isEqual(m_ptrCommandScript->currentText().toStdString() , m_strCurrentCommandScript )) &&
		(isEqual(m_ptrUseLogForCompare->currentText().toStdString() , m_strCurrentUseLogForCompare) ) &&
		(isEqual(m_ptrFixtureTypeLineEdit->text().toStdString(), m_strCurrentFixtureType)) &&
		(isEqual(strTestResult.toStdString(), m_strCurrentTestResultType ) )&&
		(isEqual(m_ptrTestType->currentText().toStdString(), m_strCurrentTestType)) &&
		(isEqual(m_ptrTesterTypeLineEdit->text().toStdString(), m_strCurrentTesterType)) &&
		(isEqual(m_ptrTesterModeLineEdit->text().toStdString(), m_strCurrentTesterMode)) &&
		(isEqual(m_ptrProgramType->currentText().toStdString() , m_strCurrentProgramType)) &&
		(isEqual(m_ptrTestStatus->currentText().toStdString() , m_strCurrentTestStatus ))
		); 
}
bool QfcFileEditor::
isEqual (std::string a_str1, std::string a_str2)
{
	if (a_str1 == "" && a_str2 == "") {
		return true;
	}
	QString str1 = a_str1.c_str();
	QStringList strList1 = str1.split(QString(","), QString::SkipEmptyParts);
	QString str2 = a_str2.c_str();
	QStringList strList2 = str2.split(QString(","), QString::SkipEmptyParts);
	int vecSize;
	if ( strList2.size() != strList1.size()) {
		return false;
		vecSize = strList2.size();
	}else {
		vecSize = strList1.size();
	}
	std::vector<int> vec;
	for (int i = 0; i < vecSize; ++i) {
		vec.push_back(0);
	}
	for (int i = 0; i < strList1.size(); ++i ) {
		for (int j = 0; j < strList2.size(); ++j) {
			if (strList2[j] == strList1[i]) {
				vec[i] = 1;
			}
		}
	}
  	 
	for (unsigned i = 0; i != vec.size(); ++i) {
		if (vec[i] == 0) {
			return false;
		}
	}
	return true;
}

void QfcFileEditor::
closeEvent(QCloseEvent* event)
{
    if (event->isAccepted()) {
        if (isCurrentStateChanged()) {
            QMessageBox msgBox;
            msgBox.setIcon( QMessageBox::Question );
            msgBox.setText(tr("The %1 file has benn changed.\n Do you want to save changes ?\n" ).arg(m_strCurrentTestName.c_str()));
            msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard);
            msgBox.setDefaultButton(QMessageBox::Discard);
            
            if (QMessageBox::Discard == msgBox.exec() ) {
            accept();
            } 
            else  { //if (QMessageBox::Save == msgBox.exec() ) {
                SaveCurrentState();
                accept();
                //event->ignore();
            }
        }
        else {
            accept();
        }
    }
    else {
        QDialog::closeEvent(event);
    }
}


void QfcFileEditor::
SaveCurrentState()
{
    //std::cout << m_strCurrentTestName << std::endl;
    m_strCurrentTestName = m_ptrTestName->text().toStdString();
    //std::cout << m_strCurrentTestName << std::endl;
    m_strCurrentTestDescription = m_ptrTestDescription->text().toStdString();
    m_strCurrentCommandScript = m_ptrCommandScript->currentText().toStdString();
    m_strCurrentUseLogForCompare = m_ptrUseLogForCompare->currentText().toStdString();
    m_strCurrentMinSWVersion = m_ptrMinSWVersion->currentText().toStdString();
    m_strCurrentMaxSWVersion = m_ptrMaxSWVersion->currentText().toStdString();
    m_strCurrentTestStatus = m_ptrTestStatus->currentText().toStdString();
    m_strCurrentTestType = m_ptrTestType->currentText().toStdString();
    //m_strCurrentTesterType = m_ptrTesterType->getLeftListWidgetText();
    m_strCurrentTesterType = m_ptrTesterTypeLineEdit->text().toStdString();
    //m_strCurrentTesterMode = m_ptrTesterMode->getLeftListWidgetText();
    m_strCurrentTesterMode = m_ptrTesterModeLineEdit->text().toStdString();
    
    //  sav .qfc file as .qas.bak 
    std::string strCmd = "sh -c \"cp " + m_strCurrentFileName + " " + m_strCurrentFileName + ".bak \""; 
    system(strCmd.c_str());
    //---------------------------------------
    QStringList strList;
    if (m_ptrTestResultTypeLineEdit2->text().toStdString() == "NoCmp") {
        m_strCurrentTestResultType = m_ptrTestResultTypeLineEdit1->text().toStdString();
    } else {
        strList  << m_ptrTestResultTypeLineEdit1->text() << m_ptrTestResultTypeLineEdit2->text();	
        QString strTestResult = strList.join(",");
        m_strCurrentTestResultType = strTestResult.toStdString();
    }
    
    m_strCurrentFixtureType = m_ptrFixtureTypeLineEdit->text().toStdString();
    //m_strCurrentFixtureType = m_ptrFixtureType->getLeftListWidgetText();
    m_strCurrentProgramType = m_ptrProgramType->currentText().toStdString();
    
    std::ostringstream oss(std::ostringstream::out);
    oss << m_ptrMaxTestTime->value();
    m_strCurrentMaxTestTime = oss.str();
    m_ptrParser->SetFileName(m_strCurrentFileName);
    //std::cout << "Current Name " <<  m_strCurrentTestName << std::endl;
    m_ptrParser->SetTestName(m_strCurrentTestName);
    //std::cout << "Current Description" << m_strCurrentTestDescription << std::endl << std::flush;
    m_ptrParser->SetTestDescription(m_strCurrentTestDescription);
    m_ptrParser->SetMinSWVersion(m_strCurrentMinSWVersion);
    m_ptrParser->SetMaxSWVersion(m_strCurrentMaxSWVersion);
    m_ptrParser->SetTestStatus(m_strCurrentTestStatus);
    m_ptrParser->SetTestType(m_strCurrentTestType);
    m_ptrParser->SetMaxTestTime(m_strCurrentMaxTestTime);
    m_ptrParser->SetTesterMode(m_strCurrentTesterMode);
    m_ptrParser->SetTesterType(m_strCurrentTesterType);
    m_ptrParser->SetTestResultType(m_strCurrentTestResultType);
    //std::cout << "Current FixtureType" << m_strCurrentFixtureType << std::endl << std::flush;
    m_ptrParser->SetFixtureType(m_strCurrentFixtureType);
    m_ptrParser->SetProgramType(m_strCurrentProgramType);
    m_ptrParser->SetCommandScript(m_strCurrentCommandScript);
    m_ptrParser->SetUseLogForCompare(m_strCurrentUseLogForCompare);
    m_ptrParser->WriteQfcFile(m_strCurrentFileName);
}

void QfcFileEditor::
AddItemToComboBox(QComboBox* a_comboBox, const std::string& a_str)
{
    QString str = a_str.c_str();
    a_comboBox->setDuplicatesEnabled(false);
    a_comboBox->setInsertPolicy(QComboBox::NoInsert);
    int itemCount = a_comboBox->count();
    bool isExists = false;
    for ( int j = 0; j <= itemCount; ++j ) {
        if (a_comboBox->itemText(j).toStdString() == str.toStdString()) {
            isExists = true;
        }
    }
    if (! isExists) {
        a_comboBox->addItem(str);
    }
    
}
QfcFileEditor::~QfcFileEditor()
{ 
    delete m_ptrParser;
} 

