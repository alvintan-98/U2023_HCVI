#include "SmcLoadboard.h"
#include "SmcPreferencesDlg.h"
#include "SmcTaskSequencer.h"
#include "SmcRoleManager.h"
#include "cosmlib/time/CpuTickTime.h"
#include "SmcMainFrame.h"

#include <errno.h>
#include <TestProg.hxx>
#include <wx/arrimpl.cpp>
#include <wx/wx.h>


using namespace UDS;
using namespace std;
using namespace SMC;

//#define DUMP_LB
#define LB_SORT_ORDER_EXEC_SEQ  1
#define LB_SORT_ORDER_DISP_ORD  2

// TODO: your implementation here

//=================================================================================
//		SmcLoadboard
//=================================================================================

const char* SmcLoadboard::m_szLbOptional = "Optional";
const char* SmcLoadboard::m_szLbRemoved = "Removed";

SmcLoadboard::SmcLoadboard(const char* name) :
	 m_Name(name)
    ,m_iDisplayOrder(-1)
    ,m_iExecSeq(-1)
	,m_bSelected(true)
	,m_eSmcLdType(SMC_LB_OPTIONAL)
{
	if(!strcmp(name, m_szLbRemoved))
		m_eSmcLdType = SMC_LB_REMOVED;
	else if(strcmp(name, m_szLbOptional))
		m_eSmcLdType = SMC_LB_REQUIRED;
}

SmcLoadboard::~SmcLoadboard()
{
	resetBucketTasks();
}

void SmcLoadboard::resetBucketTasks()
{
	m_arrCages.Clear();

	for(int i =0; i < m_arrSelectedBucketTasks.GetCount(); i++)
		delete m_arrSelectedBucketTasks[i];

	m_arrSelectedBucketTasks.Clear();
}

int CmpCages(int* first, int* second)
{
	return first - second;
}

void SmcLoadboard::createCageGropus(int iSmltLb)
{
	if(m_arrCages.GetCount())
	{
		m_arrCages.Sort(CmpCages);

		if(m_eSmcLdType==SMC_LB_OPTIONAL || m_eSmcLdType==SMC_LB_REMOVED) 
		{
			SelectedBucketTasks* pSelectedBucketTasks;
			if(m_arrSelectedBucketTasks.GetCount())
				pSelectedBucketTasks = m_arrSelectedBucketTasks[0];
			else {
				pSelectedBucketTasks = new SelectedBucketTasks;
				m_arrSelectedBucketTasks.Add(pSelectedBucketTasks);
			}

			pSelectedBucketTasks->m_arrBucket = m_arrCages;
		}
		else
		{
			int iGageGoups = m_arrCages.GetCount()/iSmltLb + (m_arrCages.GetCount()%iSmltLb ? 1 : 0);
	
			int ind=0;
			m_arrSelectedBucketTasks.Alloc(iGageGoups);
			for(int i=0; i < iGageGoups; i++) {
				SelectedBucketTasks* pSelectedBucketTasks = new SelectedBucketTasks;
				pSelectedBucketTasks->m_arrBucket.Alloc(iSmltLb);
				for(int j=0; j < iSmltLb; j++) {
					if(ind < m_arrCages.GetCount()) {
						pSelectedBucketTasks->m_arrBucket.Add(m_arrCages[ind]);
						ind++;
					}
				}
				m_arrSelectedBucketTasks.Add(pSelectedBucketTasks);
			}
		}
	}
}


//=================================================================================
//		SmcLoadboardsConfig
//=================================================================================

SmcLoadBoardsConfig::SmcLoadBoardsConfig():
	m_currLoadboard(-1), m_bNextLoadboard(false)
{

}

SmcLoadBoardsConfig::~SmcLoadBoardsConfig()
{
	for(SmcMapLoadBoard::iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end() ; ++it)
	{
		delete it->second;
	}
	m_ExecSeqArr.clear();
	m_DispOrderArr.clear();
}

SmcLoadBoardsConfig& SmcLoadBoardsConfig::getInstance()
{
	static SmcLoadBoardsConfig pInstance;
	return pInstance;
}

// defined in SmcHwNameDictionary.cpp
int ResolveCommaSeparatedStrings(const char* szTextWithCommas, wxArrayString& sarrTokens);

