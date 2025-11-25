#include <QtGui>
#include <QFile>
#include <QDomDocument>
#include <stdio.h>
#include "QAFTestFixtureFilterTab.h"
#include "QAFCheckBox.h"

class XmlStreamLint;

QAFTestFixtureFilterTab::
QAFTestFixtureFilterTab(QWidget *parent, QAFMainWindow *a_ptr) : 
                                                                QWidget(parent),
                                                                m_ptrMainWindow(a_ptr)
{
       
    CreateWidgets();
    CreateEvents();
        
    m_ptrMainWindow->GetGUIOptions()->SetFixtureTypeOptions("9223372036854775807");  

}

void QAFTestFixtureFilterTab::CreateWidgets()
{
	ReadLoadBoardQfcFile(GetLoadBoardFileDir()+"/QafFilters.xml");
	QGridLayout *kk = new QGridLayout();
	unsigned iRow = 0;
	unsigned iColumn = 0;
	for (unsigned i = 0; i < m_vecLoadBoard.size(); ++i) {
		if (i == 0) {
			m_vecLoadBoard[i]->setChecked(true);
		} else {
			m_vecLoadBoard[i]->setChecked(false);
		}
		if (i % 10 == 0) {
			iRow++;
			iColumn = 0;
		}
		kk->addWidget(m_vecLoadBoard[i], iRow, iColumn);
		iColumn++;
	}
	setLayout(kk);
}

void QAFTestFixtureFilterTab::
CreateEvents()
{
//     connect (m_ptrAny, SIGNAL(clicked(bool )), this, SLOT(OnAnyRButtonClicked()));
}

/*std::string QAFTestFixtureFilterTab::GetFixtures()
{
	unsigned long long value_long = 0, tmp = 1;
	char *value_char;
        for (unsigned i = 0; i < m_vecLoadBoard.size(); ++i) {
		if (m_vecLoadBoard[i]->isChecked()) {
			if (i == 0) {
				value_long = -1; //9223372036854775807
			} else {
				value_long = value_long + tmp;
				tmp = tmp * 2;
			}
		}
	}
	sprintf(value_char, "%s", &value_long);
	std::string value_str(value_char);
	std::cout << value_str << std::endl;
	return value_str;
}*/

const std::string QAFTestFixtureFilterTab::
GetLoadBoardFileDir() const
{
    char buf[FILENAME_MAX];
    if (readlink("/proc/self/exe", buf, sizeof(buf)) == -1) {
        return "";
    }

    std::string strSysconPath =  buf;
    strSysconPath = strSysconPath.substr(0, (strSysconPath.find_last_of('/')));
    
    std::string strFile = strSysconPath + "/syscon_request";
    if (!(access(strFile.c_str(), R_OK) == F_OK))
    { 
        strSysconPath = "/vobs/dmd/distribution/QAF";
    }
    
//     std::cout << strSysconPath << std::endl;
    return strSysconPath;
}

int QAFTestFixtureFilterTab::
ReadLoadBoardQfcFile(const std::string &a_strQfcFile)
{
     
    QDomDocument doc("mydocument");
    QFile file(a_strQfcFile.c_str());
    if (!file.open(QIODevice::ReadOnly))
        return 1;
    if (!doc.setContent(&file)) {
        file.close();
        return 1;
    }
    file.close();
    
    QDomElement docElem = doc.documentElement();
//      std::cout << docElem.nodeName().toStdString() << std::endl;
    QDomNode n = docElem.firstChild();
    while(!n.isNull()) {
        QDomElement e = n.toElement(); // try to convert the node to an element.
        if(!e.isNull()) {
//              std::cout << qPrintable(e.tagName()) << std::endl; // the node really is an element.
        }
        
        QDomNode n1 = e.firstChild();
        while(!n1.isNull()) {
            QDomElement e1 = n1.toElement(); // try to convert the node to an element.
            if(!e.isNull()) {
//                  std::cout << qPrintable(e1.tagName()) << std::endl; // the node really is an element.
            }
     
            QDomNode ne = e1.firstChild();
            while (!ne.isNull()) {
                QDomElement e_of_e = ne.toElement(); // try to convert the node to an element.
//                  std::cout << "\t" ;
                if(!e.isNull()) {
                    InitQfcFileLoadBoardAttribute(e_of_e.tagName().toStdString(), e_of_e.text().toStdString() );
                }
                ne = ne.nextSibling();
                
            }
            
            n1 = n1.nextSibling();
        }  
         
         n = n.nextSibling();
    }
       
    
   return 0;
}

void QAFTestFixtureFilterTab::
InitQfcFileLoadBoardAttribute(const std::string &a_strTagName, const std::string &a_strTagText)
{
	QString tmp1, tmp2;
	tmp1 = a_strTagName.c_str();
	tmp2 = a_strTagText.c_str();
	m_ptrLoadBoard = new QAFCheckBox(tmp1, tmp1, this);
//	m_ptrLoadBoard->a_strTagName.c_str(), a_strTagText), 0);
	m_vecLoadBoard.push_back(m_ptrLoadBoard);
	g_mapLoadBoard.insert(make_pair(std::string(a_strTagText), std::string(a_strTagName)));
}

// void QAFTestFixtureFilterTab::
// OnAnyRButtonClicked()
// {
//     if (m_ptrAny->isChecked()) {
//         for (int i = 1; i <= 14; ++i) {
//             m_ptrMainWindow->GetGUIOptions()->SetFixtureTypeOptions(i, "0");
//         }
//         m_ptrMainWindow->GetGUIOptions()->SetFixtureTypeOptions(14, "9223372036854775807");
//     } 
// }
// 



