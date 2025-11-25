#include <unistd.h>
#include <assert.h>
#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>
#include <boost/algorithm/string.hpp>

// Define VERBOSE here, if necessary.  PersistentDB.h depends on this symbol.
//#define VERBOSE 1

#include "PersistentDB.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"

#include "UnisonDriver.h"

using namespace LTXC;
using namespace Cosmos;
using namespace std;

using namespace DCV::PDB;

//#define DUMP_TESTER_CONFIG

#define ONE_LINE_RESULT
#define SAVE_THREAD

#ifdef VERBOSE
#define DBG_PRN COSMOS_THREADTAGGER 
#else
#define DBG_PRN std::cerr
#endif

#ifdef VERBOSE
// setenv COSMOS_THREADTAGGER_DIRECTORY /tmp/tagger
#define COSMOS_THREADTAGGER Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())

class PdbLock : public Mutex::Lock
{
public:
	//! Takes ownership of the critical section.
	PdbLock(Mutex& Mutex, string function, int line, bool lockIt=true): Mutex::Lock(Mutex, lockIt) {
		DBG_PRN << " xxxxx Lock "<<  function << " line "<< line << endl;
	}

	//! Releases the lock.
	virtual ~PdbLock() {
		DBG_PRN << " _____ Unlock" << endl;
		unlock();
	}
};

#define MUTEX_LOCK  PdbLock lock(PersistentDb::getInstance()->m_mtxPdb, __FUNCTION__, __LINE__)

#else

#define MUTEX_LOCK  Mutex::Lock lock(PersistentDb::getInstance()->m_mtxPdb)

#endif //VERBOSE

namespace {

unsigned int getCageNumFromSlot(int slot)
{
  const int NumslotsPerCages = UTL_RESOURCE_MANAGER::instance()->GetSlotsPerCage();
  unsigned int cage=0;
  cage = slot/NumslotsPerCages; 
  return cage;
}

}

//======================================================================
//	ChannelResult
//======================================================================

ChannelResult::~ChannelResult()
{
	delete m_pass;
	delete m_fail;
}

ChannelResult::ChannelResult() :
	m_time(0), m_pass(NULL), m_fail(NULL)
{

}

ChannelResult::ChannelResult(const ChannelResult& src) :
	m_time(src.m_time)
{
	m_pass = src.m_pass ? new BitMask(*src.m_pass) : NULL; 
	m_fail = src.m_fail ? new BitMask(*src.m_fail) : NULL; 
}

ChannelResult& ChannelResult::operator=(const ChannelResult& src)
{
	if(this==&src) return *this;
	m_time = src.m_time;
	delete m_pass;
	m_pass = src.m_pass ? new BitMask(*src.m_pass) : NULL; 
	delete m_fail;
	m_fail = src.m_fail ? new BitMask(*src.m_fail) : NULL; 
	return *this;
}

// Remove the specified channels from both pass list and fail list.  For
// example, if channel 5 is present in passChnls, it will be removed from
// both m_pass and m_fail.  This prevents a channel from appearing in both
// pass and fail lists.
// removeChannnels returns the updated passChnls and failChnls, which should
// be empty at that time.
// The bool return value is true if this object's pass and fail pin lists are
// both empty at the end.
bool ChannelResult::removeChannnels(LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls)
{
#ifdef VERBOSE
	DBG_PRN << " 				{ ChannelResult::removeChannnels()" << endl;
	dump();
#endif

	BitMask tmpPass;
	BitMask tmpFail;

	if(m_pass) {
		tmpPass = *m_pass;
		*m_pass -= passChnls;
		*m_pass -= failChnls;
		if(m_pass->empty()){
			delete m_pass;
			m_pass = NULL;
		}
	}
	if(m_fail) {
		tmpFail = *m_fail;
		*m_fail -= passChnls;
		*m_fail -= failChnls;
		if(m_fail->empty()){
			delete m_fail;
			m_fail = NULL;
		}
	}

	passChnls -= tmpPass;
	passChnls -= tmpFail;
	failChnls -= tmpPass;
	failChnls -= tmpFail;
#ifdef VERBOSE
	dump();
	DBG_PRN << " 				} ChannelResult::removeChannnels()" << endl;
#endif

	return !m_pass && !m_fail;
}

// getResult returns the previously stored result for this ChannelResult
// instance.  It excludes any channels that have passed or failed, as passed
// in by the caller.
void ChannelResult::getResult(LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls) const 
{
	if(m_pass)
		passChnls+=*m_pass-(passChnls+failChnls);

	if(m_fail)
		failChnls+=*m_fail-(passChnls+failChnls);

#ifdef VERBOSE
	DBG_PRN << " 			ChannelResult::getResult()" << endl
			<< "				passChnls: " << passChnls << endl
			<< " 				failChnls: " << failChnls << endl;
#endif
}

void ChannelResult::collectChnls(LTXC::Cosmos::BitMask& passChnl, LTXC::Cosmos::BitMask& failChnl) const 
{
	if(m_pass)
		passChnl += *m_pass;
	if(m_fail)
		failChnl += *m_fail;
}

// Update the pass/fail results for a single task, slot, and time-stamp.
void ChannelResult::setResults(time_t time, BitMask& passChnls, BitMask& failChnls)
{
#ifdef VERBOSE
	DBG_PRN << " 				{ ChannelResult::setResults()" << endl
			<< "					time: " << time << endl
			<< "					passChnls: " << passChnls << endl
			<< " 					failChnls: " << failChnls << endl;
	dump();
#endif
	m_time  = time;

	// If any of the current pass channels have previously failed, remove them
	// from the previously failing list.  And likewise for the previously
	// passing list.
	if(m_fail) {
		*m_fail -= passChnls;
	}
	if(m_pass) {
		*m_pass -= failChnls;
	}

	if(passChnls.any())
	{
		// If there is no previously passing list, create one, and assign the new
		// list (passChnls) to it.  If there is an existing list, add the new
		// channels to the list, and remove the previously passing pins from
		// passChnls.  When this is complete, m_pass, will have the 'cumulative'
		// list of passing channels, and passChnls, will have only the passing
		// pins that were NOT previously on the passing list.
		if(m_pass)
		{
			BitMask tmpPass(*m_pass);
			*m_pass += passChnls;
			passChnls-=tmpPass;
		}
		else
			m_pass = new BitMask(passChnls);
	}

	if(failChnls.any())
	{
		// See comments above for m_pass.
		if(m_fail)
		{
			BitMask tmpFail(*m_fail);
			*m_fail += failChnls;
			failChnls-=tmpFail;
		}
		else
			m_fail = new BitMask(failChnls);
	}
#ifdef VERBOSE
	dump();
	DBG_PRN << " 				} ChannelResult::setResults()" << endl;
#endif
}

// addResults is similar in behavior to setResults, but does not alter the
// input arguments.  It simply updates the object's pass and fail channel
// lists.
void ChannelResult::addResults(const LTXC::Cosmos::BitMask* passChnls, const LTXC::Cosmos::BitMask* failChnls)
{
#ifdef VERBOSE
	DBG_PRN << " 				{ ChannelResult::addResults()" << endl;
	if(passChnls) 
		DBG_PRN << "	 		passChnls: " << *passChnls << endl;
	else 
		DBG_PRN << "	 		passChnls: #"  << endl;

	if(failChnls) 
		DBG_PRN << "	 		failChnls: " << *failChnls << endl;
	else 
		DBG_PRN << "	 		failChnls: #" << endl;
	dump();
#endif
	if(passChnls)
	{
		if(m_pass)
			*m_pass += *passChnls;
		else
			m_pass = new BitMask(*passChnls);
	}

	if(failChnls)
	{
		if(m_fail)
			*m_fail += *failChnls;
		else
			m_fail = new BitMask(*failChnls);
	}
#ifdef VERBOSE
	dump();
	DBG_PRN << " 				} ChannelResult::addResults()" << endl;
#endif
}


void ChannelResult::saveResults(fstream& filestr)
{
#ifdef VERBOSE
	DBG_PRN << " 				 ChannelResult::saveResults()" << endl;
	dump();
#endif

	struct tm tinfo;
	localtime_r(&m_time, &tinfo);
	char buf[80];
	strftime(buf, 80, "%Y%m%d_%H%M%S", &tinfo);

#ifdef ONE_LINE_RESULT
	filestr << "  <Result Time=\""<< buf << "\"";
	if(m_fail) 
		filestr << " Fail=\"" << *m_fail << "\"";
	if(m_pass) 
		filestr << " Pass=\"" << *m_pass << "\"";
	filestr  << "/>" << endl;
#else
	filestr << "  <Timestamp Time=\""<< buf << "\">" << endl;
	if(m_pass) 
		filestr << "   <Pass>" << *m_pass << "</Pass>" << endl;
    if(m_fail) 
		filestr << "   <Fail>" << *m_fail << "</Fail>" << endl;
	filestr << "  </Timestamp>" << endl;
#endif
}

