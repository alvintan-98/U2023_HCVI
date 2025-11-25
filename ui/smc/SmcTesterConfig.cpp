#include "SmcTesterConfig.h"
#include "SmcHwNameDictionary.h"
    #include <assert.h>
    #include <sys/stat.h>
    #include <sys/types.h>

#include <TestProg.hxx>
#include <char_list_xt.hxx>
#include <Device.hxx>

#include <wx/arrimpl.cpp>
#include <wx/app.h>
#include <wx/msgdlg.h>

#if defined(GLOBAL_TASK_LIST) ||  defined(GLOBAL_OPTIONS)
#include <UTL_UDSTaskDescription.h>
using namespace UDS;
#endif // GLOBAL_TASK_LIST

#define OBJECT_NAME_LENGTH 128
using namespace std;

//==================================================================================
//		SmcBoard
//==================================================================================

SmcBoard::SmcBoard(unsigned int cage, unsigned int slot, const char* instr, const char* partNo, const char* serialNo) :
	 m_slot(slot)
	,m_cage(cage)
	,m_instr(instr)
	,m_partNo(partNo)
	,m_serialNo(serialNo)
	,m_bSelected(false)
	,m_pinGroupExpAll(NULL)
	,m_pLoadBoard(NULL)
	,m_bAllPinsSelected(true)
{
}


SmcBoard::~SmcBoard()
{
	clearPerPinTestStatus();
}


void SmcBoard::clearPerPinTestStatus()
{
	SmcPinStatusMap::iterator it;
	for(  it = m_PinStatus.begin(); it != m_PinStatus.end(); ++it)
		delete it->second;
}


void SmcBoard::setPinGroupAll(const wxString& strSlotPinGrp, EVO_PinGroupExpr *m_pinGrpExp)
{
	m_strSlotPinGrp = strSlotPinGrp;
	m_pinGroupExpAll = m_pinGrpExp;
	m_strSelPins = strSlotPinGrp;
	m_strSelAssocHwPins = strSlotPinGrp;
	m_bAllPinsSelected = true;
}


void SmcBoard::resetPinSelections()
{
	m_strSelPins = m_strSlotPinGrp;
	m_strSelAssocHwPins = m_strSlotPinGrp;
	m_bAllPinsSelected = true;
}


static int ascendingPinSort(const wxString& first, const wxString& second)
{
	const char* p;
	int i, j;

	if(first.Len()==second.Len())
		return first.Cmp(second);
	
	for(p = first.c_str(), i = first.Len()-1; i >= 0; --i)
		if(!isdigit(*(p+i))) 
			break;

	wxString subFirst = first.Left(i+1);

	for(p = second.c_str(), j = second.Len()-1; j >= 0; --j)
		if(!isdigit(*(p+j))) 
			break;

	wxString subSecond = second.Left(j+1);

	int cmp = subFirst.Cmp(subSecond);

	if(cmp == 0) {
		subFirst = first.Mid(i+1);
		subSecond = second.Mid(j+1);
		long lFirst, lSecond;
		subFirst.ToLong(&lFirst);
		subSecond.ToLong(&lSecond);
		return  lFirst < lSecond ? -1 : (lFirst > lSecond ? 1 : 0);
	}
	return cmp;
}

bool SmcBoard::getSlotAllPins(wxArrayString& arrSlotPins)
{
	// if there is no Pin group defined for this slot
	if(!m_pinGroupExpAll)
		return false;

	wxString str;
	{
		SharedMemory::lock shmLock;
		str = m_pinGroupExpAll->GetString();
	}

	int ind = 0;

	for(;;) {
		ind = str.Find('+');
		if(ind == wxNOT_FOUND)
		{
			arrSlotPins.Add(str);
			break;
		}
		else
		{
			arrSlotPins.Add(str.Left(ind));
			str = str.Mid(ind+1);
		}
	}
	arrSlotPins.Sort(ascendingPinSort); //ascendingSort
	return true;
}


bool SmcBoard::getSlotPins(wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins)
{
	strSlotPinGrp = m_strSlotPinGrp;
	strSelPins = m_strSelPins;
	return getSlotAllPins(arrSlotPins);
}

bool SmcBoard::getSlotAssocHwPins(wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelAssocHwPins)
{
	strSlotPinGrp = m_strSlotPinGrp;
	strSelAssocHwPins = m_strSelAssocHwPins;
	return getSlotAllPins(arrSlotPins);
}

void SmcBoard::setSlotPinSel(const wxString& strSelPins)
{
	m_strSelPins = strSelPins;

// =======  Check if all pins selected

	wxArrayString arrSlotPins;

	if ( !m_strSlotPinGrp.IsEmpty())
	{
		m_bAllPinsSelected = false;

		if (strSelPins.Find('-') == wxNOT_FOUND)
		{
			if (strSelPins.Contains(m_strSlotPinGrp))
			{
				m_bAllPinsSelected = true;
			}
			else if( getSlotAllPins(arrSlotPins) )
			{
				int iPins = arrSlotPins.GetCount();
				int len = strSelPins.Length();
				char buff[len+1];
				strcpy(buff, strSelPins.c_str());

				char* l;
				char * szPin = strtok_r(buff, "+ \t", &l);

				while(szPin) 
				{
					--iPins;
					szPin = strtok_r(NULL, "+ \t", &l);
				}

				m_bAllPinsSelected = !iPins;
			}
		}
	}
}


void SmcBoard::setSlotAssociatedHwPins(const wxString& strSelPins)
{
	m_strSelAssocHwPins = strSelPins;

    // =======  No need to check if all pins selected
}


bool SmcBoard::isTheSame(int iSlot, const char* instr, const char* partNo, const char* serialNo)
{
	return 	m_slot == iSlot &&
			m_instr.IsSameAs(instr) && 
			m_partNo.IsSameAs(partNo) && 
			m_serialNo.IsSameAs(serialNo);
}


// defined in SmcHwNameDictionary.cpp
int ResolveCommaSeparatedStrings(const char* szTextWithCommas, wxArrayString& sarrTokens);

bool SmcBoard::isInstrTask(const char* szHardwareType) const
{ 
	const char* szInstrTypeName;
	wxArrayString sarrTokens;
	int n = ::ResolveCommaSeparatedStrings(szHardwareType, sarrTokens);

	while(n--)
	{
		vector<string> instrumentTypes;
		if (SmcHwNameDictionary::GetInstance()->GetInstrumentTypes(instrumentTypes, sarrTokens[n].c_str()))
		{
			for (int i = 0; i < instrumentTypes.size(); i++)
			{
				szInstrTypeName = instrumentTypes[i].c_str();
				if(szInstrTypeName  &&  m_instr.IsSameAs(szInstrTypeName, false))
					return true;
			}
		}
	}

	return false;

//	const char* szInstrTypeName = SmcHwNameDictionary::GetInstance()->GetInstrumentType(szHardwareType);

//	return (szInstrTypeName   &&   m_instr.IsSameAs(szInstrTypeName, false)); 
}


//==================================================================================
//		SmcTesterConfig
//==================================================================================

