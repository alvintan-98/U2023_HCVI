/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrumentHistory.h" // Assure can compile standalone
#include "instrument_generic/eeprom/Eeprom.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>
#include <time.h>

using namespace LTXC;
using Core::InstrumentHistory;

namespace {
	const Cosmos::KeyToken &dfltKey(Cosmos::KeyToken::get("Dflt",false));
	const std::string openRecTag ("<Rec>");
	const std::string closeRecTag("</Rec>");
	const std::string dateFormat("%Y-%m-%d %H:%M");
	const int dateStringLen = 16;

	class EeReader {
		enum { BufSize=8192 };
		Core::HWContext &_hwc;
		Core::Eeprom &_eep;
		unsigned int _addr;

		bool _replayOpen;

		char _buf[BufSize];
		char *_ePtr;
		char *_cPtr;

	public:
		EeReader(Core::HWContext &c, Core::Eeprom &e, unsigned int a):
			_hwc(c), _eep(e), _addr(a), _replayOpen(false),
			_ePtr(&_buf[BufSize]), _cPtr(&_buf[BufSize]) { // Initial read needed.
		}
		~EeReader() {
		}

		bool more() {
			if (_cPtr < _ePtr) return true;
			if (_ePtr < &_buf[BufSize]) return false; // At end.

			// Not at end, read next buffer.
			unsigned char *ubuf((unsigned char*)_buf);
			for(int rdSize(0); rdSize < BufSize; ) { // Read full BufSize sections each time.
				int sz(_eep.read(_hwc, _addr+rdSize, ubuf, BufSize-rdSize));
				if (sz <= 0) return false; // 0 bytes read indicates bad access, return no more data.
				rdSize += sz;
			}
			unsigned int eOffs(BufSize);
			if (ubuf[BufSize-1] == 0xff) { // Buffer contains end.
				unsigned int delta(BufSize/2);
				eOffs=delta;	// Start in middle.
				while (delta > 1) { // Binary search to fine endPosition
					delta /= 2;
					if (ubuf[eOffs] != 0xff) eOffs += delta;
					else                     eOffs -= delta;
				}
				// Walk to valid value or 0.
				while ((ubuf[eOffs] == 0xff) && (eOffs > 0)) --eOffs; 	
				while ((ubuf[eOffs] != 0xff) && (eOffs < BufSize-1)) ++eOffs;
			} // If eOffs < BufSize this is the End of memory.
			_addr += eOffs; // eOffs now points to End of buffer.
			_cPtr = &_buf[0];
			_ePtr = &_buf[eOffs];
			return (eOffs != 0);
		}
		char getC() {
			if (!more()) return 0;
			return *_cPtr++;
		}
		unsigned int getEndAddr() { 
			if (more()) return 0; // Not at end yet.
			return _addr;
		}
		bool findTag(bool open, std::string &extra) {
			extra = "";
			if (_replayOpen) {
				_replayOpen = false;
				if (open) return true;
				extra = openRecTag;
			}

			while (true) {
				std::string currTag;
				bool valid(false);
				char c;
				// Read one complete tag <xxx>.
				while (((c = getC()) != 0) && (c != '<'))
					extra += c;
				if (c != 0) {
					currTag += c;  // Consume initial '<' here so we can detect re-sequenced tags.
					while ((c = getC()) != 0) {
						if (c == '<') { // Handle tag resequencing.
							extra += currTag;
							currTag = "";
						}
						currTag += c; 
						if (c == '>') {
							valid = true;
							break;
						}
					}
				}
				else return false; // End of data found.

				if (valid) {
					if (currTag == openRecTag) {
						if (open) return true;
						_replayOpen = true;
						return false;
					}
					if (currTag == closeRecTag) {
						if (!open) return true;
						return false;
					}
				}
				// Accumulate all un-recongnized tags as extra.  
				extra += currTag; // Message could contain legal Xml tags.
			}
		}
		bool getS(std::string &val, int charCount=0) {
			val = "";
			char c;
			// Read string until charCount / whitespace or opentoken char detected
			while (((c = getC()) != 0) && (c != '<') && ((charCount > 0) || !isspace(c))) {
				val += c;
				if (charCount > 0) 
					if (--charCount == 0) {
						c = getC();
						break;
					}
			}
			return (c != 0) && isspace(c); // Good parse.
		}
		bool getU(unsigned int &val) {
			val = 0;
			char c;
			while (isdigit(c = getC())) {
				val *= 10;
				val += c-'0';
			}
			return (c != 0) && isspace(c); // Good parse.
		}