void ChannelResult::dump()
{
#ifdef VERBOSE
	DBG_PRN << " 			ChannelResult :" << hex << this << dec << endl;
	DBG_PRN << "	 			m_time: " << m_time << endl;
	if(m_pass) 
		DBG_PRN << "	 			m_pass: " << *m_pass << endl;
	else 
		DBG_PRN << "	 			m_pass: #"  << endl;

	if(m_fail) 
		DBG_PRN << "	 			m_fail: " << *m_fail << endl;
	else 
		DBG_PRN << "	 			m_fail: #" << endl;

	if(m_pass && m_fail) 
	{
		BitMask commonChnls( *m_pass & *m_fail);
		if(commonChnls.any())
		{
			DBG_PRN << " ChannelResult::dump(): Error invalid pass & fail channels!" << endl
					<< "   pass & fail: " << commonChnls << endl;
			abort();
		}
	}
#endif
}
#ifdef ONE_LINE_RESULT
bool ChannelResult::processTimestamp(const LTXC::Cosmos::XmlParser::TagSection *secTag, string& time, string& pass, string& fail, std::string& err) 
{
	XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k=0;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
			if (secTag -> name() == "Time")
			{
				time = secTag -> contents().c_str();
#ifdef VERBOSE
				DBG_PRN << "		Time = " << time << endl;
#endif //VERBOSE
			}
			else if (!time.empty()) {
				if (secTag -> name() == "Pass" && pass.empty()){
					pass = secTag->contents().c_str();
#ifdef VERBOSE
					DBG_PRN << "				PASS channels "<<  pass << endl;
#endif //VERBOSE
				}
				else if (secTag -> name() == "Fail" && fail.empty()){
					fail = secTag->contents().c_str();
#ifdef VERBOSE
					DBG_PRN << "				FAIL channels "<<  fail << endl;
#endif //VERBOSE
				}
				else {
					err = "Unsupported section attrib name:\n   ";
					err += secTag -> name();
					return false;
				}
			}
			else
			{
				err = "Malformed XML file:\n   ";
				err += "Missing \'Time\' attribute.";
				return false;
			}
		}
		else
		{
			err = "Malformed XML file:\n   ";
		}
	}
	return true;
}

#else

bool ChannelResult::processTimestamp(const LTXC::Cosmos::XmlParser::TagSection *secTag, string& time, string& pass, string& fail, std::string& err) 
{
	XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k=0;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
			if (secTag -> name() == "Time")
			{
				time = secTag -> contents().c_str();
#ifdef VERBOSE
				DBG_PRN << "		Time = " << time << endl;
#endif //VERBOSE
			}
		} 
		else if (secTag -> sectionType() == Cosmos::XmlParser::Tag && !time.empty()) {
			if (secTag -> name() == "Pass" && pass.empty()){
				pass = secTag->contents().c_str();
#ifdef VERBOSE
				DBG_PRN << "				PASS channels "<<  pass << endl;
#endif //VERBOSE
			}
			else if (secTag -> name() == "Fail" && fail.empty()){
				fail = secTag->contents().c_str();
#ifdef VERBOSE
				DBG_PRN << "				FAIL channels "<<  fail << endl;
#endif //VERBOSE
			}
			else {
				cerr << "Unsupported section tag name"	<< endl;
				return false;
			}
		} 
		else
			cerr << "Malformed XML file" << std::endl;
	}
	return true;
}
#endif //ONE_LINE_RESULT


//======================================================================
//	TaskResult
//======================================================================

TaskResult::~TaskResult()
{
	m_resultList.clear();
}


void TaskResult::setChannels(time_t time, BitMask& passChnls, BitMask& failChnls)
{
	// A TaskResult instance may contain multiple ChannelResult instances, each
	// corresponding to a pass/fail list received at a different time.  If the
	// current (new) result has the same timestamp as a previous result, re-use
	// that ChannelResult instance.  If the time-stamps differ, push a new entry
	// onto the result list.
	ChannelResult* pChnlResult = 0; 
	if(m_resultList.size() && m_resultList.front().rsultTime()==time)  
		pChnlResult = &(*m_resultList.begin());
	else
	{
		m_resultList.push_front(ChannelResult());
		pChnlResult = &m_resultList.front();
	}

	// Add the current passing and failing channels to the "front" object of the
	// list.  In the case where rsultTime()==time, note that setResults
	// accumulates passes and fails; it does not "wipe out" the previous bit
	// masks.  It does properly account for pins that have moved from the pass
	// list to the fail list, and vice-versa.
	pChnlResult->setResults(time,passChnls,failChnls);

	if(passChnls.empty() && failChnls.empty())
		return;

#ifdef VERBOSE
	DBG_PRN << " 		TaskResult::setChannels()" << endl
			<< "			passChnls: " << passChnls << endl
			<< "			failChnls: " << failChnls << endl;
#endif

	// Remove any current channels (either passing or failing) from older
	// ChannelResult elements in the list.  Skip the front of list element (i.e.
	// the most recent).
	ChannelResultList::iterator itr = m_resultList.begin();
    ChannelResultList::iterator temp_itr;
	for( ++itr; itr !=  m_resultList.end(); )
	{
		if(itr->removeChannnels(passChnls, failChnls))
		{
			// Note:  using std::list::clear() works fine.  If you want to use
			// std::list::erase(), note there is a bug (the developers would
			// probably prefer to call it a subtlety) in that you must increment the
			// iterator first (with i++) and then remove the previous element (e.g.,
			// by using the value returned from i++).  For more info, see 
			// https://stackoverflow.com/questions/596162/can-you-remove-elements-from-a-stdlist-while-iterating-through-it

			temp_itr = itr; 
			++itr;
			// remove ChannelResult if it is empty
			m_resultList.erase(temp_itr);
		}
		else
			++itr;

		if(passChnls.empty() && failChnls.empty())
			return;
	}
}

void TaskResult::clearChannels()
{
	// A TaskResult instance may contain multiple ChannelResult instances,
	// each corresponding to a pass/fail list received at a different time.
	// clearChannels will delete them all.

#ifdef VERBOSE
	DBG_PRN << __PRETTY_FUNCTION__ << " clearing one m_resultList" << endl;
#endif
	m_resultList.clear();
}


void TaskResult::getChannels(time_t time, time_t& lastRun, BitMask& passChnls, BitMask& failChnls)
{
	ChannelResultList::iterator itr = m_resultList.begin();

	time_t lTime = m_resultList.begin()->rsultTime();
	if (time <= lTime && lastRun==0)
		lastRun = lTime;
	
	for(; itr !=  m_resultList.end() && time <= itr->rsultTime() && itr->rsultTime() <= lastRun; ++itr)
	{
#ifdef VERBOSE
	DBG_PRN << " 		TaskResult::getChannels()" << endl
			<< "			time: " << time << endl
			<< "			lastRun: " << lastRun << endl;
#endif
		itr->getResult(passChnls, failChnls);
	}
}

void TaskResult::mergeChannels(TaskResult& saveTaskResul)
{
#ifdef VERBOSE
	DBG_PRN << " 		TaskResult::mergeChannels()" << endl;
#endif //VERBOSE

	BitMask passChnl;
	BitMask failChnl;

	// collect all tested channels
	ChannelResultList::iterator itr;
	for(itr=m_resultList.begin(); itr != m_resultList.end(); itr++)
		itr->collectChnls(passChnl, failChnl);

	// remove all oblsolete results from saved list and 
	// keep only that for which there are no new results

	ChannelResultList::iterator temp_itr;
    for(itr=saveTaskResul.m_resultList.begin(); itr != saveTaskResul.m_resultList.end(); ) {
		if(!itr->removeChannnels(passChnl, failChnl)) {
			if(m_resultList.size() && m_resultList.back().rsultTime()==(*itr).rsultTime()) 
				m_resultList.back().addResults((*itr).passChannels(), (*itr).failChannels()); 
			else
				m_resultList.push_back(*itr);
		}
		temp_itr = itr; 
		++itr;
		saveTaskResul.m_resultList.erase(temp_itr);
#ifdef VERBOSE
		m_resultList.back().dump();
#endif
	}
}

bool TaskResult::addResult(const std::string& strTime, BitMask& passChnls, BitMask& failChnls, std::string& err)
{
#ifdef VERBOSE
	DBG_PRN << " 		TaskResult::addResult()" << endl
			<< "			strTime: " << strTime << endl
			<< "			passChnls: " << passChnls << endl
			<< "			failChnls: " << failChnls << endl;
#endif //VERBOSE

	if(strTime.size()!=15) {
		err = "Invalid time stamp:\n   ";
		err += strTime;
		return false;
	}

	static struct tm time_str;
	static bool firstTime = true;
	if (firstTime) {
		memset(&time_str, 0, sizeof(struct tm));
		firstTime = false;
	}
	int value = 0;
	errno = 0;

	value = strtol(strTime.substr(0,4).c_str(), NULL, 10);
	if(value || !errno){
		time_str.tm_year = value - 1900;
		value = strtol(strTime.substr(4,2).c_str(), NULL, 10);
		if(value || !errno){
			time_str.tm_mon = value - 1;
			value = strtol(strTime.substr(6,2).c_str(), NULL, 10);
			if(value || !errno){
				time_str.tm_mday = value;
				value = strtol(strTime.substr(9,2).c_str(), NULL, 10);
				if(value || !errno){
					time_str.tm_hour = value;
					value = strtol(strTime.substr(11,2).c_str(), NULL, 10);
					if(value || !errno){
						time_str.tm_min = value;
						value = strtol(strTime.substr(13,2).c_str(), NULL, 10);
						if(value || !errno)
							time_str.tm_sec = value;
					}
				}
			}
		}
	}

	if(!value && errno)
	{
		err = "Invalid time stamp:\n   ";
		err += strTime;
		return false;
	}

	time_str.tm_isdst = -1;

	time_t time = mktime(&time_str);
	if(time == (time_t)-1) {
		err = "The time since the Epoch cannot be represented:\n   ";
		err += strTime;
		return false;
	}

	m_resultList.push_front(ChannelResult());

	m_resultList.front().setResults(time,passChnls,failChnls);
	return true;
}

