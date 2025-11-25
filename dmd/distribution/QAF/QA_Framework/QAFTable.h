#ifndef _QAF_TABLE_TAB_
#define _QAF_TABLE_TAB_

#include <QMainWindow>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <vector>
#include <map>

#include "QAFMainWindow.h"
#include "QAFRunTestTab.h"
#include "RunTest.h"

class QAFMainWindow;
class QTableWidget;
class RunTest;

class TestCases;

class QAFTable : public QTableWidget
{
    Q_OBJECT
public:
    QAFTable(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);

    virtual ~QAFTable();
     
    void AddUnitTests(const std::vector<TestCases> a_vecTestCases1, int newItemCount = 0);
        
    const std::string GetRowColTestPath(int a_iRow, int a_iCol) const;//                              { return item(a_iRow, a_iCol)->text().toStdString(); }
    const std::string GetTestPath() const                                                          { return m_strUTPath; }
    void GetSelectedTestCases(std::map<int, std::string > &mapSelectedTestCases ) const;
    const std::string GetrTrilliumDir() const                                                      { return  m_strTrilliumDir; }
    const std::string GetLogFilePath(int a_iRow = 0) const;
    
    void SetTableItem(int a_iRow, int a_iCol, std::string a_strName, int a_iIsCheck = 0);
    void SetCurrentRow(int a_iRow);
    void SetTrilliumDir(const std::string &a_strTrilliumDir);
    void InsertTableItemText(int a_iRow, int a_iCol, std::string a_strName, int a_iIsCheck = 0);
    
    void UpdateLogOutput();
    RunTest *m_ptrRunTest;
    
private slots:
      /*virtual*/ void OnTableSectionClicked();
      /*virtual*/ void OnTableCellClicked();
      /*virtual*/ void OnTableCellDoubleClicked();
      /*virtual*/ void OnHeaderClicked(int a_ptrHeader);
    
private:
    void CreateWidgets();
    virtual void CreateEvents();

    std::string m_strUTPath;
    QAFMainWindow *m_ptrMainWindow;
    std::string m_strTrilliumDir;
};

#endif // _QAF_TABLE_TAB_



