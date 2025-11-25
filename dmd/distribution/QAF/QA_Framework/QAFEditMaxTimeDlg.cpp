#include <iostream>
#include <fstream>
#include <QtGui>
#include <dirent.h>
#include <errno.h>
#include "QAFEditMaxTimeDlg.h"


QAFEditMaxTimeDlg::
QAFEditMaxTimeDlg(QWidget *parent) : QDialog(parent),
                                     m_iColumn(0),
                                     m_iRow(0)
{
    setWindowTitle(tr("Open and Edit test_time.csv file"));
    setModal(true);
    setSizeGripEnabled(true);
    resize(740,580);
    m_dlgSize = size();
//--------------------  Get test_time.csv Path --------------------    
    char host[HOST_NAME_MAX];
    gethostname(host, sizeof(host));
    std::string strHostName(host);
    m_strCsvFile =  "/opt/ltx/testers/" + strHostName + "/summary/test_time.csv";
//------------------------------------------------------------------
    CreateWidgets();
    CreateEvents();
    LoadTestTimeFile();
    m_iVisible = -1;
}

QAFEditMaxTimeDlg::~QAFEditMaxTimeDlg()
{
    delete m_ptrCsvTable;
}

void QAFEditMaxTimeDlg::
CreateWidgets()
{
    m_ptrCsvTable = new QTableWidget(this);
    //m_ptrCsvTable->setRowCount(5);
    m_ptrCsvTable->setColumnCount(6);
    //Test Case Name,Max Test Time,Revision,Last Update,Comments
    QTableWidgetItem *testCaseNameHeaderItem = new QTableWidgetItem(tr("Test Case Name"));
    m_ptrCsvTable->setHorizontalHeaderItem(0, testCaseNameHeaderItem);
    
    QTableWidgetItem *maxTestTimeHeaderItem = new QTableWidgetItem(tr("Max Test Time"));
    m_ptrCsvTable->setHorizontalHeaderItem(1, maxTestTimeHeaderItem);

    QTableWidgetItem *revisionHeaderItem = new QTableWidgetItem(tr("Revision"));
    m_ptrCsvTable->setHorizontalHeaderItem(2, revisionHeaderItem);

    QTableWidgetItem *lastUpdateHeaderItem = new QTableWidgetItem(tr("Last Update"));
    m_ptrCsvTable->setHorizontalHeaderItem(3, lastUpdateHeaderItem);
   
    QTableWidgetItem *buildNameHeaderItem = new QTableWidgetItem(tr("Build Name"));
    m_ptrCsvTable->setHorizontalHeaderItem(4, buildNameHeaderItem);
 
    QTableWidgetItem *commentsHeaderItem = new QTableWidgetItem(tr("Comments"));
    m_ptrCsvTable->setHorizontalHeaderItem(5, commentsHeaderItem);

    //     Creating Layouts
    QGridLayout *b_layout = new QGridLayout();
    b_layout->addWidget(m_ptrCsvTable);
    setLayout(b_layout);
}

void QAFEditMaxTimeDlg::
CreateEvents()
{
    connect(m_ptrCsvTable, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(OnItemChanged(QTableWidgetItem*)));
    connect(m_ptrCsvTable, SIGNAL(cellClicked(int, int)), this, SLOT(OnCellClicked(/*int, int*/)));
}

void QAFEditMaxTimeDlg::
SetUpdateTime(int a_iRow, int a_iCol)
{
  char chBuff[50];
  time_t tim=time(NULL);
  tm *now=localtime(&tim);
  snprintf(chBuff, sizeof(chBuff), "%02d/%02d/%04d",
            now->tm_mday, 
            now->tm_mon+1,
            now->tm_year+1900);
  m_ptrCsvTable->item(a_iRow, a_iCol)->setText(chBuff);
}

void QAFEditMaxTimeDlg::OnCellClicked(/*int a_iRow, int a_iColumn*/)
{
    if ( m_iRow != -1 ){
//         SetUpdateTime(m_iRow, 3);
        m_iVisible = -1;
    }
    
}