void TaskResult::saveTaskResult(fstream& filestr)
{
	for(ChannelResultList::reverse_iterator itr = m_resultList.rbegin(); itr !=  m_resultList.rend(); ++itr)
		itr->saveResults(filestr);
}

void TaskResult::dump()
{
#ifdef VERBOSE
	DBG_PRN << " 		TaskResult:"<< hex<< this<< dec << endl;
	for(ChannelResultList::iterator itr = m_resultList.begin(); itr !=  m_resultList.end(); ++itr)
		itr->dump();
#endif
}

//======================================================================
//	SlotResult
//======================================================================

SlotResult::SlotResult(int slot, const std::string& partNumber, const std::string& serialNumber) :
	m_slot(slot),
	m_partNumber(partNumber),
	m_serialNumber(serialNumber),
	m_active(new TaskResultMap), 
	m_merge(NULL),
	m_save(NULL),
	m_eLoadState(LS_NOT_LOADED),
	m_eSaveState(SS_NOT_MODIFIED)
{
}


SlotResult::~SlotResult()
{
	for (TaskResultMap::iterator itr = m_active->begin(); itr != m_active->end(); itr++)
		delete itr->second;
	m_active->clear();
	delete m_active;

	if (m_merge)
	{
		for (TaskResultMap::iterator itr = m_merge->begin(); itr != m_merge->end(); itr++)
			delete itr->second;
		m_merge->clear();
		delete m_merge;
	}

	delete m_save;
}

void SlotResult::setSlotResults(int taskInd, time_t time, 
								const std::string& passChannels, const std::string& failChannels)
{
	BitMask passChnls, failChnls;

	chkPassFailChnlValidity(m_slot, PersistentDb::getInstance()->taskName(taskInd), passChannels, failChannels, false, passChnls, failChnls);

	TaskResult* pTaskResul=0; 

	TaskResultMap::iterator itrTask = m_active->find(taskInd);
	if(itrTask == m_active->end())
	{
#ifdef VERBOSE
		DBG_PRN << __func__ << " Creating new entry in m_active for taskInd " << taskInd << endl;
#endif
		pTaskResul = new TaskResult;
		(*m_active)[taskInd]=pTaskResul;
	}
	else
		pTaskResul = itrTask->second;

	pTaskResul->setChannels(time, passChnls, failChnls);

	// set the slot save state to SS_MODIFIED 
	// if it is in SS_NOT_MODIFIED state only
	if (getSaveState() == SS_NOT_MODIFIED)
		setSaveState(SS_MODIFIED);
}

void SlotResult::clearSlotResults(int taskInd)
{
#ifdef VERBOSE
	DBG_PRN << " { " << __func__ << " taskInd =	"<< taskInd << endl;
#endif
	BitMask passChnls, failChnls;

	TaskResult* pTaskResult=0; 

#ifdef VERBOSE
	if (m_active) {
		DBG_PRN << "TaskResultMap active for slot " << m_slot << endl;
		TaskResultMap::iterator itrTask = m_active->begin();
		for ( ; itrTask != m_active->end(); ++itrTask)
			DBG_PRN << itrTask->first << "  " << itrTask->second << endl; 
	}
	if (m_merge) {
		DBG_PRN << "TaskResultMap merge for slot " << m_slot << endl;
		TaskResultMap::iterator itrTask = m_merge->begin();
		for ( ; itrTask != m_merge->end(); ++itrTask)
			DBG_PRN << itrTask->first << "  " << itrTask->second << endl; 
	}
	if (m_save) {
		DBG_PRN << "TaskResultMap save for slot " << m_slot << endl;
		TaskResultMap::iterator itrTask = m_save->begin();
		for ( ; itrTask != m_save->end(); ++itrTask)
			DBG_PRN << itrTask->first << "  " << itrTask->second << endl; 
	}
#endif

	// First look in the m_active TaskResultMap, then in m_merge, as is done in
	// getSlotChannels.
	if ((m_active) && (m_active->find(taskInd) != m_active->end()))
	{	
		pTaskResult = (*m_active)[taskInd];
		pTaskResult->clearChannels();
#ifdef VERBOSE
		DBG_PRN << "m_active size before erase = " << m_active->size() << endl;
#endif
		m_active->erase(taskInd);
#ifdef VERBOSE
		DBG_PRN << "m_active size after  erase = " << m_active->size() << endl;
#endif
		delete pTaskResult;
		pTaskResult = 0;
	}
	if ((m_merge) && (m_merge->find(taskInd) != m_merge->end()))
	{
		pTaskResult = (*m_merge)[taskInd];
		pTaskResult->clearChannels();
#ifdef VERBOSE
		DBG_PRN << "m_merge size before erase = " << m_merge->size() << endl;
#endif
		m_merge->erase(taskInd);
#ifdef VERBOSE
		DBG_PRN << "m_merge size after  erase = " << m_merge->size() << endl;
#endif
		delete pTaskResult;
		pTaskResult = 0;
	}

	// set the slot save state to SS_MODIFIED 
	// if it is in SS_NOT_MODIFIED state only
	if (getSaveState() == SS_NOT_MODIFIED)
		setSaveState(SS_MODIFIED);
#ifdef VERBOSE
	DBG_PRN << " } " << __func__ << endl;
#endif
}


bool SlotResult::getSlotChannels(int taskInd, time_t time,  
								 time_t& lastRun, BitMask& passChnls, BitMask& failChnls)
{
	TaskResult* pTaskResul=0; 
    bool ret = false; 

	if(m_active->find(taskInd)!=m_active->end())
	{	
		pTaskResul = (*m_active)[taskInd];
		pTaskResul->getChannels(time,lastRun,passChnls,failChnls);
        ret = true;
	}
	if(m_merge && m_merge->find(taskInd)!=m_merge->end())
	{
		pTaskResul = (*m_merge)[taskInd];
		pTaskResul->getChannels(time,lastRun,passChnls,failChnls);
        ret = true;
    }
    return ret;
}

void SlotResult::saveSlotResult()
{
#ifdef VERBOSE
	DBG_PRN << " 	{ SlotResult::saveSlotResult() slot = "<< m_slot << endl;
#endif //VERBOSE
	{
		MUTEX_LOCK;

		m_save = m_merge;

		m_merge = m_active;

		m_active = new TaskResultMap;

		if(m_save)
			mergeFile();

		m_save = m_merge;

		// The merge is finished
		// and the whole saving will be finshed after saving into file.
		// The new data will be set into new m_active 
		setSaveState(SS_NOT_MODIFIED);
	}

	saveFile();

	MUTEX_LOCK;
	m_save = NULL;

#ifdef VERBOSE
	DBG_PRN << " 	} SlotResult::saveSlotResult() slot = "<< m_slot << endl;
#endif //VERBOSE
}

void SlotResult::mergeFile()
{
#ifdef VERBOSE
		DBG_PRN << " 	{ SlotResult::mergeFile()"<< endl;
#endif //VERBOSE

	TaskResultMap::iterator itr;
	TaskResultMap::iterator temp_itr;
	for(itr=m_save->begin(); itr != m_save->end();) {
		temp_itr = itr; 
		TaskResultMap::iterator itrMerge = m_merge->find(itr->first);
		if(itrMerge == m_merge->end())
		{
			(*m_merge)[itr->first]=itr->second;
		}
		else
		{
			itrMerge->second->mergeChannels(*itr->second);
			delete temp_itr->second;
		}
		++itr;
		m_save->erase(temp_itr);
	}
	delete m_save;

#ifdef VERBOSE
		DBG_PRN << " 	} SlotResult::mergeFile()"<< endl;
#endif //VERBOSE

}

string SlotResult::slotFileName()
{
	if(m_slot== -1)
		return "non_slot.xml";
	
	int module;
	char fbuf [64]={0};
	// translate absolute tbslot# to module relative slot# and discard module# if D10 tester only
  int slot((!Core::TesterBusIf().getSystemConfiguratorName().compare("DMD")) ? Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(m_slot, module) : m_slot);
	sprintf(fbuf, "slot%03d_%s_%s.xml", slot, m_partNumber.c_str(), m_serialNumber.c_str());
	return fbuf;
}