const SmcTesterConfig::SystemInfo SmcTesterConfig::m_SystemInfos[SC_ALL]=
{
// SC_XSERIES
	{"Xseries",		256},

// SC_DMD
	{"DMD",			10},

// SC_PHX
	{"PHX",			32},

// SC_GENERIC
	{"Generic",		32}
};

// Constructor implementation
SmcTesterConfig::SmcTesterConfig() : 
	testerBus(Cosmos::CapArea::rootArea("TesterBus"))
	,m_eSysConfigurator(SC_UNKOWN)
	,m_simMode(false)
	,m_pLbBuckets(NULL)
	,m_iLbBuckets(0)
	,m_iBucketLoadboard(0)
{
//std::cerr<<" Cap created: area = "<< testerBus->getAreaName().c_str()<<std::endl;
//std::cerr<<" Help out:"<< testerBus->help("*")<<std::endl;
	testerBus->getB("IsSimMode", m_simMode);
}

// Destructor implementation
SmcTesterConfig::~SmcTesterConfig()
{
	SmcMapCageSlots::iterator itrCage;
	for(  itrCage = m_mapTesterCageSlots.begin(); itrCage != m_mapTesterCageSlots.end(); ++itrCage)
	{
		SmcSlotMap* pMapSlots = itrCage->second;
        for(  SmcSlotMap::iterator itrSlot = pMapSlots->begin(); itrSlot != pMapSlots->end(); ++itrSlot)
		{
			delete itrSlot->second;
		}
		delete itrCage->second;
	}


	SmcMapInstr::iterator itrInstr;
	for(  itrInstr = m_mapInstr.begin(); itrInstr != m_mapInstr.end(); ++itrInstr)
	{
		SmcMapSlotNums* pMapCageSlots = itrInstr->second;
		SmcMapSlotNums::iterator itrCage;
		for(  itrCage = pMapCageSlots->begin(); itrCage != pMapCageSlots->end(); ++itrCage)
		{
			delete itrCage->second;
		}
		delete itrInstr->second;
	}
	delete [] m_pLbBuckets;
}

SmcTesterConfig& SmcTesterConfig::getInstance()
{
    static SmcTesterConfig pInstance ;
	return pInstance;
}

SmcTesterConfig::ESystemConfigurator SmcTesterConfig::systemConfigurator()
{
	if (m_eSysConfigurator == SC_UNKOWN) 
	{
		string sysConfiguratorName;
		testerBus->getS("SysConfigurator", sysConfiguratorName);

		for (int i = 0; i < SC_ALL; i++ )
		{
			if ( !sysConfiguratorName.compare(m_SystemInfos[i]._configuratorName))
			{
				m_eSysConfigurator = ESystemConfigurator(i);

				testerBus->getS("SystemType", m_systemTypeName);
				break;
			}
		}
	}

	return m_eSysConfigurator;
}

// This should be called only once, after utlrt is ready.
bool SmcTesterConfig::testerInventory()
{
#if 0
	std::cout << "SmcTesterConfig::testerInventory()" << std::endl;
#endif
	Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
	Resource->setS( "Name" , "AllSystemResources");

	Cosmos::ArrayOfString listSlots;
	Resource->getSarray("ListSlots", listSlots, 0, 0);
	for (int i = 0; i < listSlots.size();i++)
	{
		Resource->setS( "Name" , listSlots[i]);

		int slot;
		Resource->getI("SlotId", slot);

		string strName;
		string strFactoryName;
		string strMktgName;
		string strSafeName;

		Cosmos::CapArea::Pointer InstrType(Resource->getArea("InstrType"));
		InstrType->getS("FactoryName", strFactoryName);
		InstrType->getS("TypeName", strSafeName);

		Cosmos::CapArea::Pointer Instrument(Resource->getArea("Instrument"));
#if 0   // old version of taking name and full name
		Instrument->getS( "FullName" , strFactoryName);
#endif
		Instrument->getS( "Name" , strName);
		Instrument->getS( "MarketingName" , strMktgName);

		std::string shortName;

		if(!strMktgName.empty())
		{
			// Remove the LTXC prefix from the instrument name, if present.  It
			// clutters up the GUI display.
			shortName = strMktgName;
			if(0 == strncmp(strMktgName.c_str(), "LTXC_", 5))
			{
				shortName = shortName.substr(5);
			}
			if(strSafeName != "LTXC_PHX_SDU")
			{
			SmcHwNameDictionary::GetInstance()->RegisterInstrumentShortName(strFactoryName.c_str(), shortName.c_str());
		}

		}


		Cosmos::CapArea::Pointer InstrId(Instrument->getArea("InstrId"));
		string partNum;

		InstrId->getS( "PartNum" , partNum);
		string serialNum;
		InstrId->getS( "SerialNum" , serialNum);

		string vRev;                     // SPR 160529
		InstrId->getS( "VRev" , vRev);
		string fullName;
		if(strSafeName == "LTXC_PHX_SDU")
		{
			if(atoi(vRev.c_str()) >= 10)
			{
				fullName = "LTXC_PHX_SDU2";
				shortName = "PHX_SDU2";
			}
			else
			{
				fullName = "LTXC_PHX_SDU";
				shortName = "PHX_SDU";
			}
			SmcHwNameDictionary::GetInstance()->RegisterInstrumentShortName(fullName.c_str(), shortName.c_str());
		}


#if defined(DEBUG)
		cout <<"  Slot = "<< slot;
		if(strSafeName == "LTXC_PHX_SDU")
			cout << ", FullName = "<< fullName ;     // SPR 160529
		else
		cout << ", Factory Name = "<< strFactoryName ;
		cout << ", Name = "<< strName ;
		cout << ", PartNum = "<< partNum;
		cout << ", VRev = "<< vRev;     // SPR 160529
		cout << ", SerialNum = "<< serialNum << endl;
#endif

#if RIDICT_USE_FULL_INSTRUMENT_NAME
		if(isTestableBoard(strFactoryName.c_str()))
		{
			if(strSafeName == "LTXC_PHX_SDU")
				insertBoard( slot, fullName.c_str(), partNum.c_str(), serialNum.c_str());    // SPR 160529
					else
			insertBoard( slot, strFactoryName.c_str(), partNum.c_str(), serialNum.c_str());
		}
#else
		if(isTestableBoard(strName.c_str()))
		{
			insertBoard( slot, strName.c_str(), partNum.c_str(), serialNum.c_str());
		}
#endif
	}

	m_tophatSlots.Clear();
	LTXC::Core::Resource resourceGroup("LTXC_TAILOR_TOPHAT");
	//Check for LTXC_TAILOR_TOPHAT availability
	Resource->setS( "FindName" , "LTXC_TAILOR_TOPHAT");
	bool isValid;
	Resource->getB( "IsValid" , isValid);
	if (isValid)
	{
		Resource->setS("Name", "LTXC_TAILOR_TOPHAT");
		
		Cosmos::ArrayOfString listSlotsTop;
		Resource->getSarray("ListSlots", listSlotsTop, 0, 0);
		for (int i = 0; i < listSlotsTop.size(); i++)
		{
			Resource->setS("Name", listSlotsTop[i]);
			int slot;
			Resource->getI("SlotId", slot);
			m_tophatSlots.Add(slot);
		}
	}
	
	//cout << "System Configurator name = " << sysConfiguratorName() << endl;
	//dumpTesterSlots();
	//dumpTesterBoards();

#ifdef GLOBAL_OPTIONS
	GlobalOptions();
#endif 
	//dumpCustomActions();
	//dumpGlobalTaskList();

	if(!updateTesterLoadboards())
		return false;

	testarLbBuckets();
	return true;
}