void QAFEditMaxTimeDlg::OnItemChanged(QTableWidgetItem *a_ptrItem)
{
    QString tempString = a_ptrItem->text();
    bool dOk = false;
    double dTemp = 0.0;
    
    m_iColumn = m_ptrCsvTable->column (a_ptrItem);
    m_iRow = -1;
    if (m_iColumn == 1 || m_iColumn == 2){
        dTemp = tempString.toDouble(&dOk);
        if(!dOk)
        {
            std::string strError("ERROR: Insert only numeric value ");
            QMessageBox errMmsg;
            errMmsg.setIcon( QMessageBox::Critical);
            errMmsg.setText(strError.c_str());
            errMmsg.exec();
        }
        m_iRow = m_ptrCsvTable->row(a_ptrItem);
        if (m_iVisible == -1){
            SetUpdateTime(m_iRow, 3);
        }
    }
}

void QAFEditMaxTimeDlg::
LoadTestTimeFile()
{
m_ptrCsvTable->setRowCount(0);

    QFile CsvFile(m_strCsvFile.c_str());
    if (CsvFile.exists())
    {

        if (CsvFile.open(QFile::ReadWrite))
        {
            QTextStream data(&CsvFile);
            QString text;
            QStringList rows;
            QStringList columns;       
    
            text=data.readLine();
            //rows = text.split(',');
            int iRow = 0;
            while (!data.atEnd()){ 
                text = data.readLine();
                rows = text.split(',');
                m_ptrCsvTable->setRowCount(iRow+1); 
                
                for (int i = 0; i < rows.size(); i++)
                    AddTableItem(iRow, i, rows[i].toStdString());
                
                ++iRow;
            }
            CsvFile.close();
        }
    }
    else
    {
        std::string strError("ERROR: unable to open \"");
        strError.append(m_strCsvFile + " :");
        QMessageBox errMmsg;
        errMmsg.setIcon( QMessageBox::Critical);
        errMmsg.setText(strError.c_str());
        errMmsg.setInformativeText(strerror(errno));
        errMmsg.exec();
    }    
}

void QAFEditMaxTimeDlg::
AddTableItem(int a_iRow, int a_iCol, std::string a_strName)
{
    QTableWidgetItem *ptrItem = new QTableWidgetItem(a_strName.c_str());
    
    if (a_iCol > 0 && a_iCol != 4)
    {
        ptrItem->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable);
        QVariant var(a_strName.c_str());
        ptrItem->setData(Qt::EditRole, var);
        
   }
    else
    {
        ptrItem->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
    }
           
    m_ptrCsvTable->setItem(a_iRow, a_iCol, ptrItem);
}

void QAFEditMaxTimeDlg::
closeEvent(QCloseEvent *event)
{
    if (event->isAccepted()) {
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Question );
        msgBox.setText("Do you want to save the changes?" );
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Yes);
        int res = msgBox.exec();
        if (QMessageBox::Yes == res) {
            m_ptrCsvTable->setCurrentCell(0, 0);
            emit OnCellClicked(/*0, 0*/);
            SaveTestTimeFile();
            accept(); 
        } 
        else if (QMessageBox::Cancel == res){
            event->ignore();
        }
        else
           reject();
    }
    else {
        //std::cout << "Not Accepted" << std::endl;
    }
}

void QAFEditMaxTimeDlg::
SaveTestTimeFile()
{
    QFile CsvFile(m_strCsvFile.c_str());
    if (CsvFile.exists())
    {
        CsvFile.resize(0);
        if (CsvFile.open(QFile::WriteOnly | QFile::Truncate))
        {
            QTextStream data(&CsvFile);
            QStringList strList;
            
            strList << "Test Case Name" << "Max Test Time" << "Revision" << "Last Update"<< "Comments";
            data << strList.join(",") + "\n";
            strList.clear();
            int rowCount = m_ptrCsvTable->rowCount();
            int colCount = m_ptrCsvTable->columnCount();
            
            for ( int i = 0; i < rowCount; ++i )
            {
                strList.clear();
                for( int j = 0; j < colCount; ++j)
                {
//                     strList << "\" " + m_ptrCsvTable->item(i, j)->text() + "\" ";
                    strList << m_ptrCsvTable->item(i, j)->text();
                }
                data << strList.join(",") + "\n";
            }
        }

        CsvFile.close();      
    }
}