void SlotResult::saveFile()
{
	string fname(PersistentDb::getInstance()->getPdbPath() + slotFileName());

	fstream filestr;

	mode_t mask = umask(0);
	filestr.open (fname.c_str(), ios::out|ios::trunc);
	umask(mask);
	if(filestr.fail ( ) )
	{
		stringstream msg;
		msg << "PDB Error: Error opening file:\n";
		msg << fname;
		UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
				msg.str().c_str(),
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// The error checking for chmod is missing here 
	// since it is for changing permissions of an existing file owned by the current user.
	// If its permission are not 666, the call to chmod  will fix that.
	// If the file is owned by another user, chmod will fail silently.  
	// We don't want to display an error message, 
	// because there is nothing further that can be done in this situation.
	chmod(fname.c_str(), 0666);

#ifdef	VERBOSE
	DBG_PRN << " 	{ SlotResult::saveFile() " << fname << endl;
#endif	//VERBOSE

	filestr << "<?xml version=\"1.0\"?>" << endl;
	filestr << "<Board>" << endl;

	TaskResultMap::iterator itr;
	for(itr=m_save->begin(); itr != m_save->end(); itr++) 
	{
		const std::string* taskName=0;
		int iCalint = 0;
		bool bSlot2SlotCal = false;
		{
			MUTEX_LOCK;
			taskName =  &(PersistentDb::getInstance()->taskName(itr->first)); 
			iCalint = PersistentDb::getInstance()->getTaskCalInt(itr->first); 
			bSlot2SlotCal = PersistentDb::getInstance()->getSlot2SlotFlag(itr->first); 
#ifdef	VERBOSE
			DBG_PRN << " 	  SlotResult::saveFile() TaskName = " << *taskName << endl;
#endif	//VERBOSE
		}
		filestr << " <Task Name=\"" << *taskName << "\"";

		if (iCalint) {
			// if cal interval is present, then also record the software
			// release name.
			filestr << " CalInt=\"" << iCalint << "\"";
			filestr << " Release=\"" << UTL_UNISON_RELEASE << "\"";
		}
		if (bSlot2SlotCal) {
			// Display the Slot2SlotCal attribute only if it is true.  False is
			// implied by absence of the attribute.
			filestr << " Slot2SlotCal=\"true\"";
		}

        filestr << ">" << endl;
		itr->second->saveTaskResult(filestr);
		filestr << " </Task>" << endl;
	}

	filestr << "</Board>" << endl;
	filestr.close();
#ifdef	VERBOSE
	DBG_PRN << " 	} SlotResult::saveFile() " << fname << endl;
#endif	//VERBOSE

}

// See comments in header file.
void SlotResult::processTaskList(const XmlParser::TagList &tagList) 
{
	unsigned int k=0;
	for (k = 0;k < tagList.size();k++) {
		XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == XmlParser::Tag) {
			if (secTag -> name() == "Task")
			{
				processTask(secTag);
			}
			else
			{
				stringstream msg;
				msg << "PDB Error: Unsupported section tag name in file ";
				msg << slotFileName();
				msg << ": \n   ";
				msg << secTag->name();

				UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
						msg.str().c_str(),
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
			}
		}
	}
}

int SlotResult::loadSlotResult()
{
#ifdef VERBOSE
	DBG_PRN << " 	{ SlotResult::loadSlotResult() slot = "<< m_slot << endl;
#endif //VERBOSE

	typedef std::vector<std::string> StringList;

	string fname(PersistentDb::getInstance()->getPdbPath() + slotFileName());

	CpuTickTime startTime;
	XmlParser pdbParser;
	StringList openErrs;
	StringList emptyFiles;
	typedef std::map<XmlParser::ParseErr::ErrType,StringList> ParseErrMap;
	std::map<XmlParser::ParseErr::ErrType,std::string> parseErrNames;
	ParseErrMap parseErrs;
	int parseErrCount(0);

	errno = 0;
	XmlParser::FullFileBuffer parseFile(fname.c_str());
	if (!parseFile) {
		openErrs.push_back(fname);
#ifdef VERBOSE
		char strerr[1024];
#ifdef _GNU_SOURCE
		char *errCode = strerror_r(errno, strerr, sizeof(strerr));
		DBG_PRN << "	**** PDB parser:: Cannot open file: "<<fname<< endl
				<<"         "<<parseFile.errString()<< endl
				<< "	    errno = "<< errno <<  " strerror = " << errCode << endl;
#else
		strerror_r(errno, strerr, sizeof(strerr));
		DBG_PRN << "	**** PDB parser:: Cannot open file: "<<fname<< endl
				<<"         "<<parseFile.errString()<< endl
				<< "	    errno = "<< errno <<  " strerror = " << strerr << endl;
#endif
#endif //VERBOSE
        return errno;
	}

	Cosmos::CpuTickTime execTime;
	XmlParser::TagSectionPtr treeRoot(pdbParser.parseFile(parseFile, false, true));
	Cosmos::CpuTickTime endTime;

	if (!treeRoot.valid()) {
		stringstream msg;
		msg << "PDB Error: Empty file / non-xml file:\n   ";
		msg << fname;
		UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
				msg.str().c_str(),
				NO_SITES, UTL_VOID, __FILE__, __LINE__);


		const XmlParser::ParseErrList &errList(pdbParser.getErrors());
		if (!errList.empty()) {
			std::cout<<"Error:*****************************************"<<std::endl;

			XmlParser::ParseErr::ErrType maxErrType(XmlParser::ParseErr::Unknown);
			for (unsigned int i = 0; i < errList.size(); ++i) {
				std::cout<<"  "<<*errList[i]<<std::endl;            
				XmlParser::ParseErr::ErrType etype(errList[i]->errType());
				parseErrNames[etype] = errList[i]->errTypeName();
				if (etype > maxErrType)	maxErrType = etype;
			}
			parseErrs[maxErrType].push_back(fname);
			parseErrCount++;
			return -2;
		}
		return -1;
	}

//  std::cout<<"---------------------------------------"<<std::endl;
//  treeRoot->displayInfo(std::cout, true, "  ");
// 
	{
		MUTEX_LOCK;
		m_merge = new TaskResultMap;
#ifdef VERBOSE
	DBG_PRN << " 	  SlotResult::loadSlotResult() : m_merge = new TaskResultMap"<< endl;
#endif //VERBOSE
	}

#ifdef VERBOSE
	DBG_PRN << " 	 SlotResult::loadSlotResult() : " << fname << endl;
#endif //VERBOSE

	processTaskList(treeRoot->tagList());

	{
		MUTEX_LOCK;
		setLoadState(LS_LOADED);
	}

#ifdef VERBOSE
	DBG_PRN << " 	} SlotResult::loadSlotResult() : " << fname << endl;
#endif //VERBOSE
	return 0;
}

// See comments in header file.
void SlotResult::processTask(XmlParser::TagSection *secTag) 
{
#ifdef VERBOSE
	DBG_PRN << " 	{ SlotResult::processTask()" << endl;
#endif //VERBOSE

	XmlParser::TagList tagList(secTag -> tagList());
	std::string taskName;
	TaskResult *pTaskResult=NULL; 
	int iTask = -1;
	int iCalInt = 0;
	bool bSlot2SlotCal = false;
	std::string releaseName;
	unsigned int k=0;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) 
        {
			string attrName = secTag -> name().c_str();

            if (attrName == "Name")
			{
				taskName = secTag -> contents().c_str();
				MUTEX_LOCK;
#ifdef VERBOSE
				DBG_PRN << "            SlotResult::processTask() TaskName = " << taskName << endl;
#endif //VERBOSE

				iTask = PersistentDb::getInstance()->setTaskPdbIndex(taskName);
            } 
            else if (!taskName.empty() && attrName == "CalInt")
            {
                iCalInt = std::stoi(secTag->contents().c_str());

                MUTEX_LOCK;
#ifdef VERBOSE
                DBG_PRN << "            SlotResult::processTask() CalInt = " << iCalInt << endl;
#endif //VERBOSE
                if (iTask != -1) 
                    PersistentDb::getInstance()->setTaskCalInt(iTask, iCalInt);
            }
            else if (!taskName.empty() && attrName == "Release")
            {
                releaseName = secTag->contents().c_str();
                MUTEX_LOCK;
#ifdef VERBOSE
                DBG_PRN << "            SlotResult::processTask() releaseName = " << releaseName << endl;
#endif //VERBOSE
                if (iTask != -1) 
                    PersistentDb::getInstance()->setTaskReleaseName(iTask, releaseName);
            }
            else if (!taskName.empty() && attrName == "Slot2SlotCal")
            {
                if (boost::iequals(secTag->contents().c_str(), "true"))
                    bSlot2SlotCal = true;
                else
                    bSlot2SlotCal = false;
                MUTEX_LOCK;
#ifdef VERBOSE
                DBG_PRN << "            SlotResult::processTask() Slot2SlotCal = " << (bSlot2SlotCal ? "true" : "false") << endl;
#endif //VERBOSE
                if (iTask != -1) 
                    PersistentDb::getInstance()->setSlot2SlotFlag(iTask, bSlot2SlotCal);
            }
		} else if (secTag -> sectionType() == Cosmos::XmlParser::Tag && iTask!=-1) {
#ifdef ONE_LINE_RESULT
			if (secTag -> name() == "Result") 
#else // ONE_LINE_RESULT
			if (secTag -> name() == "Timestamp") 
#endif //ONE_LINE_RESULT
				{
				string time, pass, fail, err;
				if(ChannelResult::processTimestamp(secTag, time, pass, fail, err))
				{
					BitMask passChnls, failChnls;

					chkPassFailChnlValidity(m_slot, taskName, pass, fail, true, passChnls, failChnls);

					{	
						MUTEX_LOCK;

						if(!pTaskResult) {
							pTaskResult = new TaskResult;
							(*m_merge)[iTask]=pTaskResult;
						}
	
						string err;
						if(!pTaskResult->addResult(time,passChnls,failChnls, err))
						{
							delete pTaskResult;
							m_merge->erase(iTask);
							pTaskResult = NULL;
	
							stringstream msg;
							msg << "PDB Error: " << err;
							msg << "\n File: " << slotFileName();
							UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
									msg.str().c_str(),
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
						}
					}
				}
				else
				{
					stringstream msg;
					msg << "PDB Error: " << err;
					msg << "\n File: " << slotFileName();
					UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
							msg.str().c_str(),
							NO_SITES, UTL_VOID, __FILE__, __LINE__);
				}
			} 
			else
			{
				stringstream msg;
				msg << "PDB Error: Unsupported section tag name:\n   ";
				msg << secTag->name();
				msg << "\n File: " << slotFileName();
				UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
						msg.str().c_str(),
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
			}
		} else {
			stringstream msg;
			msg << "PDB Error: Malformed Task section:\n   ";
			msg << secTag->name();
			msg << "\n File: " << slotFileName();
			UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
					msg.str().c_str(),
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}
	}  // for k
