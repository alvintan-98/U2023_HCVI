#include <QtGui>
#include <iostream>
#include <QBasicTimer>
#include "QAFLogOutputTab.h"
#include "QAFTable.h"
#include "RunTest.h"
#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include <boost/lexical_cast.hpp>

QAFTable::QAFTable(QWidget *parent, QAFMainWindow *a_ptr)
                                      : QTableWidget(parent),
                                        m_strUTPath(""),
                                        m_ptrRunTest(new RunTest()),
                                        m_ptrMainWindow(a_ptr),
                                        m_strTrilliumDir("")
{
               
    
    CreateWidgets();
    CreateEvents();

}

QAFTable::~QAFTable()
{
    delete m_ptrRunTest;
}

void QAFTable::
CreateWidgets()
{
// Test Cases Table
    setRowCount(0);
    setColumnCount(12);
    setShowGrid(true);
    hideColumn(8);
    hideColumn(9);
    hideColumn(10);
    hideColumn(11);
        
    QTableWidgetItem *valuesHeaderItem_0 = new QTableWidgetItem(tr("Test Case"));
    valuesHeaderItem_0->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
    valuesHeaderItem_0->setCheckState(Qt::Checked);
    setHorizontalHeaderItem(0, valuesHeaderItem_0);
    
    QTableWidgetItem *valuesHeaderItem_1 = new QTableWidgetItem(tr("Test Type"));
    setHorizontalHeaderItem(1, valuesHeaderItem_1);

    QTableWidgetItem *valuesHeaderItem_2 = new QTableWidgetItem(tr("Status"));
    setHorizontalHeaderItem(2, valuesHeaderItem_2);

    QTableWidgetItem *valuesHeaderItem_3 = new QTableWidgetItem(tr("Result"));
    setHorizontalHeaderItem(3, valuesHeaderItem_3);

    QTableWidgetItem *valuesHeaderItem_4 = new QTableWidgetItem(tr("Time"));
    setHorizontalHeaderItem(4, valuesHeaderItem_4);

    QTableWidgetItem *valuesHeaderItem_5 = new QTableWidgetItem(tr("Fail Reason"));
    setHorizontalHeaderItem(5, valuesHeaderItem_5);

    QTableWidgetItem *valuesHeaderItem_6 = new QTableWidgetItem(tr("Load Board"));
    setHorizontalHeaderItem(6, valuesHeaderItem_6);
    
    QTableWidgetItem *valuesHeaderItem_7 = new QTableWidgetItem(tr("Log File"));
    valuesHeaderItem_7->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
    valuesHeaderItem_7->setCheckState(Qt::Checked);
    setHorizontalHeaderItem(7, valuesHeaderItem_7);
    
    QTableWidgetItem *valuesHeaderItem_8 = new QTableWidgetItem(tr("Full Unit Test Path"));
    setHorizontalHeaderItem(8, valuesHeaderItem_8);
        
    QTableWidgetItem *valuesHeaderItem_9 = new QTableWidgetItem(tr("Sort LoadBoard"));
    setHorizontalHeaderItem(9, valuesHeaderItem_9);
    setSortingEnabled(true);

}

void QAFTable::
CreateEvents()
{
   //   --- Events -- 
    connect (verticalHeader(), SIGNAL(sectionClicked(int )), this, SLOT(OnTableSectionClicked()) );          // QTableWidget Section section Clicked 
    connect (this, SIGNAL(cellClicked(int, int)), this, SLOT(OnTableCellClicked()) );             // QTableWidget Cell Clicked
    connect (this, SIGNAL(cellDoubleClicked(int, int)), this, SLOT(OnTableCellDoubleClicked()));    // Cell Double clicked
    connect (horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(OnHeaderClicked(int)));    // Clicked on header for sortItems
}