	private: // Disallow copies of any kind.
		EeReader(const EeReader&);
		EeReader &operator=(const EeReader&);
	};

	//-------------------------------------------------------------------
#ifdef _WINDOWS
	bool convertGmtToTm(struct tm *tag, const time_t *tval) {
		return (gmtime_s(tag, tval) == 0);
	}
#else
	bool convertGmtToTm(struct tm *tag, const time_t *tval) {
		return (gmtime_r(tval, tag) != 0);
	}
#endif

	const std::string _noHistEepName("NoHistEeprom");
	class NoHistEep : public Core::Eeprom {
	public:
		NoHistEep(): Eeprom(0) {}
		~NoHistEep() {}
		int read(Core::HWContext&, int, unsigned char data[], int) { return 0; }
		int write(Core::HWContext&, int, const unsigned char data[], int, bool,bool) { return 0; }
		const std::string &getName() const { return _noHistEepName; }
		void print(std::ostream &str) const { str << getName(); }
	private: // Disallow copies of any kind.
		NoHistEep(const NoHistEep&);
		NoHistEep &operator=(const NoHistEep&);
	};
	InstrumentHistory                _nullHist(new NoHistEep);
	InstrumentHistory::HistoryRecord _nullRecord("","");
}

InstrumentHistory &InstrumentHistory::getNullHistory() { return _nullHist; }
const InstrumentHistory::HistoryRecord &InstrumentHistory::HistoryRecord::getNullRecord() {
	return _nullRecord;
}

//-----------------------------------------------------------------------------
InstrumentHistory::InstrumentHistory(Core::Eeprom *eeprom):
	_eeprom(eeprom), _mutex(("InstrHist:"+eeprom->getName()).c_str()),
	_fullRead(false), _nextAddr(-1)
{
}

InstrumentHistory::~InstrumentHistory()
{
	delete _eeprom;
}

//-----------------------------------------------------------------------------
const InstrumentHistory::HistoryList &InstrumentHistory::getHistory(Core::HWContext &hwc)
{
	Cosmos::Mutex::Lock lock(_mutex);
	if (_fullRead) return _history; // Eeprom already read.

	_typeMap.clear();			// Clear tables. They will be refilled from eeprom.
	_history.clear(); 

	_fullRead = true;			// Read full history.
	readHistory(hwc, 0);

	return _history;
}

const InstrumentHistory::TypeMap &InstrumentHistory::getTypeMap(Core::HWContext &hwc)
{
	getHistory(hwc);
	return _typeMap;
}

//-----------------------------------------------------------------------------
unsigned int InstrumentHistory::getLastRecordId(Core::HWContext &hwc)
{
	Cosmos::Mutex::Lock lock(_mutex);
	if (_nextAddr >= 0) 
		return _history.empty()?0:_history.back()->getId();

	unsigned int delta(_eeprom->getSize()/2);
	unsigned int addr(delta);	// Start at half size point.
	while (delta > 2048) { // Binary search to find end of last record.
		delta /= 2;
		unsigned char peekData;
		_eeprom->read(hwc, addr, &peekData, 1);
		if (peekData != 0xff) addr += delta;
		else                  addr -= delta;
	}
	if (addr < 6000) addr = 0;
	else addr -= 6000;

	_fullRead = (addr == 0); // Partial history read only to find lastRecord.
	return readHistory(hwc, addr); // Read eeprom for last recordId and next free space.
}

unsigned int InstrumentHistory::remainingSpace(Core::HWContext &hwc, unsigned int *sSize)
{
	if (sSize) *sSize = _eeprom->getSize();
	if (_nextAddr < 0) getLastRecordId(hwc);
	if (_nextAddr > _eeprom->getSize()) return 0;
	return _eeprom->getSize() - _nextAddr;
}

//-----------------------------------------------------------------------------
void InstrumentHistory::displayBoardHistory(Core::HWContext &hwc, std::ostream &str)
{
	getHistory(hwc);

	Cosmos::Mutex::Lock lock(_mutex); // Lock while we display data.
	if(Cosmos::OStreamFlags::isXml(str)) str << "<InstrumentHistory>"<<std::endl;
	else str << "  InstrumentHistory::"<<std::endl;
	for(HistoryList::const_iterator itr(_history.begin()); itr != _history.end(); ++itr)
		str<<(*itr)<<std::endl;
	if(Cosmos::OStreamFlags::isXml(str)) str<<"</InstrumentHistory>"<<std::endl;
}