#ifdef VERBOSE
	DBG_PRN << " 	} SlotResult::processTask()" << endl;
#endif //VERBOSE
}

void SlotResult::chkPassFailChnlValidity(int slot, 
										 const std::string& taskName, 
										 const std::string& passChannels, 
										 const std::string& failChannels, 
										 bool bXml,
										 LTXC::Cosmos::BitMask& passChnls,
										 LTXC::Cosmos::BitMask& failChnls)
{
	const char* msgTitle = "Invalid pass/fail channel list in PDB:";
	stringstream msg;

	if(!passChannels.empty())
		passChnls = passChannels;

	if(!failChannels.empty())
		failChnls = failChannels;

	if(passChnls.empty() && failChannels.empty())
	{
		msg << msgTitle;
		msg << "\nPass and fail channel lists are empty";
		if(bXml) {
			msg << " while reading from XML file";
        }
        else {
			msg << " while datalogging";
        }
		msg << ":";
		msg << "\n   slot: " << slot;
		msg << "\n   task: " << taskName;

		UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
				msg.str().c_str(),
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	BitMask commonChnls( passChnls & failChnls);
	if(commonChnls.any()) {
		msg << msgTitle;
		msg << "\nSome channels are in pass and in fail channel lists";
		if(bXml) {
			msg << " while reading from XML file";
        }
        else {
			msg << " while datalogging";
        }
		msg << ", they will be removed from pass channel list:";
		msg << "\n   slot: " << slot;
		msg << "\n   task: " << taskName;
		msg << "\n   pass: " << passChannels;
		msg << "\n   fail: " << failChannels;
		msg << "\n   pass & fail: " << commonChnls;

		UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
				msg.str().c_str(),
				NO_SITES, UTL_VOID, __FILE__, __LINE__);

#ifdef DEBUG
        if (getenv("LTXC_DEBUG_PDB") != 0) {
            int wait_for_debugger = 1;
            while (wait_for_debugger) {
                std::cout <<
                "Waiting for you to attach a debugger to utlrt pid="
				<< getpid() << " File "
                << __FILE__ << " line " << __LINE__ << std::endl ;
                sleep(5);
            }
        }
#endif /* DEBUG */

		passChnls -= failChnls ;
	}
}

#ifdef VERBOSE
void SlotResult::setLoadState(ELoadState eLoadState) 
{
	static const char* LoadStateNames[] = 
	{
		"LS_NOT_LOADED",
		"LS_LOAD",
		"LS_LOADING",
		"LS_LOADED"
	};

	m_eLoadState = eLoadState;
	DBG_PRN << " SlotResult::setLoadState: slot "<< slotNumber() << " m_eLoadState = " << LoadStateNames[m_eLoadState] << endl;
}

void SlotResult::setSaveState(ESaveState eSaveState) 
{
	static const char* SaveStateNames[] = 
	{
		"SS_NOT_MODIFIED",
		"SS_MODIFIED",
		"SS_SAVE",
		"SS_SAVING"
	};

	m_eSaveState = eSaveState;
	DBG_PRN << " 	SlotResult::setSaveState: slot "<< slotNumber() << " m_eSaveState = " << SaveStateNames[m_eSaveState] << endl;
}
#endif

//======================================================================
//	PersistentDb
//======================================================================

PersistentDb *PersistentDb::m_pPersistentDb = NULL;

PersistentDb* PersistentDb::getInstance()
{
	//DBG_PRN << "	PersistentDb::getInstance()" << std::endl;

    if (m_pPersistentDb == NULL)
	{
		m_pPersistentDb = new PersistentDb;
	}
    return m_pPersistentDb;
}

PersistentDb::PersistentDb():
	m_saveThread(saveResults, "PDB_Sync_Save_Thread"),
	m_SyncSaveDone(true)
{
	// check for db slot board to tester slot board on reading file time
	// mark it to remove if mot match
//  string partNumber;
//  string serialNumber;

	//if(pSlotResul->isMatch(partNumber, serialNumber))

#ifdef VERBOSE
	DBG_PRN << " PersistentDb::PersistentDb()" << endl;
#endif //VERBOSE
};

PersistentDb::~PersistentDb()
{
#ifdef VERBOSE
	DBG_PRN << " PersistentDb::~PersistentDb()" << std::endl;
#endif //VERBOSE
	MUTEX_LOCK;

	for (PdbThreadList::iterator itr = m_savePdbThreads.begin(); itr != m_savePdbThreads.end();itr++)
		delete *itr;
	m_savePdbThreads.clear();

	for (PdbThreadList::iterator itr = m_loadPdbThreads.begin(); itr != m_loadPdbThreads.end();itr++)
		delete *itr;
	m_loadPdbThreads.clear();

	for(SlotsResult::iterator itr=m_slotsResult.begin(); itr != m_slotsResult.end(); itr++) 
		delete itr->second;
	m_slotsResult.clear();
}

#ifdef SAVE_THREAD
#define SLEEP_TIME 600 // in sec 
#else //SAVE_THREAD
#define SLEEP_TIME 1 // in sec 
#endif //SAVE_THREAD
void* PersistentDb::saveResults(void* unused)
{
#ifdef SAVE_THREAD
	for(;;)
#endif //SAVE_THREAD
	{
		threadSleep(SLEEP_TIME);
#ifdef VERBOSE
		DBG_PRN << " *****  Save Time  *****" << endl;
#endif //VERBOSE

		m_pPersistentDb->getModifiedSlots(m_pPersistentDb->m_saveThread.replacedBoards());
		{
			MUTEX_LOCK;
			m_pPersistentDb->m_SyncSaveDone = false;
		}
		updatePdb(&m_pPersistentDb->m_saveThread);
		{
			MUTEX_LOCK;
			m_pPersistentDb->m_SyncSaveDone = true;
		}
	}
	return NULL;

}

int PersistentDb::threadSleep (time_t sleepTime)
{
	struct timespec tv;
	tv.tv_sec = sleepTime;
	tv.tv_nsec = 0;

	for(;;){
//      Sleep for the time specified in tv. If interrupted by a
//      signal, place the remaining time left to sleep back into tv.
		int rval = nanosleep (&tv, &tv);
		if (rval == 0)
//          Completed the entire sleep time; all done.
			return 0;
		else if (errno == EINTR)
//          Interrupted by a signal. Try again.
			continue;
		else 
		{
//      	Some other error; bail out.
			char errBuf[256];
			fprintf(stderr, "Error on nanosleep(): errno = %d. %s\n", errno, strerror_r(errno, errBuf, sizeof(errBuf)));
			exit(errno);
			return rval;
		}
	}
	return 0;
}

// See comments in header file.
void PersistentDb::setSlotTaskResult(const std::string& taskName, int calInt, bool slotCal, int slot, time_t time,
					   const std::string& passChannels, const std::string& failChannels)
{
#ifdef VERBOSE
	DBG_PRN << " { PersistentDb::setSlotTaskResult() slot "<< slot << " task "<< taskName << endl;
#endif //VERBOSE
	SlotResult* pSlotResul=0;
	MUTEX_LOCK;

	int taskInd = setTaskPdbIndex(taskName); 

	if (calInt)
		setTaskCalInt(taskInd, calInt); 
	setSlot2SlotFlag(taskInd, slotCal); 

	SlotsResult::iterator itrSlot = m_slotsResult.find(slot);
	if(itrSlot == m_slotsResult.end())
	{
		string partNo;
		string serialNo;

		Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
		Cosmos::BitMask instrSlots = iTbl.getAllSlots();
		Cosmos::BitMask::iterator slt(instrSlots.begin());
		for (; !slt.atEnd(); ++slt) {
			if (slot == *slt) {
				Core::Instrument *instr(iTbl.getInstrument(*slt));
				if (instr) {
					Core::InstrumentId const &iId(instr->getId());
					partNo = iId.partNum();
					serialNo = iId.serialNum();
					break;
				}
				else
				{
					char err[64];
					sprintf(err,"The slot %d has no board.", slot);
					COSMOS_USER_THROW(RuntimeError, ("PersistentDb::setTaskResult(): "),err); 
				}
			}
		}

		if (slt.atEnd()) {
			char err[64];
			sprintf(err,"The slot %d not found.", slot);
			COSMOS_USER_THROW(RuntimeError, ("PersistentDb::setTaskResult(): "),err); 
		}

		pSlotResul = new SlotResult(slot, partNo, serialNo);
		m_slotsResult[slot]=pSlotResul;
	}
	else
		pSlotResul = itrSlot->second;

	pSlotResul->setSlotResults(taskInd, time, passChannels, failChannels);
#ifdef VERBOSE
	DBG_PRN << " } PersistentDb::setSlotTaskResult() slot "<< slot << " task "<< taskName << endl;
#endif //VERBOSE
}