void SmcTesterConfig::getPinGroupNames () 
{
	SharedMemory::lock shmLock;
	int num = TR_GetNumOfNames ( EV_PIN_GROUP );
	// make the transport structure...
	char_list_xt *Items = new char_list_xt ( num, OBJECT_NAME_LENGTH ); 
	TR_GetNameList ( Items->get_list(), num, OBJECT_NAME_LENGTH, EV_PIN_GROUP );
	int nn = 0, len = Items->list_length();

#if defined(DEBUG)
	if(!len)
		std::cerr<<" There are no Pin Groups defined!"<< std::endl;
#endif

	for ( nn=0; nn<len; nn++)  {
		wxString strPinGroup(Items->get_entry(nn));

		//std::cout<<" strPinGroup : "<< strPinGroup <<std::endl;

		if (strPinGroup.Left(4)=="Slot" && strPinGroup.Right(4)=="Pins") {

			wxString strSlot(strPinGroup.Mid(4, strPinGroup.Len()-8));
			long slot=0;
			strSlot.ToLong(&slot);
			//std::cout<<" slot : "<< slot <<std::endl;

			EVO_PinGroup *pinGroup = (EVO_PinGroup *)TR_FindSymbol(strPinGroup, EV_PIN_GROUP);
			EVO_PinGroupExpr *pinGroupExp = pinGroup->GetExpr();

			if(m_mapSlot.find(slot) == m_mapSlot.end()) {
				std::cout<<" There is no Slot defined for Pin Group : "<< strPinGroup << std::endl;
			}
			else {
				SmcBoard* pBoard = m_mapSlot[slot];
				pBoard->setPinGroupAll(strPinGroup, pinGroupExp);
			}
		}
	}
	delete Items;
}

void SmcTesterConfig::getTesterCages(ArrayOfUInts& arrCages)
{
	arrCages.Empty();
	arrCages.Alloc(m_mapTesterCageSlots.size());

	for(SmcMapCageSlots::iterator itrCage = m_mapTesterCageSlots.begin(); itrCage != m_mapTesterCageSlots.end(); ++itrCage)
		arrCages.Add(itrCage->first);

	//arrCages.Sort();
}

void SmcTesterConfig::getTesterCageSlots(unsigned int uiCage, ArrayOfUInts& arrSlots)
{
	assert(m_mapTesterCageSlots.find(uiCage) != m_mapTesterCageSlots.end());

	arrSlots.Empty();
    for(  SmcSlotMap::iterator itrSlot = m_mapTesterCageSlots[uiCage]->begin(); itrSlot != m_mapTesterCageSlots[uiCage]->end(); ++itrSlot)
		arrSlots.Add(itrSlot->first);
}

void SmcTesterConfig::getTesterTophatSlots(ArrayOfUInts& arrTophatSlots)
{
	arrTophatSlots.Empty();
	for ( int i = 0; i < m_tophatSlots.GetCount(); i++)
		arrTophatSlots.Add(m_tophatSlots[i]);
}


wxString SmcTesterConfig::getSlotInstrName(unsigned int uiCage, unsigned int uiSlot)
{
	assert(m_mapTesterCageSlots.find(uiCage) != m_mapTesterCageSlots.end());
	assert(m_mapTesterCageSlots[uiCage]->find(uiSlot) != m_mapTesterCageSlots[uiCage]->end());

	wxString name = (*m_mapTesterCageSlots[uiCage])[uiSlot]->m_instr;

///@@@	if(	name.Left(4)=="PHX_" || name.Left(4)=="DMD_" ) 
///@@@		name = name.Mid(4);

	return name;
}

void SmcTesterConfig::getSlotInstrInfo(unsigned int uiCage, unsigned int uiSlot, wxString& name, wxString& partNo, wxString& serialNo)
{
	assert(m_mapTesterCageSlots.find(uiCage) != m_mapTesterCageSlots.end());
	assert(m_mapTesterCageSlots[uiCage]->find(uiSlot) != m_mapTesterCageSlots[uiCage]->end());

	SmcSlotMap* pSlotMap = m_mapTesterCageSlots[uiCage];

	name = getSlotInstrName(uiCage, uiSlot);
	partNo = (*pSlotMap)[uiSlot]->m_partNo;
	serialNo = (*pSlotMap)[uiSlot]->m_serialNo;
}