void QAFTable::OnHeaderClicked(int a_ptrHeader)
{
	static bool isAscending = false;
	if ( a_ptrHeader == 6 ) {
		if (m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSortLoadBoard()->isChecked()) {
			isAscending = true;
		}
		if (!isAscending) {
			sortItems(10, Qt::AscendingOrder); //9
			isAscending = !isAscending;
			m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSortLoadBoard()->setCheckState(Qt::Checked);
		} else {
			sortItems(10, Qt::DescendingOrder); //9
			isAscending = !isAscending;
			m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSortLoadBoard()->setCheckState(Qt::Unchecked);
		}
 	}
}

void QAFTable::
UpdateLogOutput()
{
    m_strUTPath = GetRowColTestPath(currentRow(), 0);
    if ( item(currentRow(), 7) )
    {
        std::string srUtDir = m_ptrMainWindow->GetFilePathText() +
            item(currentRow(), 0)->text().toStdString().substr(0,(item(currentRow(), 0)->text().toStdString().find_last_of('/') + 1));
            
        std::string strLogPath = item(currentRow(), 7)->text().toStdString();
        m_ptrMainWindow->GetQAFOutputTabs()->GetLogFileOutputTab()->OpenLogFile( srUtDir + strLogPath );
    }
}

const std::string QAFTable::GetLogFilePath(int a_iRow) const
{
       std::string srUtDir = m_ptrMainWindow->GetFilePathText() +
            item(a_iRow, 0)->text().toStdString().substr(0,(item(a_iRow, 0)->text().toStdString().find_last_of('/') + 1));
            
       std::string strLogPath = item(a_iRow, 7)->text().toStdString();
   
    return (srUtDir + strLogPath);
}

std::string int2string(long long a)
{
	std::stringstream ss;
	ss << a;
	std::string result;
	ss >> result;
	return result;
}

void QAFTable::AddUnitTests(const std::vector<TestCases> a_vecTestCases1, int newItemCount)
{
//     m_ptrRunTest->SetUnitTestDir(a_vecTestCases1[0].m_strRootPath);
	setRowCount(a_vecTestCases1.size()); 
	for (size_t i = a_vecTestCases1.size() - newItemCount; i < a_vecTestCases1.size(); i++) {
        	m_ptrRunTest->SetUnitTestDir(a_vecTestCases1[i].m_strRootPath);
        	m_ptrRunTest->TestInitialaze(a_vecTestCases1[i].m_strTestCases);

		SetTableItem(i, 0, a_vecTestCases1[i].m_strTestCases.c_str(), 1);
		SetTableItem(i, 1, m_ptrRunTest->GetTestType());
		if (m_ptrRunTest->GetTestStatus().compare("False") == 0) {
			SetTableItem(i, 2, "Disabled");
			item(i, 0)->setFlags(Qt::ItemIsEditable);
		} else {
			SetTableItem(i, 2, "Pending");
		}
		SetTableItem(i, 3, "N/A");
		SetTableItem(i, 4, "N/A");
		SetTableItem(i, 5, "N/A");
		SetTableItem(i, 6, m_ptrRunTest->GetLoadBoardName());
		SetTableItem(i, 7, m_ptrRunTest->GetLogFile(), 1);
		SetTableItem(i, 8, a_vecTestCases1[i].m_strRootPath);
		if (m_ptrRunTest->GetLoadBoardName() == "None" ) {
			SetTableItem(i, 10, "");
		} else {
			SetTableItem(i, 10, item(i,6)->text().toStdString());
		}
		SetTableItem(i, 11, int2string(m_ptrRunTest->GetLoadBoardNumber()));
		if (m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSortLoadBoard()->isChecked()) {
			sortItems (10, Qt::AscendingOrder );
		}
	}
	setColumnWidth(7, 200);
	setColumnWidth(0, 400);   
}

