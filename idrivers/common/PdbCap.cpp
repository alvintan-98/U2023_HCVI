/*************************************************************************\
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "PdbCap.h"
#include "PersistentDB.h"
#include <sstream>

using namespace LTXC;
using namespace Cosmos;
using namespace DCV;
using namespace PDB;
using namespace std;

//#define DEBUG_STANDALONE

namespace {

	Cosmos::CapImpl::CallbackToken tVerbose     ("Verbose",   "Turn on verbose messages on PDB transactions.");
	Cosmos::CapImpl::CallbackToken tTaskName    ("TaskName", "Set/Get task name.");
	Cosmos::CapImpl::CallbackToken tSetTaskCalInt       ("SetTaskCalInt", "Set task calibration interval.");
	Cosmos::CapImpl::CallbackToken tGetCalIntPerSlot    ("GetCalIntPerSlot", "Get task calibration interval.");
	Cosmos::CapImpl::CallbackToken tGetSlotReleaseName  ("GetSlotReleaseName", "Get calibration SW release name.");
	Cosmos::CapImpl::CallbackToken tGetCalFailStatus    ("GetCalFailStatus", "Get cal fail status per slot, true==FAIL.");
	Cosmos::CapImpl::CallbackToken tSetSlot2SlotCalFlag ("SetSlot2SlotCalFlag", "Set per-task slot-to-slot cal flag.");
	Cosmos::CapImpl::CallbackToken tSlotNum     ("SlotNum",    "Set/Get slot number.");
	Cosmos::CapImpl::CallbackToken tPassChnls   ("PassChannels", "Set/Get pass channels list.");
	Cosmos::CapImpl::CallbackToken tFailChnls   ("FailChannels",   "Set/Get fail channels list.");
	Cosmos::CapImpl::CallbackToken tTime        ("Time",  "Set/Get time value.");
	Cosmos::CapImpl::CallbackToken tWrTime      ("WriteTime",  "Set/Get time value for writing.");
	Cosmos::CapImpl::CallbackToken tLastRunTime ("LastRunTime", "Get per-task, per-slot last run time.");
	Cosmos::CapImpl::CallbackToken tWrResults   ("WriteResults", "Write per-task, per-slot pas/fail channels to PDB.");
	Cosmos::CapImpl::CallbackToken tRdResults   ("ReadResults", "Read per-task, per-slot pas/fail channels from PDB.");
	Cosmos::CapImpl::CallbackToken tClrResults  ("ClearResults", "Clear all data from the PDB for a given task name and slot.");

	Cosmos::CapImpl::CallbackToken tLoadPdb     ("LoadPdb", "Load data from PDB.");
	Cosmos::CapImpl::CallbackToken tLoadPdbDone	("LoadPdbDone", "Load data from PDB done.");

	Cosmos::CapImpl::CallbackToken tSavePdb     ("SavePdb", "Save data to PDB.");
	Cosmos::CapImpl::CallbackToken tSavePdbDone ("SavePdbDone", "Save data to PDB done.");

	Cosmos::CapImpl::CallbackToken tCheckCalExpired    ("CheckCalExpired", "Check calibration expired status.");
	Cosmos::CapImpl::CallbackToken tCalExpiredStatus   ("CalExpiredStatus", "Get calibration expired status.");
	Cosmos::CapImpl::CallbackToken tSlot2SlotCalStatus ("Slot2SlotCalStatus", "Get slot-to-slot cal status.");

	Cosmos::CapImpl::CallbackToken tSelectedSlots ("SelectedSlots", "Set slots to be selected.");

	PdbCapFactory _PdbCapFactory;
}

PdbCapFactory::PdbCapFactory():
	CapFactory("DCV.PDB"), _verbose(false),m_PersistentDb(NULL)
{
	// Factories main responsibilty is to register the tokens at instantiation time.

	add(new Cosmos::CapFactoryBCallback<PdbCapFactory> (tVerbose,this, &PdbCapFactory::setVerbose,NULL));

	add(new Cosmos::CapDriverICallback<PdbCapDriver,PdbCapFactory>(tTime, this, &PdbCapDriver::setTime, NULL));
	add(new Cosmos::CapDriverICallback<PdbCapDriver,PdbCapFactory>(tWrTime, this, &PdbCapDriver::setWriteTime, NULL));
	add(new Cosmos::CapDriverSCallback<PdbCapDriver,PdbCapFactory>(tTaskName, this, &PdbCapDriver::setTaskName, NULL));
	add(new Cosmos::CapDriverICallback<PdbCapDriver,PdbCapFactory>(tSetTaskCalInt,this,&PdbCapDriver::setTaskCalInt, NULL));
	add(new Cosmos::CapDriverICallback<PdbCapDriver,PdbCapFactory>(tGetCalIntPerSlot,this, NULL, &PdbCapDriver::GetCalIntPerSlot));
	add(new Cosmos::CapDriverSCallback<PdbCapDriver,PdbCapFactory>(tGetSlotReleaseName,this, NULL, &PdbCapDriver::getSlotReleaseName));
	add(new Cosmos::CapDriverBCallback<PdbCapDriver,PdbCapFactory>(tGetCalFailStatus,this, NULL, &PdbCapDriver::getCalFailStatus));
	add(new Cosmos::CapDriverBCallback<PdbCapDriver,PdbCapFactory>(tSetSlot2SlotCalFlag,this, &PdbCapDriver::setSlot2SlotCalFlag, NULL));
	add(new Cosmos::CapDriverICallback<PdbCapDriver,PdbCapFactory>(tSlotNum,this,&PdbCapDriver::setSlotNum, NULL));
	add(new Cosmos::CapDriverSCallback<PdbCapDriver,PdbCapFactory>(tPassChnls,this,&PdbCapDriver::setPassChnls,&PdbCapDriver::getPassChnls));
	add(new Cosmos::CapDriverSCallback<PdbCapDriver,PdbCapFactory>(tFailChnls,this,&PdbCapDriver::setFailChnls,&PdbCapDriver::getFailChnls));
	add(new Cosmos::CapDriverICallback<PdbCapDriver,PdbCapFactory>(tLastRunTime, this, NULL, &PdbCapDriver::getLastRunTime));
	add(new Cosmos::CapDriverInvokeCallback<PdbCapDriver,PdbCapFactory> (tWrResults,this, &PdbCapDriver::WriteResults));
	add(new Cosmos::CapDriverInvokeCallback<PdbCapDriver,PdbCapFactory> (tRdResults,this, &PdbCapDriver::ReadResults));
	add(new Cosmos::CapDriverInvokeCallback<PdbCapDriver,PdbCapFactory> (tClrResults,this, &PdbCapDriver::clearResults));

	add(new Cosmos::CapDriverInvokeCallback<PdbCapDriver,PdbCapFactory> (tLoadPdb,this, &PdbCapDriver::LoadPdb));
	add(new Cosmos::CapDriverBCallback<PdbCapDriver,PdbCapFactory>(tLoadPdbDone, this, NULL, &PdbCapDriver::getLoadPdbDone));

	add(new Cosmos::CapDriverInvokeCallback<PdbCapDriver,PdbCapFactory> (tSavePdb,this, &PdbCapDriver::SavePdb));
	add(new Cosmos::CapDriverBCallback<PdbCapDriver,PdbCapFactory>(tSavePdbDone, this, NULL, &PdbCapDriver::getSavePdbDone));

	add(new Cosmos::CapDriverInvokeCallback<PdbCapDriver,PdbCapFactory> (tCheckCalExpired,this, &PdbCapDriver::checkCalExpired));
	add(new Cosmos::CapDriverBCallback<PdbCapDriver,PdbCapFactory>(tCalExpiredStatus, this, NULL, &PdbCapDriver::getCalExpiredStatus));
	add(new Cosmos::CapDriverBCallback<PdbCapDriver,PdbCapFactory>(tSlot2SlotCalStatus, this, NULL, &PdbCapDriver::getSlot2SlotCalStatus));

	add(new Cosmos::CapDriverICallback<PdbCapDriver,PdbCapFactory>(tSelectedSlots, this, NULL, NULL, &PdbCapDriver::setSelectedSlots, NULL));

#if 0
	std::cout<<"DCV.PDB CapConnection registered."<<std::endl;
#endif

#ifdef DEBUG_STANDALONE
	Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();

	if ( !m_PersistentDb) {
		m_PersistentDb = PersistentDb::getInstance();
		m_PersistentDb->initializePdb();
	}
#endif //DEBUG_STANDALONE

}

PdbCapFactory::~PdbCapFactory() 
{
	delete m_PersistentDb;
}

void PdbCapFactory::setVerbose(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	_verbose = val;

     std::cout<<"VerboseMode "<<(_verbose?"enabled":"disabled")<<std::endl;	
}

PdbCapDriver* PdbCapFactory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
//	std::cout<<"PdbCapFactory::driverTokenHandler()"<<std::endl;

	PdbCapDriver *dvr = static_cast<PdbCapDriver*>(cxt.getDriver(this));
	if (!dvr) {
		dvr = new PdbCapDriver(*this, *m_PersistentDb);
		cxt.setDriver(this, dvr);
	}
	return dvr;
}

void PdbCapFactory::doInit (Cosmos::CapContext&) 
{
#ifndef DEBUG_STANDALONE
	if ( !m_PersistentDb) {
		m_PersistentDb = PersistentDb::getInstance();
		m_PersistentDb->initializePdb();
	}
#endif //DEBUG_STANDALONE
}

void PdbCapFactory::doReset(Cosmos::CapContext&) 
{
	if (getVerbose())
		std::cout<<"PdbCapFactory::doReset()"<<std::endl;
};

//////////////////////////////////////////////////////////////////////

PdbCapDriver::PdbCapDriver(PdbCapFactory &parent, PersistentDb& pdb):
	CapDriver(parent)
	, m_pdb(pdb)
	, m_iSlot(-1)
	, m_time(0)
	, m_wrTime(0)
	, m_tLastRun(0)
	, m_slotsloaded(true)
	, m_iTaskCalInt(0)
	, m_calExpired(false)
	, m_bTaskSlotCalFlag(false)
{
}

PdbCapDriver::~PdbCapDriver()
{
}

void PdbCapDriver::setTaskName (const Cosmos::Token&, const std::string& sVal, Cosmos::CapContext&, bool)
{
	m_strTask = sVal;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::setTaskName() : " << m_strTask << std::endl;
}

void PdbCapDriver::setTaskCalInt(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool)
{
	m_iTaskCalInt = iVal;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::setTaskCalInt() : " << m_iTaskCalInt << std::endl;
}

void PdbCapDriver::GetCalIntPerSlot(const Cosmos::Token& token, int& iVal, Cosmos::CapContext& cxt)
{
	iVal = m_pdb.getCalIntervalPerSlot(m_iSlot); 

	if (getMyFactory().getVerbose())
		std::cout << "Saved cal interval for slot " << m_iSlot << " = " << iVal << std::endl;
}

void PdbCapDriver::getSlotReleaseName(const Cosmos::Token& token, std::string& sVal, Cosmos::CapContext& cxt)
{
	sVal = m_pdb.getReleaseNamePerSlot(m_iSlot); 

	if (getMyFactory().getVerbose())
		std::cout << "Saved release name for slot " << m_iSlot << " = " << sVal << std::endl;
}

void PdbCapDriver::getCalFailStatus(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt)
{
	bVal = m_pdb.getCalFailStatusPerSlot(m_iSlot); 

	if (getMyFactory().getVerbose())
		std::cout << "Cal fail status for slot " << m_iSlot << " = " << bVal << std::endl;
}

void PdbCapDriver::setSlot2SlotCalFlag(const Cosmos::Token& token, bool bVal, Cosmos::CapContext& cxt, bool)
{
	m_bTaskSlotCalFlag = bVal;

	if (getMyFactory().getVerbose())
		std::cout << "Slot Cal flag for current task = " << bVal << std::endl;
}

void PdbCapDriver::setSlotNum(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool)
{
	m_iSlot = iVal;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::setSlotNum() : " << m_iSlot << std::endl;
}

void PdbCapDriver::setPassChnls(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &ccxt, bool)
{
	m_strPassChnls = sVal;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::setPassChnls() : " << m_strPassChnls << std::endl;
}

void PdbCapDriver::getPassChnls(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &ccxt)
{
	sVal = m_strPassChnls;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::getPassChnls() : " << sVal << std::endl;
}

void PdbCapDriver::setFailChnls(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &ccxt, bool)
{
	m_strFailChnls = sVal;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::setFailChnls() : " << m_strFailChnls << std::endl;
}

void PdbCapDriver::getFailChnls(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &ccxt)
{
	sVal = m_strFailChnls;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::getFailChnls() : " << sVal << std::endl;
}

void PdbCapDriver::setTime(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool)
{
	m_time = iVal;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::setTime() : " << m_time << std::endl;
}

void PdbCapDriver::getLastRunTime(const Cosmos::Token& token, int& iVal, Cosmos::CapContext& cxt)
{
	iVal = m_tLastRun;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::getLastRunTime() : " << m_tLastRun << std::endl;
}

void PdbCapDriver::setWriteTime(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool)
{
	m_wrTime = iVal;

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::setWriteTime() : " << m_wrTime << std::endl;
}

void PdbCapDriver::WriteResults(const Cosmos::Token&, Cosmos::CapContext&)
{
    time_t wrTime;

    if (m_wrTime)
        wrTime = m_wrTime;
    else
        time(&wrTime);

    if (getMyFactory().getVerbose())
        std::cout<<" PdbCapDriver::WriteResults(): "<< wrTime <<std::endl;

    m_pdb.setSlotTaskResult(m_strTask, m_iTaskCalInt, m_bTaskSlotCalFlag, m_iSlot, wrTime, m_strPassChnls, m_strFailChnls);
    m_iTaskCalInt = 0;
    m_bTaskSlotCalFlag = false;
}

// Clear (remove) all data from the PDB for a given task name and slot.
void PdbCapDriver::clearResults(const Cosmos::Token&, Cosmos::CapContext&)
{
    if (getMyFactory().getVerbose())
        std::cout<< __PRETTY_FUNCTION__ <<std::endl;

    m_pdb.clearSlotTaskResult(m_strTask, m_iSlot);
    m_iTaskCalInt = 0;
    m_bTaskSlotCalFlag = false;
}

void PdbCapDriver::ReadResults(const Cosmos::Token&, Cosmos::CapContext&)
{
	BitMask passChnls;
	BitMask failChnls;
	m_tLastRun=0;
	m_pdb.getSlotTaskResult(m_strTask, m_iSlot, m_time, m_tLastRun, passChnls, failChnls);
	stringstream pass;
	stringstream fail;
	pass << passChnls;
	m_strPassChnls =  pass.str();
	fail << failChnls;
	m_strFailChnls = fail.str();

	if (getMyFactory().getVerbose()) 
	{
		cout<<" PdbCapDriver::ReadResults() "<<endl;
		cout<<"		m_strTask: "<< m_strTask << endl;	
		cout<<"		m_iSlot: "<< m_iSlot << endl;	
		cout<<"		m_time: "<< m_time << endl;	
		cout<<"		m_tLastRun: "<< m_tLastRun << endl;	
		cout<<"		passChnls: "<< m_strPassChnls << endl;	
		cout<<"		failChnls: "<< m_strFailChnls << endl;	
	}
}

void PdbCapDriver::LoadPdb(const Cosmos::Token&, Cosmos::CapContext&)
{
	if(!m_selectedSlots.size())
		COSMOS_USER_THROW(Cosmos::RuntimeError, "There are no slots defined!", "" );

	if (getMyFactory().getVerbose()) 
			std::cout<<" Driver: "<<this <<", performing Load..."<<std::endl;	

	m_slotsloaded = false;
	m_pdb.loadPdb(m_selectedSlots);
}

void PdbCapDriver::getLoadPdbDone(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt)
{
	if(m_slotsloaded)
		bVal = m_slotsloaded;
	else if(m_selectedSlots.size()) {
		m_pdb.loadPdb(m_selectedSlots);
		bVal = false;
	}
	else
	{
		m_slotsloaded = m_pdb.isLoaded();
		bVal = m_slotsloaded;
	}

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::getLoadPdbDone() : " << bVal << std::endl;

	return;
}

void PdbCapDriver::SavePdb(const Cosmos::Token&, Cosmos::CapContext&)
{
	if (getMyFactory().getVerbose()) 
		std::cout<<" Driver: "<<this <<", performing Save..."<<std::endl;	

	m_pdb.savePdb();
}

void PdbCapDriver::getSavePdbDone(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt)
{
	bVal =  m_pdb.isSaved();

	if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::getSavePdbDone() : " << bVal << std::endl;

	return;
}

void PdbCapDriver::checkCalExpired(const Cosmos::Token&, Cosmos::CapContext&)
{
	if (getMyFactory().getVerbose()) 
		std::cout<<" Driver: "<<this <<", Checking Calibration Expired..."<<std::endl;	

	m_calExpired = m_pdb.checkCalExpired(m_selectedSlots);
}

void PdbCapDriver::getCalExpiredStatus(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt)
{
	bVal =  m_calExpired;

    if (getMyFactory().getVerbose())
		std::cout << "PdbCapDriver::getCalExpired() : " << bVal << std::endl;

	return;
}

// See comments in header file.
void PdbCapDriver::getSlot2SlotCalStatus(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt)
{
	bVal = m_pdb.checkSlot2SlotCalValid(m_selectedSlots);

	if (getMyFactory().getVerbose())
		std::cout << __PRETTY_FUNCTION__ << bVal << std::endl;

	return;
}

void PdbCapDriver::setSelectedSlots(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &arrIVal, int offs, int size, 
					  Cosmos::CapContext&, bool vflg) 
{
	if(!arrIVal.size()) {
		COSMOS_USER_THROW(Cosmos::RuntimeError, "There is not slot specified in slot list!", "" );
	}

	if(!m_slotsloaded) {
		COSMOS_USER_THROW(Cosmos::RuntimeError, "The per-slot PDB loading is in progress!", "" );
	}

	m_pdb.checkSlotInsall(arrIVal);

	m_selectedSlots = arrIVal;

	if (getMyFactory().getVerbose()) 
	{
		cout<<" Driver:"<<this<<", setting the following slots to be selected:"<< endl;
		for (int i(0);i < m_selectedSlots.size();i++)
			cout<<"	slot: "<< m_selectedSlots[i] << endl;
	}
}