// See comments in header file.
void PersistentDb::clearSlotTaskResult(const std::string& taskName, int slot)
{
#ifdef VERBOSE
	DBG_PRN << " { " << __func__  << " slot "<< slot << " task "<< taskName << endl;
#endif //VERBOSE
	SlotResult* pSlotResult = 0;
	MUTEX_LOCK;

	int taskInd = setTaskPdbIndex(taskName);
	SlotsResult::iterator itrSlot = m_slotsResult.find(slot);
	if (itrSlot == m_slotsResult.end()) {
		// No existing SlotResult instance was found.  This is not considered
		// an error for clearSlotTaskResult.  Do nothing.
#ifdef VERBOSE
	DBG_PRN << __func__  << " No SlotResult instance found " << endl;
#endif //VERBOSE
		return;
	}
	else
		pSlotResult = itrSlot->second;

	pSlotResult->clearSlotResults(taskInd);

#ifdef VERBOSE
	DBG_PRN << " } " << __func__ << " slot " << slot << " task "<< taskName << endl;
#endif //VERBOSE
}



bool PersistentDb::getSlotTaskResult(const std::string& taskName, int slot, time_t time,
										time_t& lastRun, BitMask& passChnls, BitMask& failChnls)
{
#ifdef VERBOSE
	DBG_PRN << " { PersistentDb::getSlotTaskResult() slot "<< slot << " task "<< taskName << " time " << time << endl;
#endif //VERBOSE
	MUTEX_LOCK;

	int taskInd =  getTaskPdbIndex(taskName);
	if(taskInd == -1)
		return false;

	SlotsResult::iterator itrSlot = m_slotsResult.find(slot);
	if(itrSlot == m_slotsResult.end())
		return false;

	SlotResult* pSlotResul = itrSlot->second;

	pSlotResul->getSlotChannels(taskInd, time, lastRun, passChnls, failChnls);

#ifdef VERBOSE
	DBG_PRN << " } PersistentDb::getSlotTaskResult() slot "<< slot << " task "<< taskName << " time " << time  << endl;
#endif //VERBOSE
	return true;
}

void PersistentDb::initializePdb()
{
	setPdbPath();

	SlotResult* pSlotResult = new SlotResult(-1, "", "");
	m_slotsResult[-1] = pSlotResult;


	Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	Cosmos::BitMask instrSlots = iTbl.getAllSlots();
#ifdef DUMP_TESTER_CONFIG
	cout << "===== Tester configuration =====" << endl;
#endif //DUMP_TESTER_CONFIG

	for (Cosmos::BitMask::iterator slot(instrSlots.begin()); !slot.atEnd(); ++slot) {
#ifdef DUMP_TESTER_CONFIG
		cout << "      Slot: " << *slot << endl;
#endif //DUMP_TESTER_CONFIG
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		if (instr) {
			  Core::InstrumentId const &iId(instr->getId());
#ifdef DUMP_TESTER_CONFIG
			  cout << "      	FullName = "  << iId.getFullName() << endl;
			  cout << "      		partNum = "   << iId.partNum() << endl;
			  cout << "      		serialNum = " << iId.serialNum() << endl;
#endif //DUMP_TESTER_CONFIG
			  SlotResult* pSlotResult = new SlotResult(*slot, iId.partNum(), iId.serialNum());
			  m_slotsResult[*slot] = pSlotResult;
		}
	}
#ifdef DUMP_TESTER_CONFIG
	cout << "=================================" << endl;
#endif //DUMP_TESTER_CONFIG

#ifdef SAVE_THREAD
		m_saveThread.createThread();
#endif //SAVE_THREAD

}