//-----------------------------------------------------------------------------
void InstrumentHistory::addRecord(Core::HWContext &hwc, const HistoryRecord& inRecord)
{
	if (!inRecord.isValid()) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("InstrumentHistory:"+_eeprom->getName()+":addRecord() invalid context"),
					 "Empty record given to add");

	unsigned int newId = getLastRecordId(hwc) +1;

	Cosmos::Mutex::Lock lock(_mutex); // Lock while we update the table and eeprom.

	HistoryRecord *newRecord(new HistoryRecord(inRecord));
	_history.push_back(newRecord); // Add copy to list.
	_typeMap[newRecord->_type].push_back(newRecord);
	newRecord->_id = newId;		// Set the newId.

	char buff[128];				// Now format and print the UTC date value.
	struct tm tagTime;
	time_t ttval(time(0)); // Get current time as a no-space sequence.
	if (convertGmtToTm(&tagTime, &ttval))
		if (strftime(buff, sizeof(buff), dateFormat.c_str(), &tagTime) != 0)
			newRecord->_date = buff; // YYYY-MM-DD HH:MM

	std::stringstream image;	// Convert to flat string for write to eeprom.
	newRecord->formatRecord(image);

	unsigned int addr = _nextAddr;
	const std::string &str = image.str();
	_nextAddr += str.size(); // Point to next free position for next record.

	// Write image to eeprom, no pre-clear we are writing to un-written space.
	_eeprom->write(hwc, addr, (const unsigned char*)str.c_str(), str.size(), false);
}

//-----------------------------------------------------------------------------
const InstrumentHistory::HistoryRecord *InstrumentHistory::findRecord(Core::HWContext &hwc, unsigned int fId)
{
	getHistory(hwc);

	Cosmos::Mutex::Lock lock(_mutex); // Lock while we scan the data.
	if (_history.empty()) return 0;
	unsigned int id(_history[0]->getId());
	if (fId <  id) return 0; // Out of range low.
	if (fId == id) return _history[0];
	id = _history.back()->getId();
	if (fId >  id) return 0; // Out of range high.
	if (fId == id) return _history.back();

	int idx(_history.size()/2);
	for(int delta(idx/2); delta > 0; delta /= 2) {
		id = _history[idx]->getId();
		if (fId == id) return _history[idx];
		if (fId <  id) idx -= delta;
		else           idx += delta;
	}
	idx -= 1; // Back off for final 3 point check.
	if (idx < 0) idx = 0;
	for(int count(0); idx < (int)_history.size() && count < 3; ++idx, ++count)
		if (_history[idx]->getId() == fId) return _history[idx];
	return 0;
}

//-----------------------------------------------------------------------------
unsigned int InstrumentHistory::readHistory(Core::HWContext &hwc, unsigned int startAddr) 
{
	startAddr &= 0xffffc00;			// Align to 1k boundary.
	EeReader rdBuf(hwc, *_eeprom, startAddr); // Read all records starting at given position
	std::string tokName, dateStr, histMsg;
	unsigned int id, lastId(0);
	while(rdBuf.more()) {
		bool err(false);
		if (!err) err |= !rdBuf.findTag(true, tokName); // Throw away first data.
		if (!err) err |= !rdBuf.getS(dateStr, dateStringLen);  // Date is 16 chars.
		if (!err) err |= !rdBuf.getU(id);
		if (!err) lastId = id;
		if (!err) err |= !rdBuf.getS(tokName);
		if (!err) err |= !rdBuf.findTag(false, histMsg);
		if (!err && _fullRead) { // Only update tables if good data and fullRead.
			HistoryRecord *hist(new HistoryRecord(tokName.c_str(), histMsg, dateStr, id));
			_history.push_back(hist);
			_typeMap[hist->_type].push_back(hist);
		}
	}
	_nextAddr = rdBuf.getEndAddr();
	return lastId;
}