void QAFTable::
SetTableItem(int a_iRow, int a_iCol, std::string a_strName, int a_iIsCheck)
{
    QTableWidgetItem *ptrItem = new QTableWidgetItem(a_strName.c_str());
    ptrItem->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
    
    if ( a_strName == "Fail") {
        ptrItem->setBackground(QBrush(QColor(255, 0, 0)));
    }
    else if (a_strName == "Pass") {
        ptrItem->setBackground(QBrush(QColor(0, 255, 0)));
    }

    if ( 1 == a_iIsCheck )
      ptrItem->setCheckState(Qt::Unchecked);
    else if ( 2 == a_iIsCheck )
      ptrItem->setCheckState(Qt::Checked);
          
    setItem(a_iRow, a_iCol, ptrItem);
}

void QAFTable::
InsertTableItemText(int a_iRow, int a_iCol, std::string a_strName, int a_iIsCheck)
{
a_iIsCheck = 0;
    QTableWidgetItem *ptrItem = item(a_iRow, a_iCol);
    ptrItem->setText(a_strName.c_str());
    if ( a_strName == "Fail")     {
        ptrItem->setBackground(QBrush(QColor(255, 0, 0)));
    }
    else if (a_strName == "Pass") {
        ptrItem->setBackground(QBrush(QColor(0, 255, 0)));
    }
    else if (a_strName == "Running") {
        ptrItem->setBackground(QBrush(QColor(128, 0, 255)));
        item(a_iRow, 5)->setText("");
        item(a_iRow, 4)->setText("");
        item(a_iRow, 3)->setText("");
        item(a_iRow, 3)->setBackground(QColor(255, 255, 255));
    }
    else {
        ptrItem->setBackground(QBrush(QColor(255, 255, 255)));
   }
}
const std::string QAFTable::
GetRowColTestPath(int a_iRow, int a_iCol) const
{ 

    if (!item(a_iRow, a_iCol))
        return "Not Avelibale";
    else 
        return item(a_iRow, a_iCol)->text().toStdString();

}

void QAFTable::
OnTableCellClicked()
{ 
    selectRow(currentRow());
    m_strUTPath = GetRowColTestPath(currentRow(), 0);

    if ( item(currentRow(), 7) )
    {
    m_ptrMainWindow->SetCurrentFilePath(item(currentRow(), 8)->text().toStdString());
    std::string srUtDir = m_ptrMainWindow->GetFilePathText() +
        item(currentRow(), 0)->text().toStdString().substr(0,(item(currentRow(), 0)->text().toStdString().find_last_of('/') + 1));
        
    std::string strLogPath = item(currentRow(), 7)->text().toStdString();
    m_ptrMainWindow->GetQAFOutputTabs()->GetLogFileOutputTab()->OpenLogFile( srUtDir + strLogPath );
        
    std::string strReadMePath = srUtDir + "README.txt";   
    m_ptrMainWindow->GetQAFOutputTabs()->GetReadMeOutputTab()->OpenReadMeFile( strReadMePath );
}
}

void QAFTable::
OnTableSectionClicked()
{
    m_strUTPath = GetRowColTestPath(currentRow(), 0);
}

void QAFTable::
GetSelectedTestCases(std::map<int, std::string > &mapSelectedTestCases ) const
{
    for (int i = 0; i < rowCount(); ++i) {
        if ( item(i, 0)->checkState() == Qt::Checked) {
//             mapSelectedTestCases[i] =  m_ptrMainWindow->GetFilePathText() + item(i, 0)->text().toStdString();
            mapSelectedTestCases[i] = item(i, 8)->text().toStdString() + item(i, 0)->text().toStdString();
        }
    }
}
void QAFTable::
OnTableCellDoubleClicked()
{
    m_ptrMainWindow->GetQAFOutputTabs()->setCurrentIndex(1);
}

void QAFTable::
SetTrilliumDir(const std::string &a_strTrilliumDir)
{
    m_strTrilliumDir = a_strTrilliumDir;
}

void QAFTable::
SetCurrentRow(int a_iRow) 
{
    scrollToItem(item(a_iRow, 1), QAbstractItemView::EnsureVisible);
    //selectRow(a_iRow);
    
}