void PersistentDb::rmReplacedBoardFiles(SlotBoardMap& replacedBoards)
{
#ifdef VERBOSE
	DBG_PRN << " { PersistentDb::rmReplacedBoardFiles() "<< endl;
	SlotBoardMap::iterator itr;
	for(itr=replacedBoards.begin(); itr != replacedBoards.end(); itr++) 
		DBG_PRN << "		 slot = "<< itr->first << " file = " << itr->second<< std::endl;
#endif //VERBOSE

    bool status = true;
	
	DIR *dir = opendir (m_pdbPathName.c_str());
	if (dir == NULL) {    
		char strerr[1024] = "Unknown";
		stringstream msg;
		msg << "PDB Error: Opening directory " << m_pdbPathName << " :\n   ";
#ifdef _GNU_SOURCE
		msg << strerror_r(errno, strerr, sizeof(strerr));
#else
		strerror_r(errno, strerr, sizeof(strerr));
		msg << strerr;
#endif
		UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
				msg.str().c_str(),
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

	struct dirent *pDent = NULL;
	while ( (pDent = readdir(dir)) != NULL )
	{
		std::string fullPath = m_pdbPathName;
		const char *fileName = pDent->d_name;
		if (fileName != NULL) {
			if (strcmp (fileName, ".") == 0 || strcmp (fileName, "..") == 0) 
				continue;

#ifdef VERBOSE
			DBG_PRN << "	Check file : " << fileName << endl;
#endif //VERBOSE

			int extOffset = strlen(fileName)-4;
		
			if (!strncmp (fileName, "slot", 4) && !strncmp (fileName+7, "_", 1) 
				&& !strncmp (fileName+extOffset, ".xml", 4))
			{
				string strSlot = fileName;
				strSlot = strSlot.substr(4,3);

				int slot=-1;
				char* endptr=0;

				errno = 0;
				slot = strtol(strSlot.c_str(), &endptr,10);

				if((slot || !errno) && !*endptr)
				{
					bool bRemove = false;
					{
						MUTEX_LOCK;

						SlotBoardMap::iterator itr = replacedBoards.find(slot);
						if(itr!=replacedBoards.end() && itr->second != fileName)
							bRemove = true;
					}

					if(bRemove)
					{
						fullPath += "/";
						fullPath += fileName;
#ifdef VERBOSE
						DBG_PRN << "	Remove file : " << fileName << endl;
#endif //VERBOSE

						if(unlink(fullPath.c_str())== -1)
						{
							char strerr[1024] = "Unknown";
							stringstream msg;
							msg << "PDB Error: Removing file " << fullPath << " :\n   ";
#ifdef _GNU_SOURCE
							msg << strerror_r(errno, strerr, sizeof(strerr));
#else
							strerror_r(errno, strerr, sizeof(strerr));
							msg << strerr;
#endif
							UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
									msg.str().c_str(),
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
						}
						//DBG_PRN << "	Removing file : " << fullPath << endl;
					}
				}
			}
		}
	}
	closedir(dir);
#ifdef VERBOSE
	DBG_PRN << " } PersistentDb::rmReplacedBoardFiles() "<< endl;
#endif //VERBOSE
}

int PersistentDb::setTaskPdbIndex(const string& taskName)
{
	int taskInd=0;
	TaskNameMap::iterator itr=m_TaskNameMap.find(taskName);

	if(itr==m_TaskNameMap.end())
	{
		taskInd = m_TaskNameMap.size();
		m_TaskNameMap[taskName]=taskInd;
		m_TaskIndexMap[taskInd]=taskName; 
	}
	else
		taskInd = itr->second;

	return taskInd;
}

const std::string&  PersistentDb::taskName(int task) 
{
	static string strEmpty;
	TaskIndexMap::iterator itr=m_TaskIndexMap.find(task);

	return itr==m_TaskIndexMap.end() ? strEmpty : itr->second;
}

void PersistentDb::dumpPersistentDb()
{

}

void PersistentDb::checkSlotInsall(const LTXC::Cosmos::ConstArrayOfInt &arrSlots)
{
#ifdef VERBOSE
	DBG_PRN << " PersistentDb::checkSlotInsall()" << endl;
#endif //VERBOSE
	MUTEX_LOCK;

	for (int i(0);i < arrSlots.size();i++)
	{
		if(m_slotsResult.find(arrSlots[i])==m_slotsResult.end())
		{
			char msg[64]={0};
			sprintf(msg, "Slot %i has not been installed by a board!", arrSlots[i]);
			COSMOS_USER_THROW(RuntimeError, " Invalid slot number:", msg );
		}
	}
}

void PersistentDb::loadPdb(LTXC::Cosmos::ArrayOfInt &arrSlots)
{
#ifdef VERBOSE
	DBG_PRN << " { PersistentDb::loadPdb()" << endl;
#endif //VERBOSE

	MUTEX_LOCK;

	for (int i(0);i < arrSlots.size();i++)
	{
		SlotResult* pSlotResult = m_slotsResult[arrSlots[i]];

		if( pSlotResult->getLoadState() == SlotResult::LS_NOT_LOADED)
		{
			pSlotResult->setLoadState(SlotResult::LS_LOAD);
			m_loadSlots.push_back(arrSlots[i]);
#ifdef VERBOSE
		DBG_PRN << "	loadPdb():  m_loadSlots.push_back slot "<< arrSlots[i] << endl;
#endif //VERBOSE

		}
	}
	arrSlots.clear();

#ifdef VERBOSE
		DBG_PRN << "	loadPdb(): m_loadSlots.size() = "<< m_loadSlots.size() << endl;
#endif //VERBOSE

	if(m_loadSlots.size())
	{
		char thrNane[] = "Load Thread A";
		thrNane[sizeof(thrNane)-2] = 'A' + m_loadPdbThreads.size();

		PdbThread* ploadThread = new PdbThread(loadResults, thrNane);
#ifdef VERBOSE
		DBG_PRN << "	loadPdb()  m_pPersistentDb->m_loadPdbThreads.push_back( pPdbThread ) "<< thrNane << endl;
#endif //VERBOSE
		m_pPersistentDb->m_loadPdbThreads.push_back( ploadThread );

		ploadThread->createThread();
	}

#ifdef VERBOSE
	DBG_PRN << " } PersistentDb::loadPdb() ....." << endl;
#endif //VERBOSE
}

void* PersistentDb::loadResults(void* arg)
{
#ifdef VERBOSE
	DBG_PRN << " { PersistentDb::loadResults()"<< endl;
#endif //VERBOSE

	SlotResult* pSlotResult=NULL;
	SlotNumList::iterator itr;

	for(;;) 
	{
		{
			MUTEX_LOCK;

#ifdef VERBOSE
			DBG_PRN << "	<<< PersistentDb::loadResults(): m_loadSlots.size() =  "<< m_pPersistentDb->m_loadSlots.size() << endl;
#endif //VERBOSE

			if(!m_pPersistentDb->m_loadSlots.size())
				break;

			pSlotResult = m_pPersistentDb->m_slotsResult[m_pPersistentDb->m_loadSlots.front()];
            m_pPersistentDb->m_loadSlots.pop_front();

			if( pSlotResult->getLoadState() != SlotResult::LS_LOAD)
				continue;

			pSlotResult->setLoadState(SlotResult::LS_LOADING);
		}

		pSlotResult->loadSlotResult();
	}

#ifdef VERBOSE
	DBG_PRN << " } PersistentDb::loadResults() ....." << endl;
#endif //VERBOSE
	return NULL;
}

bool PersistentDb::isLoaded()
{
	MUTEX_LOCK;

	removeExitedThreads(m_loadPdbThreads);
	removeExitedThreads(m_savePdbThreads);

#ifdef VERBOSE
	DBG_PRN << " PersistentDb::isLoaded() : m_SyncSaveDone = " << m_SyncSaveDone <<  " m_loadSlots.size() = "<<  m_loadSlots.size() << " m_loadPdbThreads.size() = "<< m_loadPdbThreads.size() << " m_saveSlots.size() = "<<  m_saveSlots.size() << " m_savePdbThreads.size() = "<< m_savePdbThreads.size ()<< endl;
#endif //VERBOSE
	return m_SyncSaveDone && !m_loadSlots.size() && !m_loadPdbThreads.size() && !m_saveSlots.size() && !m_savePdbThreads.size();
}

bool isDirExist(const std::string& dirName)
{
	bool exist = false;
	DIR *dir = opendir (dirName.c_str());
	if (dir != NULL )
		exist = true;
	else
	{
		if(errno!=ENOENT)
		{
			char strerr[1024] = "Unknown";
			string msg("Opening directory: ");
			msg += dirName;
			msg += "\n Error: ";
#ifdef _GNU_SOURCE
			msg += strerror_r(errno, strerr, sizeof(strerr));
#else
			strerror_r(errno, strerr, sizeof(strerr));
			msg += strerr;
#endif
			COSMOS_USER_THROW(RuntimeError, " PDB CAP area error:" , msg.c_str());
		}
	}
	closedir(dir);
	return exist;
}

void PersistentDb::setPdbPath()
{
	string tmp;

#ifdef DEBUG
	if (getenv("PDB_DIR"))
	{
		tmp = getenv("PDB_DIR");
		if(isDirExist(tmp))
			m_pdbPathName += tmp + "/";
		else
		{
			char strerr[1024] = "Unknown";
			string msg("Opening directory: ");
			msg += tmp;
			msg += "\n Error: ";
#ifdef _GNU_SOURCE
			msg += strerror_r(errno, strerr, sizeof(strerr));
#else
			strerror_r(errno, strerr, sizeof(strerr));
			msg += strerr;
#endif
			COSMOS_USER_THROW(RuntimeError, " PDB CAP area error:" , msg.c_str());
		}
		return;
	}
#endif

	char* home = getenv("HOME"); 
	if (!home)
	{
		COSMOS_USER_THROW(RuntimeError, " PDB Error:", "Undefined HOME environment variable!" );
	}

	char* testerName = getenv("LTX_TESTER");

	string path;
	if (testerName)
	{
        tmp = "/opt/ltx/testers/" + string(testerName) + "/user_data";
        if(isDirExist(tmp))
            m_pdbPathName = tmp;
        else {
            tmp = string(home) + "/synchro_sim/" + string(testerName) + "/user_data";
            if(isDirExist(tmp))
                m_pdbPathName = tmp;
        }
    }

	if(m_pdbPathName.empty())
		m_pdbPathName=home;
	m_pdbPathName += "/";
}

bool PersistentDb::isSaved()
{
	MUTEX_LOCK;
	removeExitedThreads(m_savePdbThreads);

#ifdef VERBOSE
	DBG_PRN << " PersistentDb::isSaved() : m_SyncSaveDone = " << m_SyncSaveDone <<  " m_saveSlots.size() = "<<  m_saveSlots.size() << " m_savePdbThreads.size() = "<< m_savePdbThreads.size () << endl;
#endif //VERBOSE
	return m_SyncSaveDone && !m_saveSlots.size() && !m_savePdbThreads.size();
}

void PersistentDb::savePdb()
{
	char thrNane[] = "Async Save Thread A";
	thrNane[sizeof(thrNane)-2] = 'A' + m_savePdbThreads.size();

	PdbThread* pSaveThread = new PdbThread(updatePdb, thrNane);
	{
		MUTEX_LOCK;
		m_pPersistentDb->m_savePdbThreads.push_back( pSaveThread );
#ifdef VERBOSE
		DBG_PRN << "	PersistentDb::updatePdb()  m_pPersistentDb->m_savePdbThreads.push_back( pPdbThread ) " << pSaveThread->getName() << endl;
#endif //VERBOSE
	}

	getModifiedSlots(pSaveThread->replacedBoards());
	pSaveThread->createThread();
}

void PersistentDb::getModifiedSlots(SlotBoardMap& replacedBoards)
{
#ifdef VERBOSE
	DBG_PRN << " { PersistentDb::getModifiedSlots()" << endl;
#endif //VERBOSE

	MUTEX_LOCK;

	SlotResult* pSlotResult = NULL;
	int slot=0; 

	for(SlotsResult::iterator itr=m_pPersistentDb->m_slotsResult.begin(); itr != m_pPersistentDb->m_slotsResult.end(); itr++) 
	{
		pSlotResult = itr->second;

		if(pSlotResult->getSaveState() == SlotResult::SS_MODIFIED && pSlotResult->isSavedToFile()) 
		{
			slot = pSlotResult->slotNumber();

			if(slot >= 0)
				replacedBoards[slot] = pSlotResult->slotFileName();

			// registering the slot to be saved 
			pSlotResult->setSaveState(SlotResult::SS_SAVE);
			m_pPersistentDb->m_saveSlots.push_back(slot);

#ifdef VERBOSE
			DBG_PRN << "	PersistentDb::getModifiedSlots() : m_pPersistentDb->m_saveSlots.push_back slot "<<  slot << endl;
#endif //VERBOSE

			if( pSlotResult->getLoadState() == SlotResult::LS_NOT_LOADED)
			{
				pSlotResult->setLoadState(SlotResult::LS_LOAD);
				m_pPersistentDb->m_loadSlots.push_back(slot);
#ifdef VERBOSE
				DBG_PRN <<  "	PersistentDb::getModifiedSlots() : m_pPersistentDb->m_loadSlots.push_back slot "<<  slot << endl;
#endif //VERBOSE

			}
		}
	}
#ifdef VERBOSE
	DBG_PRN << " } PersistentDb::getModifiedSlots()" << endl;
#endif //VERBOSE
}
void* PersistentDb::updatePdb(void* arg)
{
	PersistentDb::PdbThread* pPdbThread = static_cast<PersistentDb::PdbThread*>(arg);
#ifdef VERBOSE
	DBG_PRN << " { PersistentDb::updatePdb() : "<<  pPdbThread->getName().c_str() << endl;
#endif //VERBOSE

	loadResults(arg);

	SlotBoardMap& replacedBoards = pPdbThread->replacedBoards();
	// if there are repleaced boards then remove thier PDB files
	if(replacedBoards.size())
		m_pPersistentDb->rmReplacedBoardFiles(replacedBoards);

	for(;;) 
	{
		SlotResult* pSlotResult = NULL;

		{
			MUTEX_LOCK;
#ifdef VERBOSE
			DBG_PRN <<  "	PersistentDb::updatePdb() : m_pPersistentDb->m_saveSlots.size() " <<  m_pPersistentDb->m_saveSlots.size() << endl;
#endif //VERBOSE 

			if(!m_pPersistentDb->m_saveSlots.size())
				break;

			pSlotResult = m_pPersistentDb->m_slotsResult[m_pPersistentDb->m_saveSlots.front()];
            m_pPersistentDb->m_saveSlots.pop_front();

			if( pSlotResult->getSaveState() != SlotResult::SS_SAVE)
				// the slot results saving is already being started by other thread   
				continue;

			// start saving the slot results in this thread
			pSlotResult->setSaveState(SlotResult::SS_SAVING);

#ifdef VERBOSE
			DBG_PRN <<  "	PersistentDb::updatePdb() : save Result for slot "<< pSlotResult->slotNumber() << endl;
#endif //VERBOSE
		}

		// save slot PDB file
		pSlotResult->saveSlotResult();

		//exit(0);
		pthread_testcancel();
	}

#ifdef VERBOSE
	DBG_PRN << " } PersistentDb::updatePdb()" << endl;
#endif //VERBOSE
	return NULL;
}

void PersistentDb::removeExitedThreads(PdbThreadList& pdbThreadList)
{
	for (PdbThreadList::iterator itr = pdbThreadList.begin(); itr != pdbThreadList.end();)
	{
		PersistentDb::PdbThread* pPdbThread = *itr;
		bool bDone = pPdbThread->isDone(); 

#ifdef VERBOSE
		DBG_PRN << "	PersistentDb::removeExitedThreads() : pPdbThread = " <<  pPdbThread->getName() << " bDone = "<< bDone << endl;
#endif //VERBOSE

		if (bDone)
		{
			delete pPdbThread;
			itr = pdbThreadList.erase(itr);
		}
		else 
			itr++;
    }
}

// See comments in header file.
bool PersistentDb::checkCalExpired(LTXC::Cosmos::ArrayOfInt & arrSlots)
{
    time_t currTime;
    time(&currTime);

    MUTEX_LOCK;

#ifdef VERBOSE
    DBG_PRN << " PersistentDb::isCalExpired()" << endl;
#endif //VERBOSE

    for (int i(0); i < arrSlots.size(); i++)
    {
        SlotsResult::iterator itrSlot = m_slotsResult.find(arrSlots[i]);

        if (itrSlot == m_slotsResult.end()) 
            return true;

        SlotResult *pSlotResult = itrSlot->second;

        for (TaskIndexCalIntMap::iterator iTask = m_TaskIndexCalIntMap.begin(); iTask != m_TaskIndexCalIntMap.end(); iTask++)
        {
            int taskInd =  iTask->first;
            time_t lastRun = 0;
            BitMask passChnls, failChnls;

            pSlotResult->getSlotChannels(taskInd, 0, lastRun, passChnls, failChnls);

            if (lastRun)
            {
                if (failChnls.any()) 
                    return true;

                unsigned int calInt = iTask->second * 3600;

                if ((currTime - lastRun) > calInt) 
                    return true;
            }
        }
    }

    return false;
}

// See comments in header file.
bool PersistentDb::checkSlot2SlotCalValid(LTXC::Cosmos::ArrayOfInt &arrSlots)
{
    MUTEX_LOCK;

#ifdef VERBOSE
    DBG_PRN << __PRETTY_FUNCTION__ << endl;
#endif //VERBOSE

    // TODO:  Is now iterating thru all slots.  Must check slot cal valid for
    // each cage separately.
    unsigned int maxCages = UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester();
    for (int cage(0); cage < maxCages; ++cage) {
#ifdef VERBOSE
      DBG_PRN << "Checking slot cal status for cage " << cage << endl;
#endif
      time_t oldestTime = 0;
      time_t newestTime = 0;
      time(&oldestTime);
      // Skip arrSlots[0].  Need to understand why PDB reserves element 0 for
      // something weird.
      for (int i(0); i < arrSlots.size(); ++i) {
          int slot = arrSlots[i];
#ifdef VERBOSE
          DBG_PRN << "Checking slot cal status for slot " << slot << endl;
#endif
          // If board slot is not in the current cage, skip cal valid checking.
          if (cage != getCageNumFromSlot(slot))
            continue;

          SlotsResult::iterator itrSlot = m_slotsResult.find(slot);
          if (itrSlot == m_slotsResult.end()) {
#ifdef VERBOSE
              DBG_PRN << "No SlotsResult object found for slot " << slot << endl;
#endif
              return false;
          }
          SlotResult *pSlotResult = itrSlot->second;

          // Iterate through all PDB task records that have the Slot2SlotCal
          // attribute.
          for (TaskIndexSlotCalMap::iterator iTask = m_TaskIndexSlotCalMap.begin(); iTask != m_TaskIndexSlotCalMap.end(); iTask++) {
              int taskInd =  iTask->first;
              time_t lastRun = 0;
              BitMask passChnls, failChnls;
              if ((iTask->second) != true)
                  continue;

              pSlotResult->getSlotChannels(taskInd, 0, lastRun, passChnls, failChnls);

              if (lastRun) {
                  // If slot-to-slot cal failed for any slot, return false (not
                  // valid).
                  if (failChnls.any()) {
#ifdef VERBOSE
                      DBG_PRN << "Failing pins found for slot " << slot
                           << " cage " << cage
                           << " task index " << taskInd << endl;
#endif
                      return false;
                  }
                  if (lastRun < oldestTime) {
                    oldestTime = lastRun;
#ifdef VERBOSE
                    DBG_PRN << "cage " << cage << " slot " << slot << " oldestTime = " << ctime(&oldestTime) << endl;
#endif
                  }
                  if (lastRun > newestTime) {
                    newestTime = lastRun;
#ifdef VERBOSE
                    DBG_PRN << "cage " << cage << " slot " << slot << " newestTime = " << ctime(&newestTime) << endl;
#endif
                  }
              }
          }  // for m_TaskIndexSlotCalMap
      }  // for slot

      // If elapsed time interval for all slots is greater than 60 seconds,
      // return false (slot cal not valid).
      int const maxSlotCalElapsedTime = 60;
      if ((newestTime - oldestTime) > maxSlotCalElapsedTime)
          return false;
    }  // for cage

    return true;
}

// See comments in header file.
int PersistentDb::getCalIntervalPerSlot(int const slot)
{
    MUTEX_LOCK;
#ifdef VERBOSE
    DBG_PRN << __PRETTY_FUNCTION__ << endl;
#endif //VERBOSE

    SlotsResult::iterator itrSlot = m_slotsResult.find(slot);
    if (itrSlot == m_slotsResult.end())
        return -1;
    SlotResult *pSlotResult = itrSlot->second;

    for (TaskIndexCalIntMap::iterator iTask = m_TaskIndexCalIntMap.begin(); iTask != m_TaskIndexCalIntMap.end(); ++iTask)
    {
        int taskInd =  iTask->first;
        time_t lastRun = 0;
        BitMask passChnls, failChnls;
        pSlotResult->getSlotChannels(taskInd, 0, lastRun, passChnls, failChnls);
        if (lastRun)
        {
            unsigned int calInt = iTask->second;
            return calInt;
        }
    }  // for iTask

    return -1;
}

// See comments in header file.
std::string PersistentDb::getReleaseNamePerSlot(int const slot)
{
    MUTEX_LOCK;
#ifdef VERBOSE
    DBG_PRN << __PRETTY_FUNCTION__ << endl;
#endif //VERBOSE

    SlotsResult::iterator itrSlot = m_slotsResult.find(slot);
    if (itrSlot == m_slotsResult.end()) 
        return "";
    SlotResult *pSlotResult = itrSlot->second;

    for (TaskIndexReleaseMap::iterator iTask = m_TaskIndexReleaseNameMap.begin();
        iTask != m_TaskIndexReleaseNameMap.end(); ++iTask)
    {
        int taskInd =  iTask->first;
        time_t lastRun = 0;
        BitMask passChnls, failChnls;

        pSlotResult->getSlotChannels(taskInd, 0, lastRun, passChnls, failChnls);
        if (lastRun) {
            std::string releaseName = iTask->second;
            return releaseName;
        }
    }  // for iTask

    return "";
}

// See comments in header file.
bool PersistentDb::getCalFailStatusPerSlot(int const slot)
{
    MUTEX_LOCK;
#ifdef VERBOSE
    DBG_PRN << __PRETTY_FUNCTION__ << endl;
#endif //VERBOSE

    SlotsResult::iterator itrSlot = m_slotsResult.find(slot);
    if (itrSlot == m_slotsResult.end())  {
        // No results found for slot N is considered a pass.
        return false;
    }
    SlotResult *pSlotResult = itrSlot->second;

    for (TaskIndexCalIntMap::iterator iTask = m_TaskIndexCalIntMap.begin(); iTask != m_TaskIndexCalIntMap.end(); ++iTask)
    {
        int taskInd =  iTask->first;
        time_t lastRun = 0;
        BitMask passChnls, failChnls;
        pSlotResult->getSlotChannels(taskInd, 0, lastRun, passChnls, failChnls);
        if (lastRun)
        {
            if (failChnls.any()) 
                // A single task failure is considered a slot failure.
                return true;
        }
    }

    return false;
}

//======================================================================
//	PdbThread
//======================================================================

PersistentDb::PdbThread::~PdbThread()
{
#ifdef VERBOSE
	DBG_PRN << " PdbThread::~PdbThread() " <<  getName() << endl;
#endif //VERBOSE
}

void PersistentDb::PdbThread::createThread()
{
	startup();
}

void PersistentDb::PdbThread::Exec()
{
#ifdef VERBOSE
	DBG_PRN << " PdbThread::Exec() ......" << getName() << endl;
#endif //VERBOSE

	if(m_pthreadFunc)
		m_pthreadFunc( this );
}