//-----------------------------------------------------------------------------
void InstrumentHistory::clearHistoryRecords(Core::HWContext &hwc, const Cosmos::ConstArrayOfInt &arr)
{
	getHistory(hwc);		// Assure full table is present.

	std::set<int> clearIds; // Put Id's in a set so they are sorted low to hi.
	for(int i(0); i < arr.size(); ++i)
		clearIds.insert(arr[i]);

	Cosmos::Mutex::Lock lock(_mutex); // Lock while we update the table and eeprom.

	bool needsUpd(false);
	for(HistoryList::const_iterator itr(_history.begin()); !needsUpd && itr != _history.end(); ++itr)
		if (clearIds.count((*itr)->getId())) needsUpd = true;
	if (!needsUpd) return; // Nothing to clear, no update needed.

	unsigned int addr(0); // Clear eeprom data.
	while ((addr = _eeprom->clear(hwc, addr, _nextAddr-addr)) < (unsigned int)_nextAddr);

	_nextAddr = 0; // All clear, load saved ids starting at 0.
	unsigned int lastId(0);
	for(HistoryList::const_iterator itr(_history.begin()); itr != _history.end(); ++itr)
		if (!clearIds.count((*itr)->getId())) {
			std::stringstream image; // Convert to flat string for write.
			(*itr)->formatRecord(image);

			addr = _nextAddr;
			const std::string &str = image.str();
			_nextAddr += str.size(); // Point to next free position for next record.
			// Write image to eeprom, no pre-clear we are writing to un-written space.
			_eeprom->write(hwc, addr, (const unsigned char*)str.c_str(), str.size(), false);

			lastId = (*itr)->getId();
		}
	_fullRead = false; // Done with eeprom update, clear tables. 
	_typeMap.clear();  //  They will be refilled if needed. 	
	_history.clear();  //  Lastly, clear History which is reference by other tables.
	
	HistoryRecord *dummyId(new HistoryRecord("",""));
	dummyId->_id = lastId;
	_history.push_back(dummyId); // Update with last record if valid to maintain record count.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrumentHistory::HistoryRecord::~HistoryRecord()
{
}

InstrumentHistory::HistoryRecord::HistoryRecord(const Cosmos::Token &rtyp, const std::string &msg):
	_id(0), _message(msg), _type(Cosmos::KeyToken::get(rtyp,false))
{
}

InstrumentHistory::HistoryRecord::HistoryRecord(const Cosmos::Token &rtyp, const std::string &msg,
												const std::string &dat, unsigned int id):
	_id(id), _date(dat), _message(msg), _type(Cosmos::KeyToken::get(rtyp,false))
{
}

InstrumentHistory::HistoryRecord::HistoryRecord(const InstrumentHistory::HistoryRecord &rhs):
	_id(rhs._id), _date(rhs._date), _message(rhs._message), _type(rhs._type)
{
}

void InstrumentHistory::HistoryRecord::formatRecord(std::ostream &image) const
{
	image<<openRecTag
		 <<_date<<" "
		 <<_id<<" "
		 <<_type.getName()<<" "
		 <<_message
		 <<closeRecTag;
}

std::string InstrumentHistory::HistoryRecord::getRaw() const
{
	std::stringstream sstr;
	formatRecord(sstr);
	return sstr.str();
}

bool InstrumentHistory::HistoryRecord::operator==(const InstrumentHistory::HistoryRecord &rhs) const
{
	return (isValid() && rhs.isValid() && 
			(_type == rhs._type) && (_message == rhs._message));
}

bool InstrumentHistory::HistoryRecord::operator<(const InstrumentHistory::HistoryRecord &rhs) const
{
	return (isValid() && rhs.isValid() && 
			((_type < rhs._type) || 
			 ((_type == rhs._type) && (_message < rhs._message))));
}

//-----------------------------------------------------------------------------
// Helper method for printing History records.
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const InstrumentHistory::HistoryRecord &rhs)
	{
		if(Cosmos::OStreamFlags::isXml(str)) {
			str <<"<HistRecord";
			if (rhs.isValid()) str <<"/>Invalid";
			else
				str<<" id='"<<rhs._id<<"'"
				   <<" date='"<<rhs._date<<"'"
				   <<" type='"<<rhs._type<<"'"
				   <<"/>"<<rhs._message;
			str<<"</HistRecord>";
		}
		else {
			str << "HistRecord[";
			if (rhs.isValid()) str <<"] = Invalid";
			else
				str<<std::setw(3)<<rhs._id
				   <<"] "<<rhs._date
				   <<" : "<<std::right<<std::setw(8)<<rhs._type<<std::left
				   <<"= "<<rhs._message;
		}
		return str;
	}
}}
//-----------------------------------------------------------------------------