bool SmcLoadBoardsConfig::testerLoadboards()
{
	SharedMemory::lock shmLock;

	UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
	int tasks = globalTaskList->GetNumberOfTaskDescs();
#ifdef DEBUG_LOADBOARD
	cerr << "SmcLoadBoardsConfig::testerLoadboards() => GetNumberOfTaskDescs() : " <<  tasks << endl;
#endif //DEBUG_LOADBOARD

	wxArrayString sarrTokens;

	for (int i=0; i < tasks; i++) {
		UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(i);
		if (task) {
			const char *taskTesterType = task->GetTesterType();
			if(SmcTesterConfig::getInstance().IsTesterExists(taskTesterType)){
				if(!SmcTesterConfig::isUtilityTask(task->GetTaskDescIndex())) {
					const char* szHardwareType = task->GetHardwareTypeStr();
					if (!szHardwareType)
						continue;

					int n = ::ResolveCommaSeparatedStrings(szHardwareType, sarrTokens);
					while(n--)
					{
						vector<string> instrumentTypes;
						if(SmcTesterConfig::getInstance().getTaskInstrTypes(instrumentTypes, sarrTokens[n]))
						{
							int k = 0;
							for ( ; k < instrumentTypes.size(); k++)
							{
								const char* szTaskInstrType = instrumentTypes[k].c_str();

								if(szTaskInstrType  &&  SmcTesterConfig::getInstance().BoardOfTpyeExists(szTaskInstrType))
									break;
							}
							if (k < instrumentTypes.size())
								break;
						}
					}
					if(n < 0)
						continue;
				}

				const char* szTaskLoadboards = taskLoadboards(task->GetTaskDescIndex());
				if ((!szTaskLoadboards) || (! *szTaskLoadboards))
					continue;
				
	#ifdef DEBUG_LOADBOARD
				cerr <<"TaskDescIndex : "<<  task->GetTaskDescIndex() << endl;
				cerr <<"ExternalName : "<<  task->GetExternalName() << endl;
				cerr <<"szTaskLoadboards : "<<  szTaskLoadboards << endl;
				cerr << endl;
	#endif //DEBUG_LOADBOARD
	
				wxString strLoadboard;
	
				const char* ptrEnd = szTaskLoadboards;
	
				while(szTaskLoadboards)
				{
					ptrEnd = strchr(szTaskLoadboards, ',');
					if(ptrEnd)
					{
						strLoadboard = wxString(szTaskLoadboards, ptrEnd - szTaskLoadboards);
						++ptrEnd;
					}
					else
						strLoadboard = szTaskLoadboards;
	
					strLoadboard.Trim(true);
					strLoadboard.Trim(false);

					if(!strLoadboard.IsEmpty())
                    {
						if(m_mapLoadboard.find(strLoadboard)== m_mapLoadboard.end())
							m_mapLoadboard[strLoadboard] = new SmcLoadboard(strLoadboard);
					}
					szTaskLoadboards = ptrEnd;
				}
			}
		}
	}

	bool bRemoved=false;
	m_arrLbAlphabetSorted.Alloc(m_mapLoadboard.size());
	for(SmcMapLoadBoard::iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end() ; ++it)
	{
		if(it->second->m_eSmcLdType==SmcLoadboard::SMC_LB_REMOVED)
			bRemoved=true;
		else
			m_arrLbAlphabetSorted.Add(it->first);
	}
	m_arrLbAlphabetSorted.Sort();
	if(bRemoved)
		m_arrLbAlphabetSorted.Insert(SmcLoadboard::m_szLbRemoved, 0);

	m_mapLoadboard[SmcLoadboard::m_szLbOptional] = new SmcLoadboard(SmcLoadboard::m_szLbOptional);
	m_arrLbAlphabetSorted.Add(SmcLoadboard::m_szLbOptional);

    LoadLoadboardDatabaseXml();

    for(SmcMapLoadBoard::const_iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end(); ++it) 
    {
        if (it->second->m_iExecSeq != -1)
            m_ExecSeqArr.push_back(it->second);
        if (it->second->m_iDisplayOrder != -1)
            m_DispOrderArr.push_back(it->second);
    }

    SortOrderArr(LB_SORT_ORDER_EXEC_SEQ, m_arrLoadboards);

#ifdef DUMP_LB
    dumpLoadbordsStringArray(m_arrLoadboards, "Sorted in Execution Sequence order");
    DumpLoadboardsFromXML();
#endif
    return true;
}

