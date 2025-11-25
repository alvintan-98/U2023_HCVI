#ifndef _QAF_EDIT_MAXTESTTIME_
#define _QAF_EDIT_MAXTESTTIME_

#include <QMainWindow>
#include <QDialog>
#include <QTableWidget>
// #include <QComboBox>
 
class QAFEditMaxTimeDlg : public QDialog
{
    Q_OBJECT
public:
    QAFEditMaxTimeDlg(QWidget *parent = 0);
    virtual ~QAFEditMaxTimeDlg(); 
   
private slots:
        void OnItemChanged(QTableWidgetItem *a_ptrItem);
        void OnCellClicked(/*int a_iRow, int a_iColumn*/);
protected :
    virtual void closeEvent(QCloseEvent* event);

private:
    void CreateWidgets();
    virtual void CreateEvents();
    void LoadTestTimeFile();
    void AddTableItem(int a_iRow, int a_iCol, std::string a_strName);
    void SaveTestTimeFile();
    void SetUpdateTime(int a_iRow = 3, int a_iCol = 0);
    QSize m_dlgSize;
    QTableWidget *m_ptrCsvTable;
    std::string m_strCsvFile;
    int m_iColumn;
    int m_iRow;
    int m_iVisible;
};


#endif //_QAF_EDIT_MAXTESTTIME_


