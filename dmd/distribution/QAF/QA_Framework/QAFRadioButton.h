#ifndef _QAF_RADIOBUTTON_
#define _QAF_RADIOBUTTON_

#include <QRadioButton>
#include "QAFMainWindow.h"

class QAFMainWindow;
class QRadioButton;
class QString;

class QAFRadioButton :  public QRadioButton
{
    Q_OBJECT
public:
    QAFRadioButton(const QString &a_strName = "", const std::string &a_strIndex = "0", QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    QAFRadioButton(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFRadioButton() {;}
    
    void SetTagIndex(const std::string &a_strIndex = 0);
    const std::string GetTagIndex() const              { return m_strTagIndex; }
    const std::string GetNameText() const              { return m_strName.toStdString(); }  
         
private slots:
    void OnRButtonClicked();
    
private:
    void CreateWidgets();
    virtual void CreateEvents();
    QAFMainWindow *m_ptrMainWindow;
    QString m_strName;
    std::string m_strTagIndex;
       
};

#endif // _QAF_RADIOBUTTON_