#ifdef UNUSED_SMC_CODE
void SmcLoadBoardsConfig::DumpLoadboardsFromXML() const
{
    wxString strSmcLdType;
    fprintf(stderr, "1.Loadboard Name     2.Part Nm     3.Tester Type     4.Disp. Order       5.Exec. Seq.      6.Spec.Handling        7.Description\n");
    for(SmcMapLoadBoard::const_iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end() ; ++it) 
    {
        if (it->second->m_eSmcLdType == SmcLoadboard::SMC_LB_OPTIONAL )
            strSmcLdType = "Optional";
        else if (it->second->m_eSmcLdType == SmcLoadboard::SMC_LB_REMOVED)
            strSmcLdType = "Removed";
        else if (it->second->m_eSmcLdType == SmcLoadboard::SMC_LB_REQUIRED)
            strSmcLdType = "Required";
        fprintf(stderr, "1.%s\t2.%s\t3.%s\t4.%d\t5.%d\t6.%s\t7.%s\n",   it->second->m_Name.c_str(),
                                                        it->second->m_PartNo.c_str(),
                                                        it->second->m_TesterType.c_str(),
                                                        it->second->m_iDisplayOrder,
                                                        it->second->m_iExecSeq,
                                                        strSmcLdType.c_str(),
                                                        it->second->m_Description.c_str());
    }
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcLoadBoardsConfig::dumpLoadbordsStringArray(wxArrayString& arrLoadboards, const char* pHeader) const
{
    fprintf(stderr, "\n");
    fprintf(stderr, "%s\n", pHeader);
    for (int i = 0; i < arrLoadboards.GetCount(); ++i)
    {
        fprintf(stderr, "%s\n", arrLoadboards.Item(i).c_str());
    }
    fprintf(stderr, "\n");
}
#endif // UNUSED_SMC_CODE

bool SmcLoadBoardsConfig::LoadLoadboardDatabaseXml()
{
	char LbDatabaseXml[1024];
	strcpy(LbDatabaseXml, getenv("CUSTOMER_DIR"));
	strcat(LbDatabaseXml, "/unison/dcv/loadboards/Loadboard_database.xml");
	
	char resolvedPath[1024];
	strcpy(resolvedPath, "file://");
	if (realpath(LbDatabaseXml, resolvedPath+7))
	{
		if (!access(resolvedPath+7, F_OK) == 0)
		{
			return false;
		}
	}

    typedef std::vector<std::string> StringList;
    
    CpuTickTime startTime;
    XmlParser LoadboardDBParser;
    StringList openErrs;
    StringList emptyFiles;
    typedef std::map<XmlParser::ParseErr::ErrType,StringList> ParseErrMap;
    std::map<XmlParser::ParseErr::ErrType,std::string> parseErrNames;
    ParseErrMap parseErrs;
    int parseErrCount(0);
    
    XmlParser::FullFileBuffer parseFile(LbDatabaseXml);
    if (!parseFile)
    {
        char szError[1024];
        openErrs.push_back(LbDatabaseXml);
        
        cerr <<"**** Loadboard database parser:: Cannot open file: "<< LbDatabaseXml << endl
        <<"                  "<<parseFile.errString()<< endl;
        cerr << "    errno = "<< errno <<  " strerror_r = " << strerror_r(errno, szError, 1024) << endl;
        
        return false;
    }
    Cosmos::CpuTickTime execTime;
    XmlParser::TagSectionPtr treeRoot(LoadboardDBParser.parseFile(parseFile, false, true));
    Cosmos::CpuTickTime endTime;

    if (!treeRoot.valid())
    {
        cerr <<" Warning: " << LbDatabaseXml << endl;
        cerr <<"          Empty file / non-xml file." << endl;
        
        const XmlParser::ParseErrList &errList(LoadboardDBParser.getErrors());
        if (!errList.empty())
        {
            std::cout<<"Error:*****************************************"<<std::endl;
            
            XmlParser::ParseErr::ErrType maxErrType(XmlParser::ParseErr::Unknown);
            for (unsigned int i = 0; i < errList.size(); ++i)
            {
                std::cout<<"  "<<*errList[i]<<std::endl;            
                
                XmlParser::ParseErr::ErrType etype(errList[i]->errType());
                parseErrNames[etype] = errList[i]->errTypeName();
                if (etype > maxErrType)	maxErrType = etype;
            }
            parseErrs[maxErrType].push_back(LbDatabaseXml);
            parseErrCount++;
            return false;
        }
        return false;
    }

    XmlParser::TagSection* secTagFind = findSection(treeRoot, "Worksheet");
    if (secTagFind != NULL)
    {
        XmlParser::TagSection* secTagFind1 = findSection(secTagFind, "Table");
        if (secTagFind1 != NULL)
        {
            if (!GetRows(secTagFind1))
                return false;
        }
        else
        {
            std::cout<<"Error: incorrect loadboard database xml file " << LbDatabaseXml <<std::endl;
            
            return false;
        }
    }
    else
    {
        std::cout<<"Error: incorrect loadboard database xml file " << LbDatabaseXml <<std::endl;
        
        return false;
    }
    // the loadboards with unacceptable tester type should be removed
    vector<SmcLoadboard*>::iterator rem_it;
    SmcLoadboard* pSmcLoadboard;
    for(rem_it = m_OtherLbs.begin(); rem_it != m_OtherLbs.end(); rem_it++)
    {
        pSmcLoadboard = *rem_it;
        m_arrLoadboards.Remove(pSmcLoadboard->m_Name);
        m_arrLbAlphabetSorted.Remove(pSmcLoadboard->m_Name);
        m_mapLoadboard.erase(pSmcLoadboard->m_Name);
        delete pSmcLoadboard;
    }
    m_OtherLbs.clear();
    return true;
}

XmlParser::TagSection* SmcLoadBoardsConfig::findSection(XmlParser::TagSection *secTag, const char* secName)
{
    XmlParser::TagList tagList(secTag -> tagList());
    for (int k = 0;k < tagList.size();k++)
    {
        Cosmos::XmlParser::TagSection *secTagK = tagList[k];
        if (secTagK -> sectionType() == Cosmos::XmlParser::Tag)
        {
            if (strcmp(secName, secTagK->name().c_str()) == 0)
            {
                return secTagK;
            }
        }
    }
    return NULL;
}

bool SmcLoadBoardsConfig::GetRows(XmlParser::TagSection *secTag)
{
    bool bDefineOrder = true;
    XmlParser::TagList tagList(secTag -> tagList());
    for (int k = 0;k < tagList.size();k++)
    {
        Cosmos::XmlParser::TagSection *secTagK = tagList[k];
        if (secTagK -> sectionType() == Cosmos::XmlParser::Tag)
        {
            if (strcmp(secTagK->name().c_str(), "Row") == 0)
            {
                if (!parseRow(secTagK, bDefineOrder))
                    return false;

                if (m_bNextLoadboard)
                {
                    m_bNextLoadboard = false;
                    continue;
                }

                if (bDefineOrder)
                    bDefineOrder = false;
            }
        }
    }
    return true;
}

bool SmcLoadBoardsConfig::parseRow(XmlParser::TagSection *secTag, bool bDefineColOrder)
{
    int iOrder = -1;
    SmcLoadboard* pSmcLoadboard = NULL;
    XmlParser::TagList tagListK(secTag -> tagList());
    int itagListK_size = tagListK.size();
    for (int k = 0;k < tagListK.size();k++)
    {
        Cosmos::XmlParser::TagSection *secTagK = tagListK[k];
        if (secTagK -> sectionType() == Cosmos::XmlParser::Tag)
        {
            if (strcmp(secTagK->name().c_str(), "Cell") == 0)
            {
                if (secTagK->hasAttribs())
                {
                    Cosmos::XmlParser::TagSection *secTagAttr = tagListK[k];
                    Cosmos::XmlParser::TagSection* secIndex = secTagAttr->find("ss:Index");
                    if (secIndex)
                    {
                        const char* p = secIndex->contents().c_str();
                        if (p)
                        {
                            sscanf(p, "%d", &iOrder);
                            iOrder --;
                        }
                        else
                            iOrder++;
                    }
                    else
                        iOrder++;
                }
                else
                    iOrder++;

                XmlParser::TagList tagListL(secTagK -> tagList());
                int itagListL_size = tagListL.size();
                for (int l = 0; l < tagListL.size(); ++l)
                {
                    Cosmos::XmlParser::TagSection *secTagL = tagListL[l];
                    if (strcmp(secTagL->name().c_str(), "Data") == 0)
                    {
                        if (bDefineColOrder)
                        {
                            bool bOrderCorrect = defineColOrder(secTagL, iOrder);
                            if (!bOrderCorrect)
                                return false;
                        }
                        else
                        {
                            wxString strLoadboardName;
                            if (!processCellData(secTagL, pSmcLoadboard, iOrder, strLoadboardName))
                                return false;
                            if (!strLoadboardName.IsEmpty())
                            {
                                strLoadboardName.Trim(true);
                                strLoadboardName.Trim(false);
                                SmcMapLoadBoard::const_iterator it = m_mapLoadboard.find(strLoadboardName);
                                if (it == m_mapLoadboard.end())
                                {
                                    m_bNextLoadboard = true;
                                    return true;
                                }
                                pSmcLoadboard = it->second;
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

bool SmcLoadBoardsConfig::defineColOrder(XmlParser::TagSection *secTag, int iOrder)
{
    string cellValue = secTag->contents().c_str();
    if (cellValue == "Loadboard Name" && iOrder == 0)
        m_arrColOrder[0] = iOrder;
    else if (cellValue == "Description" && iOrder == 1)
        m_arrColOrder[1] = iOrder;
    else if (cellValue == "Part Number" && iOrder == 2)
        m_arrColOrder[2] = iOrder;
    else if (cellValue == "Tester Type" && iOrder == 3)
        m_arrColOrder[3] = iOrder;
    else if (cellValue == "Display Order" && iOrder == 4)
        m_arrColOrder[4] = iOrder;
    else if (cellValue == "Execution Sequence" && iOrder == 5)
        m_arrColOrder[5] = iOrder;
    else
    {
        wxString strCol;
        if (iOrder == 0)
            strCol = "Loadboard Name";
        else if (iOrder == 1)
            strCol = "Description";
        else if (iOrder == 2)
            strCol = "Part Number";
        else if (iOrder == 3)
            strCol = "Tester Type";
        else if (iOrder == 4)
            strCol = "Display Order";
        else if (iOrder == 5)
            strCol = "Execution Sequence";

        wxString strErr;
        strErr << strCol << " should be defined in " << iOrder + 1 << "column.";
        wxLogError(strErr);
        return false;
    }
    return true;
}

bool SmcLoadBoardsConfig::processCellData(XmlParser::TagSection *secTag, SmcLoadboard* pLoadboard, int iOrder, wxString& strLbName)
{
    string cellValue = secTag->contents().c_str();
    wxString strCellValue = wxString(cellValue);
    if (iOrder == m_arrColOrder[0])
    {
        strLbName = strCellValue;
        return true;
    }
    else if (iOrder == m_arrColOrder[1])
        pLoadboard->m_Description = strCellValue;
    else if (iOrder == m_arrColOrder[2])
    {
        if (!CheckExists(pLoadboard->m_Name, strCellValue, 0, SMC_LB_PART_NM))
            return true;

        pLoadboard->m_PartNo = strCellValue;
    }
    else if (iOrder == m_arrColOrder[3])
    {
        if ((pLoadboard->m_Name.CmpNoCase("Optional") == 0 || pLoadboard->m_Name.CmpNoCase("Removed") == 0) && 
            !strCellValue.IsEmpty())
        {
            wxString strError;
            strError << "Loadboard " << pLoadboard->m_Name << ". The tester type is set to " << strCellValue << ".\nTester type specified for Optional and Removed loadboards will be ignored.";
            ::wxLogWarning(strError);

            strCellValue.Empty();
        }
        if (!IsTesterCompatible(strCellValue))
            m_OtherLbs.push_back(pLoadboard);
        else
            pLoadboard->m_TesterType = strCellValue;
    }
    else if (iOrder == m_arrColOrder[4])
    {
        int iValue;
        sscanf(cellValue.c_str(), "%d", &iValue);

        if (!CheckExists(pLoadboard->m_Name, "", iValue, SMC_LB_DISP_ORDER))
            return true;

        pLoadboard->m_iDisplayOrder = iValue;
    }
    else if (iOrder == m_arrColOrder[5])
    {
        int iValue;
        sscanf(cellValue.c_str(), "%d", &iValue);

        if (!CheckExists(pLoadboard->m_Name, "", iValue, SMC_LB_EXEC_SEQ))
            return true;

        pLoadboard->m_iExecSeq = iValue;
    }
    return true;
}

bool SmcLoadBoardsConfig::CheckExists(wxString strLbName, wxString strProperty, int iOrder, SmcEnLbProp col)
{
    wxString strError;
    wxString strCol;
    SmcLoadboard::ESmcLdType type1;
    for(SmcMapLoadBoard::const_iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end(); ++it) 
    {
        if (strLbName.Cmp(it->second->m_Name) == 0)
            continue;
        switch(col)
        {
        case SMC_LB_PART_NM:
            strCol = it->second->m_PartNo;
            if (!strProperty.IsEmpty() && strProperty.Cmp(strCol) == 0)
            {
                strError << "Loadboard " << strLbName << ".\nPart number " << it->second->m_PartNo << " already exists.";
                break;
            }
            break;
        case SMC_LB_DISP_ORDER:
            if (iOrder < 0)
            {
                strError << "Loadboard " << strLbName << ".\nDisplay Order " << iOrder << " can not be negative.";
                break;
            }
            if (iOrder == it->second->m_iDisplayOrder)
            {
                strError << "Loadboard " << strLbName << ".\nDisplay Order " << iOrder << " already exists.";
                break;
            }
            break;
        case SMC_LB_EXEC_SEQ:
            if (iOrder < 0)
            {
                strError << "Loadboard " << strLbName << ".\nExecution Sequence " << iOrder << " can not be negative.";
                break;
            }
            if (iOrder == it->second->m_iExecSeq)
            {
                strError << "Loadboard " << strLbName << ".\nExecution Sequence " << it->second->m_iExecSeq << " already exists.";
                break;
            }
            break;
        }
    }
    if (!strError.IsEmpty())
    {
        ::wxLogError(strError);
        return false;
    }
    return true;
}


void SmcLoadBoardsConfig::SortOrderArr(int iField, wxArrayString& arrLbs)
{
    SmcMapLoadBoard::iterator it_seq;

    int i, p;
    int iMinPos = 0;
    bool bBegin = true;
    vector<SmcLoadboard*>::iterator order_its, order_its_2;
    vector<SmcLoadboard*>::iterator order_it, order_it_2;
    SmcLoadboard* pSmcLoadboard;
    switch(iField)
    {
    case LB_SORT_ORDER_EXEC_SEQ:
        while(bBegin)
        {
            bBegin = false;
            for(order_its = m_ExecSeqArr.begin(); order_its != m_ExecSeqArr.end(); order_its++)
            {
                iMinPos = (*order_its)->m_iExecSeq;
    
                for(order_its_2 = order_its; order_its_2 != m_ExecSeqArr.end(); order_its_2++)
                {
                    p = (*order_its_2)->m_iExecSeq;

                    if(p < iMinPos)
                    {
                        pSmcLoadboard = (*order_its_2);
                        m_ExecSeqArr.erase(order_its_2);
                        m_ExecSeqArr.insert(order_its, pSmcLoadboard);
                        bBegin = true;
                        break;
                    }
                }
                if (bBegin)
                    break;
            }
        }
        for(it_seq = m_mapLoadboard.begin(); it_seq != m_mapLoadboard.end() ; ++it_seq) 
        {
            if(it_seq->second->m_eSmcLdType == SmcLoadboard::SMC_LB_REMOVED)
            {
                if (it_seq->second->m_iExecSeq == -1)
                    arrLbs.Add(it_seq->second->m_Name);

                break;
            }
        }
        for(order_its = m_ExecSeqArr.begin(); order_its != m_ExecSeqArr.end(); order_its++)
        {
            arrLbs.Add((*order_its)->m_Name);
        }
        for (i = 0; i < m_arrLbAlphabetSorted.GetCount(); ++i)
        {
            if (m_mapLoadboard[m_arrLbAlphabetSorted.Item(i)]->m_iExecSeq == -1 && 
                m_mapLoadboard[m_arrLbAlphabetSorted.Item(i)]->m_eSmcLdType != SmcLoadboard::SMC_LB_OPTIONAL && 
                m_mapLoadboard[m_arrLbAlphabetSorted.Item(i)]->m_eSmcLdType != SmcLoadboard::SMC_LB_REMOVED)
                arrLbs.Add(m_arrLbAlphabetSorted.Item(i));
        }
        for(it_seq = m_mapLoadboard.begin(); it_seq != m_mapLoadboard.end() ; ++it_seq) 
        {
            if(it_seq->second->m_eSmcLdType == SmcLoadboard::SMC_LB_OPTIONAL)
            {
                if (it_seq->second->m_iExecSeq == -1)
                    arrLbs.Add(it_seq->second->m_Name);

                break;
            }
        }
        break;
    case LB_SORT_ORDER_DISP_ORD:
        while(bBegin)
        {
            bBegin = false;
            for(order_it = m_DispOrderArr.begin(); order_it != m_DispOrderArr.end(); order_it++)
            {
                iMinPos = (*order_it)->m_iDisplayOrder;
    
                for(order_it_2 = order_it; order_it_2 != m_DispOrderArr.end(); order_it_2++)
                {
                    p = (*order_it_2)->m_iDisplayOrder;

                    if(p < iMinPos)
                    {
                        pSmcLoadboard = (*order_it_2);
                        m_DispOrderArr.erase(order_it_2);
                        m_DispOrderArr.insert(order_it, pSmcLoadboard);
                        bBegin = true;
                        break;
                    }
                }
                if (bBegin)
                    break;
            }
        }
        for(it_seq = m_mapLoadboard.begin(); it_seq != m_mapLoadboard.end() ; ++it_seq) 
        {
            if(it_seq->second->m_eSmcLdType == SmcLoadboard::SMC_LB_OPTIONAL)
            {
                if (it_seq->second->m_iDisplayOrder == -1)
                    arrLbs.Add(it_seq->second->m_Name);

                break;
            }
        }
        for(it_seq = m_mapLoadboard.begin(); it_seq != m_mapLoadboard.end() ; ++it_seq) 
        {
            if(it_seq->second->m_eSmcLdType == SmcLoadboard::SMC_LB_REMOVED)
            {
                if (it_seq->second->m_iDisplayOrder == -1)
                    arrLbs.Add(it_seq->second->m_Name);

                break;
            }
        }
        for(order_it = m_DispOrderArr.begin(); order_it != m_DispOrderArr.end(); order_it++)
        {
            arrLbs.Add((*order_it)->m_Name);
        }
        for (i = 0; i< m_arrLbAlphabetSorted.GetCount(); ++i)
        {
            if (m_mapLoadboard[m_arrLbAlphabetSorted.Item(i)]->m_iDisplayOrder == -1 && 
                m_mapLoadboard[m_arrLbAlphabetSorted.Item(i)]->m_eSmcLdType != SmcLoadboard::SMC_LB_OPTIONAL && 
                m_mapLoadboard[m_arrLbAlphabetSorted.Item(i)]->m_eSmcLdType != SmcLoadboard::SMC_LB_REMOVED)
                arrLbs.Add(m_arrLbAlphabetSorted.Item(i));
        }
        break;
    }
}

void SmcLoadBoardsConfig::loadboardsDispLst(wxArrayString& arrLoadboards) 
{
    if(!m_arrLoadboards.GetCount())
        return;

    SortOrderArr(LB_SORT_ORDER_DISP_ORD, arrLoadboards);
#ifdef DUMP_LB
    dumpLoadbordsStringArray(arrLoadboards, "Sorted in Display order");
#endif
}


void SmcLoadBoardsConfig::loadboardSelect(const wxString& name, bool bSelect)
{
	m_mapLoadboard[name]->m_bSelected = bSelect;
}

bool SmcLoadBoardsConfig::isLoadboardSelected(const wxString& name)
{
	return m_mapLoadboard[name]->m_bSelected;
}

#ifdef UNUSED_SMC_CODE
void SmcLoadBoardsConfig::getSelectedLoadboards(wxArrayString& arrLoadboards)
{
	arrLoadboards.Alloc(m_mapLoadboard.size());
	for(SmcMapLoadBoard::iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end() ; ++it) 
		if(it->second->m_bSelected)
			arrLoadboards.Add(it->first);
}
#endif // UNUSED_SMC_CODE

bool SmcLoadBoardsConfig::isLoadboardExist(const wxString& name)
{
    return m_mapLoadboard.find(name) != m_mapLoadboard.end();
}

#ifdef UNUSED_SMC_CODE
void SmcLoadBoardsConfig::dumpLoadboards()
{
	for(SmcMapLoadBoard::iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end() ; ++it) 
	{
		cerr << "Loadboard name = " <<  it->first.c_str()<< endl;
		cerr << "	   selected = " <<  (it->second->m_bSelected ? "*":".") << endl;
	}
}
#endif // UNUSED_SMC_CODE

const char* SmcLoadBoardsConfig::taskPrefLoadboard(int iTaskInd)
{
	const char* szTaskLoadboards = taskLoadboards(iTaskInd);

	if((!szTaskLoadboards) || (! *szTaskLoadboards))
		return SmcLoadboard::m_szLbOptional;

	wxString strLoadboard;

	const char* ptrEnd = szTaskLoadboards;

	while(szTaskLoadboards)
	{
		ptrEnd = strchr(szTaskLoadboards, ',');
		if(ptrEnd)
		{
			strLoadboard = wxString(szTaskLoadboards, ptrEnd - szTaskLoadboards);
			++ptrEnd;
		}
		else
			strLoadboard = szTaskLoadboards;

		strLoadboard.Trim(true);
		strLoadboard.Trim(false);

		if(!strLoadboard.IsEmpty())
		{
			// Since there is no GUI for loadboard selection for utility tasks
			// getting first loadboard
			if(SmcTesterConfig::isUtilityTask(iTaskInd))
				return strLoadboard;

			if (strLoadboard==SmcLoadboard::m_szLbRemoved)
			{
				assert(m_mapLoadboard[SmcLoadboard::m_szLbRemoved]->m_bSelected);
				return SmcLoadboard::m_szLbRemoved;
			}
			else if(m_mapLoadboard.find(strLoadboard)!= m_mapLoadboard.end() 
					&& m_mapLoadboard[strLoadboard]->m_bSelected)
				return strLoadboard;
		}
		else
		{
			assert(m_mapLoadboard[SmcLoadboard::m_szLbOptional]->m_bSelected);
			return SmcLoadboard::m_szLbOptional;
		}

		szTaskLoadboards = ptrEnd;
	}
	// If task is selected it should have preferable loadboard.
	assert(false);
	return NULL;
}

const char* SmcLoadBoardsConfig::taskLoadboards(int iTaskInd)
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTaskInd);
	if (task)
	{
		return task->GetLoadboards();
	}
	return NULL;
}

void SmcLoadBoardsConfig::resetLoadboardTasks()
{
	m_currLoadboard=-1;

	for(SmcMapLoadBoard::iterator it = m_mapLoadboard.begin(); it != m_mapLoadboard.end() ; ++it)
	{
		it->second->resetBucketTasks();
	}
}

void SmcLoadBoardsConfig::loadboardCages(int iTaskInd, const char* pchHwType)
{
	const char* szLoadboard = taskPrefLoadboard(iTaskInd);
	if((!pchHwType || SmcTesterConfig::isUtilityTask(iTaskInd)) && m_mapLoadboard[szLoadboard]->m_eSmcLdType==SmcLoadboard::SMC_LB_OPTIONAL) 
	{
		SmcLoadboard *pSmcLoadboard= m_mapLoadboard[SmcLoadboard::m_szLbOptional];
	
		ArraySelectedBucketTasks& arrSelectedBucketTasks = pSmcLoadboard->m_arrSelectedBucketTasks;
	
		if(!arrSelectedBucketTasks.GetCount()) {
			SelectedBucketTasks* pSelectedBucketTasks = new SelectedBucketTasks;
			arrSelectedBucketTasks.Add(pSelectedBucketTasks);
		}
	}
	else
		SmcTesterConfig::getInstance().LoadboardCages(m_mapLoadboard[szLoadboard]->m_arrCages, iTaskInd, pchHwType);
}

void SmcLoadBoardsConfig::createLbCageGropus(int iSmltLb)
{
	for( int i=0; i < m_arrLoadboards.GetCount(); i++)
		m_mapLoadboard[m_arrLoadboards[i]]->createCageGropus(iSmltLb);
}

void SmcLoadBoardsConfig::addLoadboardTask(int iTaskInd, const char* pchHwType)
{
	const char* szLoadboard = taskPrefLoadboard(iTaskInd);
	if(pchHwType && !SmcTesterConfig::isUtilityTask(iTaskInd)) 
	{
		SmcTesterConfig::getInstance().SelectedBucketsOfHwType(m_mapLoadboard[szLoadboard]->m_arrSelectedBucketTasks, iTaskInd, pchHwType);
	}
	else
	{
		SmcLoadboard* pLoadBoard = m_mapLoadboard[szLoadboard];
		for(int j=0; j < pLoadBoard->m_arrSelectedBucketTasks.GetCount(); j++) {
			SelectedBucketTasks* pSelectedBucketTasks = pLoadBoard->m_arrSelectedBucketTasks[j];
			pSelectedBucketTasks->m_arrTasks.Add(iTaskInd);
		}
	}
}

#ifdef UNUSED_SMC_CODE
void SmcLoadBoardsConfig::dumpTasks()
{
	cerr << endl;
	for(int i=0; i < m_arrLoadboards.GetCount(); i++) {
		SmcLoadboard* pLoadBoard = m_mapLoadboard[m_arrLoadboards[i]];
		if(pLoadBoard->m_arrSelectedBucketTasks.GetCount())
		{
			cerr << "Loadboard = " << pLoadBoard->m_Name.c_str() << endl;

			for(int j=0; j < pLoadBoard->m_arrSelectedBucketTasks.GetCount(); j++) {
				SelectedBucketTasks* pSelectedBucketTasks = pLoadBoard->m_arrSelectedBucketTasks[j];

				cerr << "	Cages = ";
				for(int k=0; k < pSelectedBucketTasks->m_arrBucket.GetCount(); k++) 
					cerr<< pSelectedBucketTasks->m_arrBucket[k] << " ";
                cerr << endl;

				cerr << "	Slots = ";
				wxArrayInt& execSlots = pSelectedBucketTasks->m_arrSlots;
				for(int k=0; k < execSlots.GetCount(); k++)
					cerr << execSlots[k] << " ";
                cerr << endl;

				wxArrayInt& execTasks = pSelectedBucketTasks->m_arrTasks;
				for(int k=0; k < execTasks.GetCount(); k++)
					cerr << "		task = " <<  execTasks[k] << endl;
			}
		}
	}
}
#endif // UNUSED_SMC_CODE

int SmcLoadBoardsConfig::getExecLoadboards(wxArrayInt& arrLoadboardInds)
{
	arrLoadboardInds.Empty();

	for( int i=0; i < m_arrLoadboards.GetCount(); i++) {
		SmcLoadboard* pLoadBoard = m_mapLoadboard[m_arrLoadboards[i]];
		if(pLoadBoard->m_arrSelectedBucketTasks.GetCount())
			arrLoadboardInds.Add(i);
	}
	return arrLoadboardInds.GetCount();
}


//===============================================================
//       SmcChkLbTimer
//===============================================================

void SmcChkLbTimer::Notify()
{
#ifdef DEBUG_LOADBOARD
	cerr << "*********** SmcChkLbTimer::Notify()"<< endl;
#endif //DEBUG_LOADBOARD

	wxCommandEvent event;
	m_pLoadboardChangeDlg->OnLbChangeDone(event);
}


//===============================================================
//       SmcLoadboardChangeDlg
//===============================================================

BEGIN_EVENT_TABLE(SmcLoadboardChangeDlg, wxDialog)
   EVT_BUTTON( ID_LB_CHG_DONE, SmcLoadboardChangeDlg::OnLbChangeDone)
   EVT_BUTTON( ID_LB_CHG_CANCEL, SmcLoadboardChangeDlg::OnLbChangeCancel)
END_EVENT_TABLE()

SmcLoadboardChangeDlg::SmcLoadboardChangeDlg(wxWindow * parent, int iLbInd, const char* szLoadboard, int iCageGrp, const wxArrayInt& arrCages, const std::vector<BucketLoadboard> &arrBucketLoadboard)
    : wxDialog(parent, ID_LB_CHG_DLG, "Change loadboards", wxDefaultPosition, wxDefaultSize, wxSTAY_ON_TOP) // SPR 152026 wxDEFAULT_DIALOG_STYLE)
	, m_iLbInd(iLbInd)
	, m_iCageGrp(iCageGrp)
	, m_bChanged(false)
	, m_chkLbTimer(this)
{
	m_strLoadboard = szLoadboard;
	m_bRemoved = (m_strLoadboard == SmcLoadboard::m_szLbRemoved);

	makeTexts(arrCages, arrBucketLoadboard);

	createDlg();

	if(Preferences::GetLdbAutoProceedAfterPrompt()) {
		m_chkLbTimer.Start(10000);
	}
}

SmcLoadboardChangeDlg::~SmcLoadboardChangeDlg()
{
}

void SmcLoadboardChangeDlg::makeTexts(const wxArrayInt& arrCages, const std::vector<BucketLoadboard> &arrBucketLoadboard)
{
   m_strWrongTesthead = "Testhead\n";
   m_strWrongLoadboard = "Found wrong loadboard\n";

   for (auto it = arrBucketLoadboard.begin(); it != arrBucketLoadboard.end(); ++it)
   {
      for (int i = 0; i < arrCages.GetCount(); i++)
      {
         if (arrCages[i] == it->iBucket)
         {

            m_strWrongTesthead += wxString::Format("       %d\n", it->iBucket);
            if (it->strLoadboard == SmcLoadboard::m_szLbRemoved)
               m_strWrongLoadboard += "No loadboard present";
            else
            {
               wxString str = it->strLoadboard;
               m_strWrongLoadboard += str.wxString::ToAscii();  // Replace any non-ASCII characters with underscore (_)
            }
            m_strWrongLoadboard += "\n";
            break;
         }
      }
   }

   if (m_bRemoved)
   {
      if (arrCages.GetCount() == 1)
         m_strCages = "Please remove loadboard from testhead ";
      else
         m_strCages = "Please remove loadboards from testheads ";
   }
   else
   {
      if (arrCages.GetCount() == 1)
         m_strCages = wxString::Format("Please install loadboard \"%s\" on testhead ", m_strLoadboard.c_str());
      else
         m_strCages = wxString::Format("Please install loadboard \"%s\" on testheads ", m_strLoadboard.c_str());
   }

   for (int i = 0; i < arrCages.GetCount(); i++) 
      m_strCages += wxString::Format("%s%d", (i > 0 ? ", " : ""), arrCages[i]);

}

void SmcLoadboardChangeDlg::OnLbChangeDone(wxCommandEvent & event)
{
	if(!Preferences::GetVerifyLbPresence() && SmcRoleManager::getInstance().IsFeatureAllowed(eVerifyLbPresence))
	{
        if(m_chkLbTimer.IsRunning())
			m_chkLbTimer.Stop();

		Close();
		m_bChanged = true;
		return;
	}

	wxArrayInt arrCages;
	std::vector<BucketLoadboard> arrBucketLoadboard;
	SmcTaskSequencer::EChangeLbStatus eChangeLbStatus = SmcTaskSequencer::getInstance().changeLoadboard(m_iLbInd, m_iCageGrp, arrCages, arrBucketLoadboard);
	if(eChangeLbStatus != SmcTaskSequencer::SMC_CHLB_WAITING)
	{
        if(m_chkLbTimer.IsRunning())
			m_chkLbTimer.Stop();
		Close();

		if(eChangeLbStatus == SmcTaskSequencer::SMC_CHLB_FAILED) {
			m_bChanged = false;
			return;
		}
		m_bChanged = true;
	}
	else {
		m_bChanged = false;

		makeTexts(arrCages, arrBucketLoadboard);

		m_stWrongTesthead->SetLabel(m_strWrongTesthead);
		m_stWrongLoadboard->SetLabel(m_strWrongLoadboard);
		m_stCages->SetLabel(m_strCages);

		if (GetSizer())
		{
			GetSizer()->Fit(this);
			GetSizer()->SetSizeHints(this);
		}
        Refresh();
	}
}

void SmcLoadboardChangeDlg::OnLbChangeCancel(wxCommandEvent & event)
{
	m_bChanged = false;
	Close();
}

void SmcLoadboardChangeDlg::createDlg()
{
    wxBoxSizer *bszMain = new wxBoxSizer( wxVERTICAL );

   /////////////////////////////////////////////////////////////////////

   wxBoxSizer *bszWrongLoadboards = new wxBoxSizer( wxHORIZONTAL );

   m_stWrongTesthead = new wxStaticText( this, wxID_ANY, m_strWrongTesthead, wxDefaultPosition, wxDefaultSize, 0 );
   bszWrongLoadboards->Add( m_stWrongTesthead, 0, +wxALIGN_LEFT | wxALL, 5 );

   m_stWrongLoadboard = new wxStaticText( this, wxID_ANY, m_strWrongLoadboard, wxDefaultPosition, wxDefaultSize, 0 );
   bszWrongLoadboards->Add( m_stWrongLoadboard, 0, +wxALIGN_LEFT | wxALL, 5 );

   bszMain->Add( bszWrongLoadboards, 0, +wxALIGN_CENTER | wxALL, 5 );

   /////////////////////////////////////////////////////////////////////

	wxBoxSizer *bszPrompts = new wxBoxSizer( wxVERTICAL);

	wxBoxSizer *bszPromptCages = new wxBoxSizer( wxHORIZONTAL );
	m_stCages = new wxStaticText( this, ID_LB_CHG_PROMPT, m_strCages, wxDefaultPosition, wxDefaultSize, 0 );
	bszPromptCages->Add( m_stCages, 0, +wxALIGN_CENTER|wxALL, 5 );

        wxBoxSizer *bszPromptDone = new wxBoxSizer( wxHORIZONTAL );
	wxStaticText* stPromptDone = new wxStaticText( this, ID_LB_CHG_PROMPT, wxT("Press \"Done\" when ready.\nThere will be a 10 second delay after pressing the button."), wxDefaultPosition, wxDefaultSize, 0 );
	bszPromptDone->Add( stPromptDone, 0, +wxALIGN_CENTER|wxALL, 5 );

	bszPrompts->Add( bszPromptCages, 0, +wxALIGN_CENTER|wxALL, 5 );
	bszPrompts->Add( bszPromptDone, 0, +wxALIGN_CENTER|wxALL, 5 );
	bszMain->Add( bszPrompts, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxBoxSizer *bszButtons = new wxBoxSizer( wxHORIZONTAL );

    m_btnDone = new wxButton( this, ID_LB_CHG_DONE, wxT("Done"), wxDefaultPosition, wxDefaultSize, 0 );
    bszButtons->Add( m_btnDone, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxButton *btnCancel = new wxButton( this, ID_LB_CHG_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    bszButtons->Add( btnCancel, 0, +wxALIGN_CENTER|wxALL, 5 );

    bszMain->Add( bszButtons, 0, +wxALIGN_CENTER|wxBOTTOM, 5 );

    SetSizer(bszMain);

    bszMain->SetSizeHints(this);
    bszMain->Fit(this);

	m_btnDone->SetDefault();
	m_btnDone->SetFocus();
}

//========================================================================================

void SmcLoadBoardsConfig::lbOptMandTaskCages(int iTaskInd, const char* pchHwType)
{
	SmcLoadboard *pSmcLoadboard= m_mapLoadboard[SmcLoadboard::m_szLbOptional];

	ArraySelectedBucketTasks& arrSelectedBucketTasks = pSmcLoadboard->m_arrSelectedBucketTasks;

	if(!arrSelectedBucketTasks.GetCount()) {
		SelectedBucketTasks* pSelectedBucketTasks = new SelectedBucketTasks;
		arrSelectedBucketTasks.Add(pSelectedBucketTasks);
	}
	SmcTesterConfig::getInstance().lbOptMandTaskCages(arrSelectedBucketTasks[0]->m_arrBucket, iTaskInd, pchHwType);
}


void SmcLoadBoardsConfig::sortLbOptCages()
{
	SmcLoadboard *pSmcLoadboard= m_mapLoadboard[SmcLoadboard::m_szLbOptional];
	assert(pSmcLoadboard->m_arrSelectedBucketTasks.GetCount());

	pSmcLoadboard->m_arrSelectedBucketTasks[0]->m_arrBucket.Sort(CmpCages);
}

void SmcLoadBoardsConfig::addLbOptMandTask(int iTaskInd, const char* pchHwType)
{
	SmcTesterConfig::getInstance().lbOptMandTaskSlots(m_mapLoadboard[SmcLoadboard::m_szLbOptional]->m_arrSelectedBucketTasks, iTaskInd, pchHwType);
}

wxArrayInt* SmcLoadBoardsConfig::lbOptTasks() 
{
	SmcLoadboard* pSmcLoadboard = m_mapLoadboard[SmcLoadboard::m_szLbOptional];
	if(pSmcLoadboard ->m_arrSelectedBucketTasks.GetCount())
		return &pSmcLoadboard ->m_arrSelectedBucketTasks[0]->m_arrTasks;
	else
		return NULL;
}


void SmcLoadBoardsConfig::rmSelectedBucketTasks(int iLb, int iStartingAt)
{
	ArraySelectedBucketTasks& rSelectedBucketTasks=m_mapLoadboard[m_arrLoadboards[iLb]]->m_arrSelectedBucketTasks;
	rSelectedBucketTasks.RemoveAt(iStartingAt, rSelectedBucketTasks.GetCount()-iStartingAt);
}


int SmcLoadBoardsConfig::checkLbHandler(wxArrayInt& arrMissCages)
{
	wxString lbMissCages;
	for(int i=0; i < m_arrLoadboards.GetCount()-1; i++) {
		wxArrayInt& arrTaskCages = m_mapLoadboard[m_arrLoadboards[i]]->m_arrCages;
		for(int j=0; j < arrTaskCages.GetCount(); j++) {
			int iCage = arrTaskCages[j];
			if (iCage >= 6) {
				// Do not check for loadboards or handlers in virtual cages,
				// such as the Rack crate, or the loadboard crate itself.
				break;
			}

			int iBcktLb = SmcTesterConfig::getInstance().bucketLbNumber();
			std::vector<BucketLoadboard> arrBucketLoadboard(iBcktLb);
			SmcTesterConfig::getInstance().bucketLoadboard(&arrBucketLoadboard[0]);

			int k;
			for(k=0; k < iBcktLb && arrBucketLoadboard[k].iBucket!=iCage; k++);
			if(k >= iBcktLb)
				arrMissCages.Add(iCage);
		}
	}
	arrMissCages.Sort(CmpCages);
	return arrMissCages.GetCount();
}

bool SmcLoadBoardsConfig::IsTesterCompatible(const char* strTesterTypes)
{
	if(!strTesterTypes || strTesterTypes[0]==0)
		return true;

	char* buff = new char [strlen(strTesterTypes)+1];
	strcpy(buff, strTesterTypes);
	char * szInstr = strtok(buff, ", \t");
	bool ret = false;
	while(szInstr) {
		if (SmcTesterConfig::getInstance().systemConfigurator() == SmcTesterConfig::SC_XSERIES)
		{
			if( !strcmp(SmcTesterConfig::getInstance().systemTypeName(), szInstr))
			{
				ret=true;
				break;
			}
		}
		else if( !strcmp(SmcTesterConfig::getInstance().sysConfiguratorName(), szInstr))
		{
			ret=true;
			break;
		}
		szInstr = strtok(NULL, ", \t");
	}
	delete [] buff;
	return ret;
}