#ifdef UNUSED_SMC_CODE
void SmcTesterConfig::getInstrLtxcNames(wxArrayString&  arrInstr)
{
	arrInstr.Empty();
	arrInstr.Alloc(m_mapInstr.size());

    for(  SmcMapInstr::iterator itrInstr = m_mapInstr.begin(); itrInstr != m_mapInstr.end(); ++itrInstr)
		arrInstr.Add(itrInstr->first);
	arrInstr.Sort();
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcTesterConfig::getInstrCages(wxString& strInstr, ArrayOfUInts& arrCages)
{
	assert(m_mapInstr.find(strInstr) != m_mapInstr.end());
	arrCages.Empty();

	SmcMapSlotNums* pMapCageSlots = m_mapInstr[strInstr];

	arrCages.Alloc(pMapCageSlots->size());
	for( SmcMapSlotNums::iterator itrCage = pMapCageSlots->begin(); itrCage != pMapCageSlots->end(); ++itrCage)
		arrCages.Add(itrCage->first);
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcTesterConfig::getInstrCageSlots(wxString& strInstr, unsigned int uiCage, ArrayOfUInts& arrSlots)
{
	assert(m_mapInstr.find(strInstr) != m_mapInstr.end());
	assert(m_mapInstr[strInstr]->find(uiCage) != m_mapInstr[strInstr]->end());

	arrSlots.Empty();
	arrSlots = *((*m_mapInstr[strInstr])[uiCage]);
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcTesterConfig::dumpTesterSlots()
{
	ArrayOfUInts arrCages;
	getTesterCages(arrCages);

	cout  << "**********************************" << endl;

	for(unsigned int c = 0; c < arrCages.GetCount(); ++c)
	{
		unsigned int uiCage = arrCages[c];
		cout  << endl  << " Cage : " << uiCage << endl;

		ArrayOfUInts arrSlots;
		getTesterCageSlots( uiCage, arrSlots);

        for(  unsigned int s = 0; s < arrSlots.GetCount(); ++s)
		{
			unsigned int uiSlot = arrSlots[s];
			wxString name;
			wxString partNo;
			wxString serialNo;
			getSlotInstrInfo(uiCage, uiSlot, name, partNo, serialNo);

			cout 		<< "     Slot : " << uiSlot << endl \
						<< "  		Name : " << name.c_str() << endl \
						<< "  		PartNo : " << partNo.c_str() << endl \
						<< "  		Serial : "<< serialNo.c_str() << endl;
			if(m_mapSlot[uiSlot]->m_pLoadBoard) {
				cout 	<< "  		LoadBoard : "<< m_mapSlot[uiSlot]->m_pLoadBoard->m_slot << endl;
			cout << endl;
			}
		}
	}
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcTesterConfig::dumpTesterBoards()
{
	wxArrayString  arrInstr;
	cout  << "+++++++++++++++++++++++++" << endl;

	getInstrLtxcNames(arrInstr);

	for(unsigned int i = 0; i < arrInstr.GetCount(); ++i)
	{
		wxString name = arrInstr[i];

		ArrayOfUInts arrCages;
		getInstrCages(name, arrCages);
		cout << " Name : " << name.c_str() << endl;

		for(unsigned int c = 0; c < arrCages.GetCount(); ++c)
		{
			unsigned int uiCage = arrCages[c];
			cout  << endl  << "  Cage : " << uiCage << endl;

			ArrayOfUInts arrSlots;
			getInstrCageSlots(name, uiCage, arrSlots);

			for(  unsigned int s = 0; s < arrSlots.GetCount(); ++s)
			{
				unsigned int uiSlot = arrSlots[s];
				wxString name;
				wxString partNo;
				wxString serialNo;
				getSlotInstrInfo(uiCage, uiSlot, name, partNo, serialNo);

				cout 		<< "    Slot : " << uiSlot << endl \
							<< "  	Name : " << name.c_str() << endl \
							<< "  	PartNo : " << partNo.c_str() << endl \
							<< "  	Serial : "<< serialNo.c_str() << endl \
							<< endl;
			}
		}
	}
}
#endif // UNUSED_SMC_CODE

bool SmcTesterConfig::BoardOfTpyeExists(const char* strInstrType)
{
	wxArrayString arrInstr;
	char* buff = new char [strlen(strInstrType)+1];
	strcpy(buff, strInstrType);
    char* l;
	char * szInstr = strtok_r(buff, ", \t", &l);
	while(szInstr) {
		arrInstr.Add(szInstr);
		szInstr = strtok_r(NULL, ", \t", &l);
	}
	delete [] buff;

	for(SmcSlotMap::iterator it = m_mapSlot.begin(); it != m_mapSlot.end(); ++it) {
		SmcBoard* pSlot = it->second;
		for(int i=0; i < arrInstr.GetCount(); i++) {
			if(pSlot->m_instr.Contains(arrInstr[i]))
					return true;
		}
	}
	return false;
}

void SmcTesterConfig::dumpSlotPins()
{
	wxArrayInt arrLbSlots;

	wxString strSelPins;
	for(SmcSlotMap::iterator it = m_mapSlot.begin(); it != m_mapSlot.end(); ++it) {
		unsigned int slot = it->first;
		if(it->second->m_pLoadBoard) {
			arrLbSlots.Add(it->second->m_pLoadBoard->m_slot);
		}
		else if(arrLbSlots.Index(slot)!=wxNOT_FOUND)
			continue;
		
		wxString strSlotPinGrp;
		wxArrayString arrSlotPins; 
//#define DUMP_PINS
#ifdef DUMP_PINS
		cout  << "------------------------------" << endl;
		cout << " Slot : " <<  slot << endl;
#endif //DUMP_PINS

		if(!getSelSlotPins(0, slot, strSlotPinGrp, arrSlotPins, strSelPins))
		{
#if defined(DEBUG)
            cout << " There is no Pin Group defined for slot: "<< slot << endl;
#endif
            continue;
		}
#ifdef DUMP_PINS
		cout << "   SlotPinGrp : " << strSlotPinGrp.c_str() << endl;
		cout << "  	  Pin : " ;
		for (int i = 0; i < arrSlotPins.GetCount(); i++) {
			cout << arrSlotPins[i].c_str() << ", ";
		}
		cout  << endl << "   Selected pins : " << strSelPins.c_str() << endl;
#endif //DUMP_PINS

	}
	strSelPins = getSelPins();
#ifdef DUMP_PINS
	cout  << endl << "All selected pins : " << strSelPins.c_str() << endl;
#endif //DUMP_PINS
}

wxString SmcTesterConfig::getSelPins()
{
	wxString strSelPins;

	for(SmcSlotMap::iterator it = m_mapSlot.begin(); it != m_mapSlot.end() ; ++it) {
		if(!isSlotSelected(it->second->m_cage, it->second->m_slot) || it->second->getSlotPinSel().IsEmpty()) 
			continue;
		if(!strSelPins.IsEmpty())
			strSelPins += "+";

		strSelPins += it->second->getSlotPinSel();
	}
	return strSelPins;
}

void SmcTesterConfig::getSlots(wxArrayInt& arrSlots)
{
	for(SmcSlotMap::iterator it = m_mapSlot.begin(); it != m_mapSlot.end() ; ++it) 
		arrSlots.Add(it->second->m_slot);
}

void SmcTesterConfig::slotSelect(unsigned int uiCage, unsigned int uiSlot, bool bSelect)
{
	assert(m_mapTesterCageSlots.find(uiCage) != m_mapTesterCageSlots.end());
	assert(m_mapTesterCageSlots[uiCage]->find(uiSlot) != m_mapTesterCageSlots[uiCage]->end());

	(*m_mapTesterCageSlots[uiCage])[uiSlot]->m_bSelected = bSelect;
}

bool SmcTesterConfig::isSlotSelected(unsigned int uiCage, unsigned int uiSlot)
{
	assert(m_mapTesterCageSlots.find(uiCage) != m_mapTesterCageSlots.end());
	assert(m_mapTesterCageSlots[uiCage]->find(uiSlot) != m_mapTesterCageSlots[uiCage]->end());

	return (*m_mapTesterCageSlots[uiCage])[uiSlot]->m_bSelected;
}

bool SmcTesterConfig::getSelSlotPins(unsigned int uiCage, unsigned int uiSlot, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins) 
{
	// uiCage is here for consistancy.
	// it is not used because slot pin group doesn't contain cage information in it.

	assert(m_mapSlot.find(uiSlot)!=m_mapSlot.end());
	return m_mapSlot[uiSlot]->getSlotPins(strSlotPinGrp, arrSlotPins, strSelPins);
};

bool SmcTesterConfig::getSelAssociatedPins(unsigned int uiCage, unsigned int uiSlot, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins) 
{
	// uiCage is here for consistancy.
	// it is not used because slot pin group doesn't contain cage information in it.

	assert(m_mapSlot.find(uiSlot)!=m_mapSlot.end());
	return m_mapSlot[uiSlot]->getSlotAssocHwPins(strSlotPinGrp, arrSlotPins, strSelPins);
};

wxString SmcTesterConfig::getSelAssociatedPins(unsigned int uiCage, unsigned int uiSlot)
{
	assert(m_mapTesterCageSlots.find(uiCage) != m_mapTesterCageSlots.end());
	assert(m_mapTesterCageSlots[uiCage]->find(uiSlot) != m_mapTesterCageSlots[uiCage]->end());
	return m_mapSlot[uiSlot]->getSlotAssocHwPins();
}

wxString SmcTesterConfig::getSelSlotPins(unsigned int uiCage, unsigned int uiSlot)
{
	assert(m_mapTesterCageSlots.find(uiCage) != m_mapTesterCageSlots.end());
	assert(m_mapTesterCageSlots[uiCage]->find(uiSlot) != m_mapTesterCageSlots[uiCage]->end());
	return m_mapSlot[uiSlot]->getSlotPinSel();
}

bool SmcTesterConfig::setSelSlotPinSel(unsigned int uiCage, unsigned int iSlot, wxString& strSelPins)
{
	// uiCage is here for consistancy.
	// it is not used because slot pin group doesn't contain cage information in it.

	assert(m_mapSlot.find(iSlot)!=m_mapSlot.end());
	m_mapSlot[iSlot]->setSlotPinSel(strSelPins);
	return m_mapSlot[iSlot]->IsAllPinsSelected();
}

bool SmcTesterConfig::setSelAssocHwPins(unsigned int uiCage, unsigned int iSlot, wxString& strSelPins)
{
	// uiCage is here for consistancy.
	// it is not used because slot pin group doesn't contain cage information in it.

	assert(m_mapSlot.find(iSlot)!=m_mapSlot.end());
	m_mapSlot[iSlot]->setSlotAssociatedHwPins(strSelPins);
	return true; //m_mapSlot[iSlot]->IsAllPinsSelected();
}

wxString SmcTesterConfig::getSlotsNotAllSelPins(const wxArrayInt& arrSlots)
{
	wxString strSelPins;

	int slotInd = -1;
	for(int i=0; i < arrSlots.GetCount(); i++)
	{
		if (slotInd != arrSlots[i])
		{
			slotInd = arrSlots[i];
			SmcBoard* pSmcBoard = m_mapSlot[slotInd];

			if(!pSmcBoard->m_bSelected || pSmcBoard->m_strSelPins.IsEmpty() || pSmcBoard->IsAllPinsSelected()) 
				continue;

			strSelPins += wxString::Format("\n %3d | %s", pSmcBoard->m_slot, pSmcBoard->m_strSelPins.c_str());
		}
	}
	return strSelPins;
}

//unsigned int SmcTesterConfig::PhysToLogic(unsigned int physSlot )
//{
//     return m_phxLogSlots * (physSlot / m_uiPhysSlots) + physSlot % m_uiPhysSlots;
//}
//

#ifdef GLOBAL_TASK_LIST
#ifdef UNUSED_SMC_CODE
void SmcTesterConfig::dumpGlobalTaskList()
{
	SharedMemory::lock shmLock;

	UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
	int tasks = globalTaskList->GetNumberOfTaskDescs();
	cerr << "globalTaskList->GetNumberOfTaskDescs() : " <<  tasks << endl;

	for(int i=0; i < tasks; i++) {
		UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(i);
		if(task) {
			const char *taskTesterType = task->GetTesterType();
			if(IsTesterExists(taskTesterType)){
				printf("TaskDescIndex : %d\n", task->GetTaskDescIndex());
				printf("ExternalName : %s\n", task->GetExternalName());
				printf("InternalName : %s\n", task->GetInternalName());
				printf("IsTaskEnable : %d\n", task->IsTaskEnable());
				printf("NumberOfTaskChars : %d\n", task->GetNumberOfTaskChars());
				printf("HardwareTypeStr : %s\n", task->GetHardwareTypeStr());
	//                  printf("Description : %s\n", task->GetDescription());
	//                  printf("Parent : %s\n", task->GetParent());
	//                  printf("Attribute : %s\n", task->GetAttributes());
				printf("\n");
			}
		}
	}
}
#endif // UNUSED_SMC_CODE
#endif // GLOBAL_TASK_LIST

#ifdef GLOBAL_OPTIONS
void SmcTesterConfig::GlobalOptions()
{

static const char* RolsName[]={
        "Preventative Maintenance user",
        "System Repair user",
        "Extended System Repair user",
        "Board Repair user",
        "Engineering Developer",
		"Not define role yet"
        };

	std::cerr << "void SmcTesterConfig::GlobalOptions()" <<  std::endl;

	SharedMemory::lock shmLock;

	UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
	if (!globalOptions) {
		std::cerr << "globalTaskList->GetUDSGlobalOptions() returns NULL." <<  std::endl;
		return;
	}
    DiagRoles diagRoles = globalOptions->GetUserRole();
	std::cerr << "UTL_UDSGlobalOptions::GetUserRole() returned value : " << RolsName[diagRoles] <<  std::endl;

//  UTL::PinML pinMl("ALL_PINS");
//  std:cerr <<  "pinMl.GetNumPins() " << pinMl.GetNumPins() <<  std::endl;;
//  UTL::PinML* pPinMl = new(BASE_SHMINFO) UTL::PinML();
//  std:cerr <<  "pPinMl->GetNumPins() " << pPinMl->GetNumPins();
//  delete  pPinMl;
}
#endif // GLOBAL_OPTIONS


#ifdef UNUSED_SMC_CODE
//#ifdef CUSOM_ACTIONS
void SmcTesterConfig::dumpCustomActions()
{
	SharedMemory::lock shmLock;

	UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
	fprintf(stderr, "\nUTL_UDSGlobalTaskList:\n");
	fprintf(stderr, "  GetRoleAttribute() = %s\n", globalTaskList->GetRoleAttribute());
	fprintf(stderr, "  GetNumberOfTasksInSetupList() = %d\n", globalTaskList->GetNumberOfTasksInSetupList());
	fprintf(stderr, "  GetNumberOfCustomActions() = %d\n", globalTaskList->GetNumberOfCustomActions());
	globalTaskList->DumpCustomActions(stderr);
}
//#endif
#endif // UNUSED_SMC_CODE


bool SmcTesterConfig::getTaskInstrTypes(vector<string>& instrumentTypes, const char* taskHwType) const
{
	return SmcHwNameDictionary::GetInstance()->GetInstrumentTypes(instrumentTypes, taskHwType);
}

bool SmcTesterConfig::isTestableBoard(const char* pchInstrName)
{
	wxString strInstrName(pchInstrName);
	switch (m_eSysConfigurator) {
	case SC_XSERIES:
		{
			if(strInstrName.Contains("CX_SBC") || 
			   strInstrName.Contains("DVM_CHCD") ||
			   strInstrName.Contains("_TESTHEAD"))
				return false;
		}
		break;
	case SC_DMD:
		// Nothing to exclude
		break;
	case SC_PHX:
		{
			if(strInstrName.Contains("ImaBackplane") || 
			   strInstrName.Contains("NotPresent") )
			return false;
		}
		break;
	case SC_GENERIC:
		// Nothing to exclude
		break;
	}
	return true;
}

bool SmcTesterConfig::updateTesterLoadboards()
{
	wxWindow* frame = wxTheApp->GetTopWindow();

	try {

#ifdef DEBUG_LOADBOARD 
		cout<< endl << "=== Loadboard Handlers ==="<< endl;
#endif //DEBUG_LOADBOARD 

		Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
		Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
		string ResourceName="LoadBoardHandler";

		//Check for loadboard availability
		Resource->setS( "FindName" , ResourceName);
		bool isValid;
		Resource->getB( "IsValid" , isValid);
		if (isValid == false)
			return true;

		Resource->setS( "Name" , ResourceName);
		int num_LoadBoardHandlers;
		Resource->getI("NumItems",num_LoadBoardHandlers);
		if(!num_LoadBoardHandlers)
			return true;

#ifdef DEBUG_LOADBOARD 
		cout << endl << Resource->getAreaName()<< ":" << ResourceName << " count:"<< num_LoadBoardHandlers <<endl;
#endif //DEBUG_LOADBOARD 

		Cosmos::CapArea::Pointer lbitr(Resource->getArea("SlotRsrcIter"));
		bool valid;
		for (lbitr->getB("IsValid",valid); valid; lbitr->getB("IncNext",valid)) {
			int iterIndex;
			lbitr->getI("IterIndex", iterIndex);
			bool dummyB, hasLbrd;
			lbitr->getB("CAP.AdapterBoard.ReDetect", dummyB);
			lbitr->getB("CAP.AdapterBoard.IsPresent", hasLbrd);

			// provider can be an SDU, DIBU, or SSBA
			Cosmos::CapArea::Pointer provider(lbitr->getArea("CAP.AdapterBoard.Provider"));    
			int iHandlerSlot;
			provider->getI("SlotId",iHandlerSlot);

			Cosmos::CapArea::Pointer lbrd(lbitr->getArea("CAP.AdapterBoard.Instrument"));
			int iLbSlot;
			lbrd->getI("SlotId", iLbSlot);
			string lbFullName;
			lbrd->getS("FullName",lbFullName);
			string lbName;
			lbrd->getS("Name",lbName);

			Cosmos::CapArea::Pointer lid( lbrd->getArea("InstrId"));
			string lbPartNum;
			lid->getS( "PartNum" , lbPartNum);
			string lbSerialNum;
			lid->getS( "SerialNum" , lbSerialNum);

#ifdef DEBUG_LOADBOARD 
			cout
			<< "IterIndex : "<< iterIndex
			<<", Handler slot:"<<iHandlerSlot
			<<", hasLbrd:"<<hasLbrd
			<<", LB: Slot:"<<iLbSlot
			<<", FullName:"<<lbFullName
			<<", Name:"<<lbName
			<<", PartNum:"<<lbPartNum
			<<", SerialNum:"<<lbSerialNum
			<<endl;
#endif //DEBUG_LOADBOARD 

			SmcBoard* pLbHandler = m_mapSlot[iHandlerSlot];

			const char* pchName = lbName.c_str();
			///@@@ Needs to be revised here! This solution is temporary
			if ( !lbName.compare(0,4,"PHX_"))
				pchName += 4;
			ostringstream buff;
			buff << "Slot" << iLbSlot;

			// If loadboard Slot Resource intersects with LOADBOARD_AS_INSTRUMENT special resource
			// group, then this is an instrument (e.g. Thor) installed in slot 240, and not an
			// ordinary loadboard.  The CAP area operations here are equivalent to calling
			// Resource::hasIntersect() in the utlrt process.
            Cosmos::CapArea::Pointer lbRsrc(testerBus->getArea("Resource"));
			lbRsrc->setS("FindName", "LOADBOARD_AS_INSTRUMENT");
			bool isValid=false;
			lbRsrc->getB("IsValid", isValid);
			if (isValid) {
				lbRsrc->setS("Name" , buff.str().c_str());
				lbRsrc->setS("AND" , "LOADBOARD_AS_INSTRUMENT");
				int numItems=0;
				lbRsrc->getI("NumItems", numItems);
				if (numItems == 1)
					pchName = lbFullName.c_str();   // We want the LTXC prefix in this case.
			}

			if (hasLbrd) {
				SmcBoard* pLoadboard = m_mapSlot[iLbSlot];

				if (pLoadboard) {
					if (!pLoadboard ->isTheSame(iLbSlot, pchName, lbPartNum.c_str(), lbSerialNum.c_str())) {
						removeBoard(pLoadboard);
						insertBoard(iLbSlot, pchName, lbPartNum.c_str(), lbSerialNum.c_str());
					}
				} else
					insertBoard(iLbSlot, pchName, lbPartNum.c_str(), lbSerialNum.c_str());

				pLbHandler->setLoadboard(m_mapSlot[iLbSlot]);
			} else if (pLbHandler->m_pLoadBoard) {
				removeBoard(pLbHandler->m_pLoadBoard);
				pLbHandler->setLoadboard(NULL);
			}
		}
		return true;
	} catch (Cosmos::RuntimeError& err) {
		wxMessageBox(err.getErrorData().getDetail().c_str(),"TesterBus Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "TesterBus Error:" << err.getErrorData().getDetail().c_str() << std::endl;
	} catch (wxString& msg) {
		wxMessageBox(msg,"TesterBus Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "TesterBus Error:" << msg.c_str() << std::endl;
	} catch (...) {
		wxMessageBox("Can not get Tester loadboard info from TesterBus!","TesterBus Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "TesterBus Error:" << "TesterBus Error:" <<  "Can not get Tester loadboard info from TesterBus!" << std::endl;
	}
	return false;
}

void SmcTesterConfig::insertBoard(int slot, const char* name, const char* partNo, const char* serialNo)
{
	unsigned int cage = getSlotCage(slot);
	SmcBoard *pBboard = new SmcBoard(cage, slot, name, partNo, serialNo);

	if(m_mapTesterCageSlots.find(cage) == m_mapTesterCageSlots.end())
		m_mapTesterCageSlots[cage] = new SmcSlotMap();

	SmcSlotMap* pMapSlots = m_mapTesterCageSlots[cage];

	(*pMapSlots)[slot] = pBboard;
	m_mapSlot[slot] = pBboard;

	if(m_mapInstr.find(pBboard->m_instr)== m_mapInstr.end())
		m_mapInstr[pBboard->m_instr] = new SmcMapSlotNums;

	SmcMapSlotNums *pSmcMapSlotNums = m_mapInstr[pBboard->m_instr];

	if( pSmcMapSlotNums->find(cage) == pSmcMapSlotNums->end())
		(*pSmcMapSlotNums)[cage] = new ArrayOfUInts();

	ArrayOfUInts* pArrSlots = (*pSmcMapSlotNums)[cage];
	pArrSlots->Add(slot);
}

void SmcTesterConfig::removeBoard(SmcBoard *pBboard)
{
	unsigned int cage = pBboard->m_cage;
	unsigned int slot = pBboard->m_slot;
	wxString instr = pBboard->m_instr;

	SmcSlotMap* pSmcSlotMap = m_mapTesterCageSlots[cage];
	pSmcSlotMap->erase(slot);
	if(!pSmcSlotMap->size())
	{
		delete pSmcSlotMap;
		m_mapTesterCageSlots.erase(cage);
	}

	SmcMapSlotNums *pSmcMapSlotNums = m_mapInstr[instr];
	ArrayOfUInts *pArrayOfUInts = (*pSmcMapSlotNums)[cage];
	pArrayOfUInts->Remove(slot);
	if(!pArrayOfUInts->GetCount())
	{
		delete pArrayOfUInts;
		pSmcMapSlotNums->erase(cage);
		if(!pSmcMapSlotNums->size())
		{
			delete pSmcMapSlotNums;
			m_mapInstr.erase(instr);
		}
	}
	m_mapSlot.erase(slot);
	delete pBboard; 
}

void SmcTesterConfig::testarLbBuckets()
{
	bool valid;
	int iLastLbHandler=-1;

	Cosmos::CapArea::Pointer TesterBus(Cosmos::CapArea::rootArea("TesterBus"));

	Cosmos::CapArea::Pointer lbrsrc(TesterBus->getArea("Resource"));

	string ResourceName="LoadBoardHandler";

	//Check for loadboard availability
	lbrsrc->setS( "FindName" , ResourceName);
	bool isValid;
	lbrsrc->getB( "IsValid" , isValid);
	if (isValid == false)
		return;


	lbrsrc->setS("Name",ResourceName);
	int num_LoadBoardHandlers;
	lbrsrc->getI("NumItems",num_LoadBoardHandlers);
	if(!num_LoadBoardHandlers)
		return;

	Cosmos::CapArea::Pointer lbitr(lbrsrc->getArea("SlotRsrcIter"));
	for(lbitr->getB("IsValid",valid); valid; lbitr->getB("IncNext",valid)) {
		bool dummyB;
		lbitr->getB("CAP.AdapterBoard.ReDetect", dummyB);

		// Provider can be an SDU, DIBU, or SSBA
		Cosmos::CapArea::Pointer provider(lbitr->getArea("CAP.AdapterBoard.Provider"));   
		int iHandlerSlot;
		provider->getI("SlotId",iHandlerSlot);

		if(iLastLbHandler < iHandlerSlot) 
			iLastLbHandler = iHandlerSlot;
	}

#ifdef DEBUG_LOADBOARD
	cerr<<" SmcTesterConfig::testarBuckets() => iLastLbHandler = "<< iLastLbHandler << endl;
#endif //DEBUG_LOADBOARD

	if(iLastLbHandler < 0) 
		return;

	m_iLbBuckets = iLastLbHandler / TestHeadMaxBoards() + 1 ;
#ifdef DEBUG_LOADBOARD
	cerr<<" SmcTesterConfig::testarBuckets() => m_iLbBuckets = "<< m_iLbBuckets << endl;
#endif //DEBUG_LOADBOARD

	m_pLbBuckets = new SmcBoard* [m_iLbBuckets];

	int nSize = m_iLbBuckets * sizeof(SmcBoard*);
    memset(m_pLbBuckets, 0, nSize);

	Cosmos::CapArea::Pointer lbrsrc1(TesterBus->getArea("Resource"));
	lbrsrc1->setS("Name","LoadBoardHandler");
	Cosmos::CapArea::Pointer lbitr1(lbrsrc1->getArea("SlotRsrcIter"));
	for(lbitr1->getB("IsValid",valid); valid; lbitr1->getB("IncNext",valid)) {
		bool dummyB;
		lbitr1->getB("CAP.AdapterBoard.ReDetect", dummyB);

		// Provider can be an SDU, DIBU, or SSBA
		Cosmos::CapArea::Pointer provider(lbitr1->getArea("CAP.AdapterBoard.Provider"));   
		int iHandlerSlot;
		provider->getI("SlotId",iHandlerSlot);

		int iBucket = iHandlerSlot / TestHeadMaxBoards();

		if(!m_pLbBuckets[iBucket])
		{
			m_pLbBuckets[iBucket] = m_mapSlot[iHandlerSlot];
			m_iBucketLoadboard++;
		}
	}
}

void SmcTesterConfig::bucketLoadboard(BucketLoadboard* pBucketLoadboar)
{
	int k=0;
	for(int i=0; i < m_iLbBuckets; i++) {
		SmcBoard* pLbHandler = m_pLbBuckets[i];
		if(pLbHandler) {
			SmcBoard* pLoadBoard = pLbHandler->m_pLoadBoard;
			const char* strLoadboard= pLoadBoard ? pLoadBoard->m_instr.c_str() : "Removed";
	
			pBucketLoadboar[k].iBucket = i;
			pBucketLoadboar[k].strLoadboard = strLoadboard;
	
#ifdef DEBUG_LOADBOARD
			cerr<<"SmcTesterConfig::bucketLoadboard()=> Bucket : "<< i << " strLoadboard : " <<  strLoadboard << endl;
#endif //DEBUG_LOADBOARD
	
			k++;
		}
	}
}

void SmcTesterConfig::LoadboardCages(wxArrayInt& arrCages, int iTaskInd, const char* strHardwareType)
{
	if(strHardwareType && !SmcTesterConfig::isUtilityTask(iTaskInd))
	{
		for(SmcMapCageSlots::iterator itrCage = m_mapTesterCageSlots.begin(); 
			 itrCage != m_mapTesterCageSlots.end(); ++itrCage)
		{
			int iCage = itrCage->first;
			SmcSlotMap* pMapSlots = itrCage->second;
	
			for(  SmcSlotMap::iterator itrSlot = pMapSlots->begin(); itrSlot != pMapSlots->end(); ++itrSlot)
			{
				SmcBoard* pSmcBoard = itrSlot->second;

				if(!pSmcBoard->m_bSelected || !pSmcBoard->isInstrTask(strHardwareType))
					continue;
	
				if(arrCages.Index(iCage)==wxNOT_FOUND)
					arrCages.Add(iCage);
			}
		}
	}
	else
	{
		for(int i=0; i < m_iLbBuckets; i++) {
			if(m_pLbBuckets[i] && arrCages.Index(i)==wxNOT_FOUND)
				arrCages.Add(i);
		}
	}
}

void SmcTesterConfig::SelectedBucketsOfHwType(ArraySelectedBucketTasks& arrSelBucketTasks, int iTaskInd, const char* strHardwareType)
{
	for(SmcMapCageSlots::iterator itrCage = m_mapTesterCageSlots.begin(); 
		 itrCage != m_mapTesterCageSlots.end(); ++itrCage)
	{
		int iCage = itrCage->first;
		SmcSlotMap* pMapSlots = itrCage->second;

        for(  SmcSlotMap::iterator itrSlot = pMapSlots->begin(); itrSlot != pMapSlots->end(); ++itrSlot)
		{
			SmcBoard* pSmcBoard = itrSlot->second;

			if(!pSmcBoard->m_bSelected || !pSmcBoard->isInstrTask(strHardwareType))
				continue;

			for(int i=0; i < arrSelBucketTasks.GetCount(); i++) {
				SelectedBucketTasks* pSelectedBucketTasks = arrSelBucketTasks[i];
				if(pSelectedBucketTasks->m_arrBucket.Index(iCage)==wxNOT_FOUND)
					continue;

				if(pSelectedBucketTasks->m_arrSlots.Index(pSmcBoard->m_slot)==wxNOT_FOUND)
					pSelectedBucketTasks->m_arrSlots.Add(pSmcBoard->m_slot);

				if(pSelectedBucketTasks->m_arrTasks.Index(iTaskInd)==wxNOT_FOUND)
					pSelectedBucketTasks->m_arrTasks.Add(iTaskInd);
			}
		}
	}
}

wxString SmcTesterConfig::getSlotPins(const wxArrayInt& arrSlots)
{
	wxString strSelPins;

	for(int i=0; i < arrSlots.GetCount(); i++)
	{
		SmcBoard* pSmcBoard = m_mapSlot[arrSlots[i]];
		
		if(!pSmcBoard->m_bSelected || pSmcBoard->m_strSelPins.IsEmpty()) 
			continue;

		if(!strSelPins.IsEmpty())
			strSelPins += "+";

		strSelPins += pSmcBoard->m_strSelPins;
	}
	return strSelPins;
}


wxString SmcTesterConfig::getAssocHwPins(const wxArrayString& sarrHwTypes)
{
	wxString strAssocHwPins;
	std::vector<std::string> instrumentTypes;
	for(SmcSlotMap::iterator it = m_mapSlot.begin(); it != m_mapSlot.end(); ++it) 
	{
		SmcBoard* pSmcBoard = it->second;

		for(int i=0; i < sarrHwTypes.GetCount(); i++)
		{
			if(SmcTesterConfig::getInstance().getTaskInstrTypes(instrumentTypes, sarrHwTypes[i]))
			{
				int n = instrumentTypes.size();
				while(n--)
				{
					if(pSmcBoard->m_instr.IsSameAs(instrumentTypes[n].c_str(), false))
					{
						if(!strAssocHwPins.IsEmpty())
							strAssocHwPins += "+";

						strAssocHwPins += pSmcBoard->m_strSelAssocHwPins;

						break;
					}
				}
			}
		}
	}

	return strAssocHwPins;
}


wxString SmcTesterConfig::getAssocHwPins(const wxArrayInt& arrSlots)
{
	wxString strSelPins;

	for(int i=0; i < arrSlots.GetCount(); i++)
	{
		SmcBoard* pSmcBoard = m_mapSlot[arrSlots[i]];
		
		if(!pSmcBoard->m_bSelected || pSmcBoard->m_strSelPins.IsEmpty()) 
			continue;

		if(!strSelPins.IsEmpty())
			strSelPins += "+";

		strSelPins += pSmcBoard->m_strSelPins;
	}
	return strSelPins;
}


#ifdef DEBUG_LOADBOARD
void SmcTesterConfig::changeLoadboard(int iLbHandler, const char* partName)
{
	cout<< endl << "*** Change Loadboard ***"<< endl;
	cout
	<< "Lb Handler num:"<< iLbHandler
	<<", Lb partName:"<< partName
	<<endl;

	try {
		Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
		Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
		string ResourceName="LoadBoardHandler";
		Resource->setS( "Name" , ResourceName);

		Cosmos::CapArea::Pointer adp( testerBus->getArea("AdapterBoard"));

		char buf[32]={0};
		sprintf(buf, "LoadBoardHandler[%d]", iLbHandler);
		adp->setS("HWContext.Resource",buf);  

		Cosmos::ArrayOfString sarr(1);  
		sarr[0] = "PartName=";
		sarr[0] += partName;
		adp->setSarray("SimulationId",0,sarr);

		bool dummyB, hasLbrd;
		adp->getB("ReDetect", dummyB);
		adp->getB("IsPresent", hasLbrd);

    } catch (Cosmos::RuntimeError& err) {
		cout << "TesterBus Error:" << err.getErrorData().getDetail().c_str() << endl;
	}
}
#endif //DEBUG_LOADBOARD


void SmcTesterConfig::lbOptMandTaskCages(wxArrayInt& arrCages, int iTaskInd, const char* strHardwareType)
{
	for(SmcMapCageSlots::iterator itrCage = m_mapTesterCageSlots.begin(); 
		 itrCage != m_mapTesterCageSlots.end(); ++itrCage)
	{
		int iCage = itrCage->first;
		SmcSlotMap* pMapSlots = itrCage->second;

        for(  SmcSlotMap::iterator itrSlot = pMapSlots->begin(); itrSlot != pMapSlots->end(); ++itrSlot)
		{
			SmcBoard* pSmcBoard = itrSlot->second;

			if(!pSmcBoard->m_bSelected || !pSmcBoard->isInstrTask(strHardwareType))
				continue;

			if(arrCages.Index(iCage)==wxNOT_FOUND)
				arrCages.Add(iCage);
		}
	}
}

void SmcTesterConfig::lbOptMandTaskSlots(ArraySelectedBucketTasks& arrSelBucketTasks, int iTaskInd, const char* strHardwareType)
{
	for(SmcMapCageSlots::iterator itrCage = m_mapTesterCageSlots.begin(); 
		 itrCage != m_mapTesterCageSlots.end(); ++itrCage)
	{
		int iCage = itrCage->first;
		SmcSlotMap* pMapSlots = itrCage->second;

        for(  SmcSlotMap::iterator itrSlot = pMapSlots->begin(); itrSlot != pMapSlots->end(); ++itrSlot)
		{
			SmcBoard* pSmcBoard = itrSlot->second;

			if(!pSmcBoard->m_bSelected || !pSmcBoard->isInstrTask(strHardwareType))
				continue;

			SelectedBucketTasks* pSelectedBucketTasks = arrSelBucketTasks[0];
			if(pSelectedBucketTasks->m_arrBucket.Index(iCage)==wxNOT_FOUND)
				continue;

			if(pSelectedBucketTasks->m_arrSlots.Index(pSmcBoard->m_slot)==wxNOT_FOUND)
				pSelectedBucketTasks->m_arrSlots.Add(pSmcBoard->m_slot);
		}
	}
}

bool SmcTesterConfig::isUtilityTask(int iTaskInd) 
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTaskInd);
	if (task)
	{
		const static char* pchUtility="Utility";
		const char* attributes = task->GetAttributes();
		return attributes && strstr(attributes, pchUtility);
	}
	return false;
}

bool SmcTesterConfig::IsSlotPinGroupExist(unsigned int slot)
{
	assert(m_mapSlot.find(slot)!=m_mapSlot.end());
	return m_mapSlot[slot]->IsPinGroupExist();
}

bool SmcTesterConfig::IsSlotAllPinsSelected(unsigned int slot) 
{
	assert(m_mapSlot.find(slot)!=m_mapSlot.end());
	return m_mapSlot[slot]->IsAllPinsSelected();
}

bool SmcTesterConfig::IsTesterExists(const char* strTesterTypes)
{
	if(!strTesterTypes || strTesterTypes[0]==0)
		return true;

	char* buff = new char [strlen(strTesterTypes)+1];
	strcpy(buff, strTesterTypes);
    char* l;
	char * szInstr = strtok_r(buff, ", \t", &l);
	while(szInstr) {
		if( !strcmp(sysConfiguratorName(), szInstr))
		{
			delete [] buff;
			return true;
		}
		szInstr = strtok_r(NULL, ", \t", &l);
	}
	delete [] buff;
	return false;
}


void SmcTesterConfig::ResetAllPins()
{
	// Reset all selected instrument and associated HW pins
	for(SmcMapCageSlots::iterator itrCage = m_mapTesterCageSlots.begin(); 
		 itrCage != m_mapTesterCageSlots.end(); ++itrCage)
	{
		int iCage = itrCage->first;
		SmcSlotMap* pMapSlots = itrCage->second;

		for(SmcSlotMap::iterator itrSlot = pMapSlots->begin();    itrSlot != pMapSlots->end();    ++itrSlot)
		{
			SmcBoard* pSmcBoard = itrSlot->second;

			pSmcBoard->resetPinSelections();
		}
	}
}



