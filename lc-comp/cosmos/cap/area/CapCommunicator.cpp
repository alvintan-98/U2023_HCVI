/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapCommunicator.h" // Assure can build standalone.
#include "cosmlib/exception/Abort.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/string_util/EnvAccess.h" //ERT143502

#include <unistd.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include "errno.h"

using namespace LTXC;
using Cosmos::CapCommunicator;

//-------------------------------------------------------------------------
namespace {
	class CapStaticInfo {
		typedef std::map<int, const std::string*> TagCodeMap;
		typedef std::map<std::string, int>  TagNameMap;
		TagCodeMap codeToNameMap;
		TagNameMap nameToCodeMap;

		std::string       _unKnownTag;
		const std::string CapLinkRevision;

		bool _dbgTimeoutDisable; //ERT143502
		bool _printLinkRevErr;

		//--------------------------------------------------
		CapStaticInfo(): 
			_unKnownTag("<XXX>"),
			CapLinkRevision("1.1"),
			_dbgTimeoutDisable(false), //ERT143502
			_printLinkRevErr(true)
		{
			// First insert the open commands.
			nameToCodeMap["<TRA>"]  = CapCommunicator::TransactOpen;
			nameToCodeMap["<NEW>"]  = CapCommunicator::NewCmdOpen;
			nameToCodeMap["<ARN>"]  = CapCommunicator::AreaNameOpen;
			nameToCodeMap["<ARS>"]  = CapCommunicator::AreaSetOpen;
			nameToCodeMap["<INV>"]  = CapCommunicator::InvokeCmdOpen;
			nameToCodeMap["<HLP>"]  = CapCommunicator::HelpCmdOpen;
			nameToCodeMap["<EXC>"]  = CapCommunicator::ExceptionOpen;
			nameToCodeMap["<EXD>"]  = CapCommunicator::ExcepDataOpen;
			nameToCodeMap["<NAM>"]  = CapCommunicator::ServrNameOpen;
			nameToCodeMap["<REV>"]  = CapCommunicator::LinkRevOpen;

			nameToCodeMap["<SSI>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::SingleI;
			nameToCodeMap["<SSL>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::SingleLL;
			nameToCodeMap["<SSD>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::SingleD;
			nameToCodeMap["<SSB>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::SingleB;
			nameToCodeMap["<SSO>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::SingleO;
			nameToCodeMap["<SSS>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::SingleS;
			nameToCodeMap["<SSV>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::SingleBA;
			nameToCodeMap["<SAI>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::ArrayI;
			nameToCodeMap["<SAL>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::ArrayLL;
			nameToCodeMap["<SAD>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::ArrayD;
			nameToCodeMap["<SAB>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::ArrayB;
			nameToCodeMap["<SAO>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::ArrayO;
			nameToCodeMap["<SAS>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::ArrayS;
			nameToCodeMap["<SAV>"]  = +CapCommunicator::SetCmdOpen | CapCommunicator::TransactionData::ArrayBA;

			nameToCodeMap["<CSI>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::SingleI;
			nameToCodeMap["<CSL>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::SingleLL;
			nameToCodeMap["<CSD>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::SingleD;
			nameToCodeMap["<CSB>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::SingleB;
			nameToCodeMap["<CSO>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::SingleO;
			nameToCodeMap["<CSS>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::SingleS;
			nameToCodeMap["<CSV>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::SingleBA;
			nameToCodeMap["<CAI>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::ArrayI;
			nameToCodeMap["<CAL>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::ArrayLL;
			nameToCodeMap["<CAD>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::ArrayD;
			nameToCodeMap["<CAB>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::ArrayB;
			nameToCodeMap["<CAO>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::ArrayO;
			nameToCodeMap["<CAS>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::ArrayS;
			nameToCodeMap["<CAV>"]  = +CapCommunicator::CacheCmdOpen | CapCommunicator::TransactionData::ArrayBA;

			nameToCodeMap["<VSI>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::SingleI;
			nameToCodeMap["<VSL>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::SingleLL;
			nameToCodeMap["<VSD>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::SingleD;
			nameToCodeMap["<VSB>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::SingleB;
			nameToCodeMap["<VSO>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::SingleO;
			nameToCodeMap["<VSS>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::SingleS;
			nameToCodeMap["<VSV>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::SingleBA;
			nameToCodeMap["<VAI>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::ArrayI;
			nameToCodeMap["<VAL>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::ArrayLL;
			nameToCodeMap["<VAD>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::ArrayD;
			nameToCodeMap["<VAB>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::ArrayB;
			nameToCodeMap["<VAO>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::ArrayO;
			nameToCodeMap["<VAS>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::ArrayS;
			nameToCodeMap["<VAV>"]  = +CapCommunicator::ValidateOpen | CapCommunicator::TransactionData::ArrayBA;

			nameToCodeMap["<RSI>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::SingleI;
			nameToCodeMap["<RSL>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::SingleLL;
			nameToCodeMap["<RSD>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::SingleD;
			nameToCodeMap["<RSB>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::SingleB;
			nameToCodeMap["<RSO>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::SingleO;
			nameToCodeMap["<RSS>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::SingleS;
			nameToCodeMap["<RSV>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::SingleBA;
			nameToCodeMap["<RAI>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::ArrayI;
			nameToCodeMap["<RAL>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::ArrayLL;
			nameToCodeMap["<RAD>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::ArrayD;
			nameToCodeMap["<RAB>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::ArrayB;
			nameToCodeMap["<RAO>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::ArrayO;
			nameToCodeMap["<RAS>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::ArrayS;
			nameToCodeMap["<RAV>"]  = +CapCommunicator::ReadCmdOpen | CapCommunicator::TransactionData::ArrayBA;

			// Now make the close entries in a temporary separate map.
			TagNameMap closeMap;
			for(TagNameMap::iterator itr(nameToCodeMap.begin()); itr != nameToCodeMap.end(); ++itr) {
				std::string name;
				name='<'; // Get copy of name to modify.
				name+=itr->first;
				name[1] = '/';
				closeMap[name] = itr->second | CapCommunicator::CloseMask;
			}
			// Merge the maps.
			nameToCodeMap.insert(closeMap.begin(), closeMap.end());
			
			// Now add in the standalone tags.
			nameToCodeMap["<BYE/>"] = CapCommunicator::GoodByeTag;
			nameToCodeMap["<DEL/>"] = CapCommunicator::DeleteCmdTag;
			nameToCodeMap["<SYN/>"] = CapCommunicator::SyncCmdTag;

			//---------------------------------------------------------
			// Now make the code map, refering to the strings in the nameMap.
			for(TagNameMap::iterator itr(nameToCodeMap.begin()); itr != nameToCodeMap.end(); ++itr) 
				codeToNameMap[itr->second] = &itr->first;

			_dbgTimeoutDisable = Cosmos::EnvAccess::getInt("CAP_DISABLE_TIMEOUT"); //ERT143502
		}

		~CapStaticInfo() {
		}

	public:
		static CapStaticInfo &get() {
			static CapStaticInfo *self(new CapStaticInfo); // Compiler assures thread-safe first usage construction.
			return *self;
		}

		const std::string &encodeTag(int tagType) {
			TagCodeMap::iterator itr(codeToNameMap.find(tagType));
			if (itr != codeToNameMap.end())
				return *itr->second;
			return _unKnownTag;
		}

		int decodeTag(const std::string &tag) {
			TagNameMap::iterator itr(nameToCodeMap.find(tag));
			if (itr != nameToCodeMap.end())
				return itr->second;
			return CapCommunicator::UnknownTag;
		}

		const std::string &linkRev() {
			return CapLinkRevision;
		}

		bool dbgDisableTimeout() {
			return (_dbgTimeoutDisable = Cosmos::EnvAccess::getInt("CAP_DISABLE_TIMEOUT")); //ERT143502
		}

		bool onetimeLinkErrGen() {
			if (!_printLinkRevErr) return false;
			_printLinkRevErr = false;
			return true;
		}

	private: // Assure not copies of any kind.
		CapStaticInfo(const CapStaticInfo&);
		CapStaticInfo &operator=(const CapStaticInfo&);
	};

	class StaticInit_CC {
	public:
		StaticInit_CC() {}
		~StaticInit_CC() {
			Cosmos::CapArea::processInShutdown();
		}
	};
	StaticInit_CC assureShutDown; // Static init(destruction assures flag is set.
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
// Static methods for all usage
const std::string &CapCommunicator::encodeTag(int tagType)
{
	return CapStaticInfo::get().encodeTag(tagType);
}

int CapCommunicator::decodeTag(const std::string &tag)
{
	return CapStaticInfo::get().decodeTag(tag);
}

const std::string &CapCommunicator::buildRevision()
{
	return CapStaticInfo::get().linkRev();
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
CapCommunicator::CapCommunicator(CapCommunicator::SocketPtr sock, CapCommunicator *parent, 
								 const Cosmos::Token &area):
	_socket(sock), _workerId(0), _state(Empty), 
	_sendBuff(*_socket.get()), _sendStream(&_sendBuff),
	_reqCount(0), _recievedBase(0)
{
	_socket->initStream(_sendStream);

	int tagId(openStreamTag(NewCmdOpen));
	// Our parent ID ties in the parent linkage for the worker.
	SocketData::writeToken(_sendStream, area, ' ');
	SocketData::writeI    (_sendStream, (parent?parent->_workerId:0));
	closeTag(tagId);
	performTransaction();	// Transaction ack will contain our assigned _workerId.

	if (!_workerId || !_socket->isAlive())
		COSMOS_THROW(CommError, "CapCommunicator initialization error",
					 ("Last socket tag: "+_socket->tagText()));
}

CapCommunicator::~CapCommunicator()
{
	// We are going away, tell the Servant to delete our worker also.
	_sendBuff.disposeData(); // Clear all outstanding data without send.

	_sendStream<<encodeTag(TransactOpen);
	SocketData::writeI(_sendStream, _workerId);
	_sendStream<<encodeTag(DeleteCmdTag);
	_sendStream<<encodeTag(TransactClose);

	Mutex::Lock lock(_socket->mutex()); // Lock the socket for transmission.
	_socket->flushStream(_sendStream); // Have the socket flush the sendStream.

	// The rest of our data will auto destruct.
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
// The main communication process.
void CapCommunicator::performTransaction()
{
	if (_state == Empty) 
		COSMOS_THROW(CommError, "performTransaction: illegal transaction state", "");

	_sendStream<<encodeTag(TransactClose); // Close transaction.

	//---------------------------------------------------------
	// Ready for transaction, lock socket for transaction.
	//  Socket is shared by all Communicators in the given process.
	Mutex::Lock lock(_socket->mutex());

	// We own the connection, verify no unexpected data is left over 
	//  from a prior transaction before we send anything.
	if (_socket->hasData(false))
		checkForUnexpectedInput();

	_socket->flushStream(_sendStream); // Have the socket flush the sendStream.
	_state = Empty;

	//---------------------------------------------------------
	// Resequence the left-over recieved data results.
	// Find first non-empty entries.
	int last(0), mval(_recievedData.size());
	for(int i(0); i < mval; ++i) {
		if (_recievedData[i].state() == TransactionData::Empty)
			last = i+1;
		else break;				// Found a non empty entry.
	}
	if (last > 0) { // Slide entries down.
		for(int i(0), j(last); j < mval; ++i, ++j) 
			_recievedData[i].take(_recievedData[j]);
		_recievedBase += last;
	}
	for(int i(last); i > 0; --i)	// Clear unused entries without memory release
		_recievedData.pop_back();

	//---------------------------------------------------------
	// Make note of result position 
	int firstResult = _recievedBase+_recievedData.size();

	// captureWorkerResults::
	unsigned int  workerException(NoException);
	ErrorDataList workerErrData; // Worker exception data, last element is main err.

	// Wait for results.
	try {
		processResults(workerException, workerErrData);
	}
	// Exceptions we catch are due to communication issues, treat as such.
	catch(BaseException &ex) {
		resyncConnection(ex);
	}
	catch (std::exception &ex) {
		CommError err(true,"performTransaction: std::exception detected", ex.what(), 
						   "CommError", __FILE__, __LINE__);
		resyncConnection(err);
	}
	catch(...) {
		if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
		    throw; // Doing anything other than to continue the throw will trigger a process abort.

		CommError err(true,"performTransaction: Unknown Ctype err detected", "", 
						   "CommError", __FILE__, __LINE__);
		resyncConnection(err);
	}
	BaseException::clearException();
	// Communication ok, pass thru worker errors.
	if (workerException != NoException) 
		rethrowWorkerException(workerException, workerErrData);

	//---------------------------------------------------------
	// Communication & worker OK, verify we have expected results.
	//  If we don't this is some sort of communication / handshake error.
	if (_recievedBase+_recievedData.size() != _reqCount) {
		std::stringstream msg;
        if (!_socket->isAlive())
            msg<<"Socket shutdown detected on:"<<_socket->serverName()<<", ";
		msg<<"requested results ["<<firstResult<<".."<<_reqCount-1
		   <<"] recieved results to:"<<_recievedBase+_recievedData.size()-1;
		COSMOS_THROW(CommError, 
					 "performTransaction: did not recieve all requested results", msg.str());
	}
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
void CapCommunicator::checkForUnexpectedInput()
{
	unsigned int  workerException(NoException);
	ErrorDataList workerErrData; // Worker exception data, last element is main err.
	try {
		while (_socket->hasData(false)) { // Process input until empty for new transaction.

			bool validTag(_socket->readTag(false));
			if (!validTag && _socket->garbageText().empty())
				continue;			// Must have simply been white-space.

			int tag(_socket->getTagId());
			if (tag == GoodByeTag) {
				// Socket going away, mainloop will exit after we return, but first do cleanup.
				_socket->shutdown();	 // Trigger socket to go away so SIGPIPEs are not generated.
				_socket->replayTag(); // Assure goodbye sticks as last tag processed.
				return;			 // Orderly shutdown occured, simply exit.
			}
			if (tag == ExceptionOpen) {
				readException(workerException, workerErrData);
				break; // An exception dumps the input so don't worry looking for more.
			}
			// To get here we either had
			std::stringstream msg;
			msg<<"Unexpected text detected inbetween transactions";
			if (validTag) msg<<", recievedTag:"<<encodeTag(tag);
			if (!_socket->garbageText().empty())
				msg<<", unexpected text:"<<_socket->garbageText();
			COSMOS_THROW(CommError, "checkForUnexpectedInput() communication error", msg.str());
		}
	}
	// Exceptions we catch are due to communication issues, treat as such.
	catch(BaseException &ex) {
		resyncConnection(ex);
	}
	catch (std::exception &ex) {
		CommError err(true,"checkForUnexpectedInput(): std::exception detected", ex.what(), 
						   "CommError", __FILE__, __LINE__);
		resyncConnection(err);
	}
	catch(...) {
		if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
		    throw; // Doing anything other than to continue the throw will trigger a process abort.

		CommError err(true,"checkForUnexpectedInput() Unknown Ctype err detected", "", 
						   "CommError", __FILE__, __LINE__);
		resyncConnection(err);
	}
	BaseException::clearException();
	// Communication ok, pass thru worker errors.
	if (workerException != NoException) 
		rethrowWorkerException(workerException, workerErrData);
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
bool CapCommunicator::consumeTag(int expect, bool issueException)
{
	while (true) { // Process tags results until closing token found or exception.

		bool valid(_socket->readTag());
		int tag(_socket->getTagId());

		if (tag == ExceptionOpen) {
			_socket->replayTag(); // replay tag at outer loop.
			return false;
		}

		if (!issueException && !_socket->garbageText().empty()) {
			std::stringstream msg;
			msg<<"Unexpected text detected processing tag:"<<encodeTag(expect);
			if (valid) msg<<", recievedTag:"<<_socket->tagText();
			msg<<", unexpected text:"<<_socket->garbageText();
			COSMOS_THROW(CommError, "consumeTag() comm data error", msg.str());
		}

		if (tag == expect) return true;

		if (tag == GoodByeTag) {
			// Socket going away, not good but needs to be handled.
			//  Issue exception to break-out, but remember this is only to properly cleanup.
			_socket->shutdown(); // Trigger socket to go away so SIGPIPEs are not generated.
			_socket->replayTag(); // assure goodbye sticks as last tag processed.
			_socket->incErrCount();
			return false;
		}

		if (valid) _socket->replayTag();
		_socket->incErrCount();
		if (!issueException) return false;

		std::stringstream msg;
		msg<<"Unexpected text detected processing tag:"<<encodeTag(expect);
		if (valid) msg<<", recievedTag:"<<_socket->tagText();
		COSMOS_THROW(CommError, "consumeTag() comm data error", msg.str());
	}
}

//-------------------------------------------------------------------------
void CapCommunicator::processResults(unsigned int &exceptionType, Cosmos::ErrorDataList &errList)
{
	// We triggered transaction and expect hand-shake.
	_socket->establishTimeout(10000000); // Wait up to 10s for subsequent data.
	bool openTransaction = false;
	while (true) { // Process results until closing token found or exception.

		bool validTag(_socket->readTag());
		int tag(_socket->getTagId());

		if (tag == GoodByeTag) {
			// Socket going away, mainloop will exit after we return, but first do cleanup.
			_socket->shutdown();	 // Trigger socket to go away so SIGPIPEs are not generated.
			_socket->replayTag(); // Assure goodbye sticks as last tag processed.

			if (!openTransaction)
				return;		// Orderly shutdown occured, simply exit.

			_socket->incErrCount(); // Unexpected shutdown, treat as error.
			// Throw an exception so we cleanup properly.
			COSMOS_THROW(CommError, "processResults() unexpected shutdown detected", "");
		}

		if (!_socket->garbageText().empty()) {
			std::stringstream msg;
			msg<<"Unexpected text detected ";
			if (openTransaction) msg<<" in active transaction";
			else msg<<" waiting for transaction";
			if (validTag) msg<<", recievedTag:"<<encodeTag(tag);
			msg<<", unexpected text:"<<_socket->garbageText();
			COSMOS_THROW(CommError, "processResults() comm data error", msg.str());
		}

		if (tag == TransactOpen) {
			if (openTransaction) {	// Already in an open transaction, issue exception and restart.
				_socket->replayTag(); // Make tag stick to re-start after exception.
				_socket->incErrCount();
				std::stringstream msg;
				msg<<"Current worker["<<getWorkerId()<<"]";
				COSMOS_THROW(CommError, "processResults() unexpected transaction open", msg.str());
			}
			unsigned int newId(_socket->readI(0));
			if (newId == 0) {
				COSMOS_THROW(CommError, "processResults() null workerId recieved", "");
			}
			if (getWorkerId() == 0) {
				_workerId = newId; // Capture our worker Id.
			}
			else if (getWorkerId() != newId) {
				std::stringstream msg;
				msg<<"WorkerId mismatch, workerId["<<getWorkerId()<<"]"
				   <<", transaction for worker["<<newId<<"]";
				COSMOS_THROW(CommError, "processResults() workerId mismatch", msg.str());
			}

			openTransaction = true; // We are in an open transaction now.
			continue; // Continue to read next tag.
		}

		if (tag == ExceptionOpen) {
			readException(exceptionType, errList);
			return; // An exception aborts an open transaction.
		}

		if (openTransaction) {
			if (tag == TransactClose) return; // Done processing results.

			if ((tag & CmdTypeMask) == ReadCmdOpen) {
				// Process the returning results.
				RequestID id(_socket->readI(' '));
				RequestID expectId(_recievedBase + _recievedData.size());
				if (id != expectId) {
					std::stringstream msg;
					msg<<"Expected id= "<<expectId<<", recieved id= "<<id;
					COSMOS_THROW(CommError, "processResults() resultId error", msg.str());
				}
				_recievedData.push_back(SocketData());
				_recievedData.back().readData((tag & TransactionData::DataTypeMask), *_socket.get());

				consumeTag(tag | CloseMask);
				continue;
			}
			if ((tag & CmdTypeMask) == AreaNameOpen) {
				std::string str;
				_currPosition = _socket->readToken(str).c_str();
				consumeTag(AreaNameClose);
				continue;
			}
		}
		std::stringstream msg;
		if (!validTag && openTransaction) {
			COSMOS_THROW(CommError, "processResults() timeout waiting for full transaction", "");
		}
		else {
			if (validTag) 
				msg<<"Transaction command: "<<_socket->tagText();
			COSMOS_THROW(CommError, "processResults() unknown processing request", msg.str());
		}
	}		
}

//-------------------------------------------------------------------------
void CapCommunicator::readException(unsigned int &exceptionType, Cosmos::ErrorDataList &errList)
{
	unsigned int wrkId(_socket->readI(' '));
	exceptionType = _socket->readI(0);

	while ((_socket->readTag()) && 
		   (_socket->getTagId() == ExcepDataOpen)) {
		errList.push_back(SocketData::readExceptionData(*_socket.get()));
		if (!consumeTag(ExcepDataClose)) {
			std::stringstream msg;
			msg<<"Expected tag:"<<encodeTag(ExcepDataClose)
			   <<", Recieved tag:"<<_socket->tagText();
			COSMOS_THROW(CommError, "processResults() Exception syntax error", msg.str());
		}
	}
	if (_socket->getTagId() != ExceptionClose) {
		std::stringstream msg;
		msg<<"Expected tag:"<<encodeTag(ExcepDataClose)
		   <<", Recieved tag:"<<_socket->tagText();
		COSMOS_THROW(CommError, "processResults() Exception syntax error", msg.str());
	}

	if (wrkId != getWorkerId()) { // Add workerId mismatch to end of worker exception.
		std::stringstream msg;
		msg<<" Exception WorkerId mismatch, workerId["<<getWorkerId()<<"]"
		   <<", exception for worker["<<wrkId<<"]";
		errList.push_back(ErrorData(true, "CapCommunicator exception owner mismatch",
											msg.str(), "CommError", __FILE__, __LINE__));
	}
}

//-------------------------------------------------------------------------
// Deal with exceptions re-throwing all CosmLib known exception types.
void CapCommunicator::rethrowWorkerException(unsigned int excType, Cosmos::ErrorDataList &errData)
{
	if (!errData.empty()) {
		switch (excType) {
		case CapCommExcept     : {
			CommError err(errData.back()); 
			stuffAndThrow(err, errData);
		}
		case UtlBaseExcept     : {
			BaseException err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlOutOfMemExcept : {
			OutOfMemory err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlHwErrExcept    : {
			HwError err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlRuntErrExcept  : {
			RuntimeError err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlValidateExcept : {
			ValidationError err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlAbortExcept    : {
			AbortException err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlAllocL2Execpt : {
			AllocationL2Error err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlAllocExecpt : {
			AllocationError err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlDpsAlarmExcept : {
			DpsAlarmException err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlSysMAlarmExcept: {
			SysMonitorAlarmException err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlAssertExcept   : {
			AssertionFailure err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlNullPtrExcept  : {
			NULLPtrArg err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlOutOfBndExcept : {
			OutOfBounds err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlValSyntaxExcept: {
			ValueSyntax err(errData.back());
			stuffAndThrow(err, errData);
		}
		case UtlIllStateExcept : {
			IllegalState err(errData.back());
			stuffAndThrow(err, errData);
		}
		default: break;
		}
	}
	std::stringstream msg;
	if (errData.empty()) msg<<"Empty exception data from Worker ";
	else msg<<"Unknown exception type:"<<excType;
	msg<<", WorkerID:"<<getWorkerId();
	errData.push_back(ErrorData(true, "performTransaction() Exception format error from CapServant",
										msg.str(), "CommError", __FILE__, __LINE__));
	CommError exc(errData.back()); 
	stuffAndThrow(exc, errData);
}

//-------------------------------------------------------------------------
void CapCommunicator::stuffAndThrow(Cosmos::BaseException &err, Cosmos::ErrorDataList &data)
{
	data.pop_back();		// Err already consumed main data.
	if (!data.empty())
		err.appendSubErrors(data);

	resyncConnection(err); // Assure we cleanup and resync the connection.
}

//-------------------------------------------------------------------------
void CapCommunicator::resyncConnection(Cosmos::BaseException &err)
{
	// getting ready to throw an exception for the current action,
	clearRequests(); // Clear any unconsumed requests.

	_sendBuff.disposeData();    // Clear all outstanding data without send.
	_socket->clearInput();		//  Clear all input data also.

	if (_socket->isAlive() && !inShutdown()) {
		_sendStream<<encodeTag(SyncCmdTag);
		_socket->flushStream(_sendStream); // Have the socket flush the sendStream.
		_socket->incSyncCount();

		_socket->establishTimeout(20000); // Wait up to 20ms for sync response.
        if (!consumeTag(SyncCmdTag, false)) {
            std::stringstream msg;
            msg<< "Recieved tag:"<<_socket->tagText()<<", expected Tag:"
               <<encodeTag(SyncCmdTag)<<" workerId["<<getWorkerId()<<"]";
            err.appendSubError(ErrorData(true, "CapCommunicator::resyncConnection() Error resyncing connection",
                                         msg.str(), "CapComm", __FILE__, __LINE__));
        }
	}
	err.reThrow();
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
CapCommunicator::RequestID CapCommunicator::allocateRequestID() 
{
	return _reqCount++;
}

Cosmos::CapCommunicator::TransactionData &CapCommunicator::getResult(CapCommunicator::RequestID id)
{
	if (id >= _reqCount)
		COSMOS_THROW(RuntimeError, "CapCommunicator::getResult result not requested", "");
	if (id < _recievedBase)
		COSMOS_THROW(RuntimeError, "CapCommunicator::getResult result already consumed", "");

	if (id < _recievedData.size() + _recievedBase)
		return _recievedData[id - _recievedBase];

	//Requested data not processed yet, perform transaction to get requested data.
	performTransaction();

	// Perform transaction assures data up to _reqCount is recieved.
	return _recievedData[id - _recievedBase];
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int CapCommunicator::openStreamTag(int tagId) 
{
	if (_state == Empty) {
		_sendStream<<encodeTag(TransactOpen);
		SocketData::writeI(_sendStream, _workerId);
		_state = Open;
	}
	_sendStream<<encodeTag(tagId);
	return tagId;
}
void CapCommunicator::closeTag(int tagId) 
{
	_sendStream<<encodeTag(tagId|CloseMask);
}

//-------------------------------------------------------------------------
std::string CapCommunicator::help(const Cosmos::Token &t)
{
	int tagId(openStreamTag(HelpCmdOpen));
	// Help translates to a ReadS (by the servant) tied to this ID.
	RequestID id(allocateRequestID());
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);

	std::string helpText;
	getResult(id).takeS(helpText);
	return helpText;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
void CapCommunicator::setArea(const Cosmos::Token &t, Cosmos::CapArea::Pointer rhs)
{
	if (!rhs.valid())
		COSMOS_USER_THROW(Cosmos::RuntimeError, "Cap::setArea invalid area given", ("Token= "+t.str()));

	int tagId(openStreamTag(AreaSetOpen));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, rhs->getWorkerId());
	closeTag(tagId);
	performTransaction();	
}

//-------------------------------------------------------------------------
Cosmos::CapArea::Pointer CapCommunicator::getArea(const Cosmos::Token &area)
{
	CapCommunicator *capCom(new CapCommunicator(_socket, this, area));
	return capCom;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
void CapCommunicator::setAreaName(const Cosmos::Token &t)
{
	int tagId(openStreamTag(AreaNameOpen));
	SocketData::writeToken(_sendStream, t);
	closeTag(tagId);
	performTransaction();	
}
//-------------------------------------------------------------------------
void CapCommunicator::invoke(const Cosmos::Token &t) {
	int tagId(openStreamTag(InvokeCmdOpen));
	SocketData::writeToken(_sendStream, t);
	closeTag(tagId);
	performTransaction();	
}
//-------------------------------------------------------------------------
void CapCommunicator::setI(const Cosmos::Token &t, int val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::SingleI));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::setLL(const Cosmos::Token &t, Cosmos::long64 val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::SingleLL));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeLL   (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::setD(const Cosmos::Token &t, double val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::SingleD));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeD    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::setB(const Cosmos::Token &t, bool val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::SingleB));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeB    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::setO(const Cosmos::Token &t, unsigned char val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::SingleO));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeO    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::setS(const Cosmos::Token &t, const std::string &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::SingleS));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeS    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::setBA(const Cosmos::Token &t, const Cosmos::ConstBitArray &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::SingleBA));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeBA   (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
//-------------------------------------------------------------------------
void CapCommunicator::validateI(const Cosmos::Token &t, int val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::SingleI));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::validateLL(const Cosmos::Token &t, Cosmos::long64 val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::SingleLL));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeLL   (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::validateD(const Cosmos::Token &t, double val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::SingleD));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeD    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::validateB(const Cosmos::Token &t, bool val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::SingleB));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeB    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::validateO(const Cosmos::Token &t, unsigned char val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::SingleO));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeO    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::validateS(const Cosmos::Token &t, const std::string &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::SingleS));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeS    (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
void CapCommunicator::validateBA(const Cosmos::Token &t, const Cosmos::ConstBitArray &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::SingleBA));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeBA   (_sendStream, val);
	closeTag(tagId);
	performTransaction();	
}
//-------------------------------------------------------------------------
void CapCommunicator::cacheI(const Cosmos::Token &t, int val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::SingleI));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheLL(const Cosmos::Token &t, Cosmos::long64 val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::SingleLL));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeLL   (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheD(const Cosmos::Token &t, double val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::SingleD));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeD    (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheB(const Cosmos::Token &t, bool val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::SingleB));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeB    (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheO(const Cosmos::Token &t, unsigned char val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::SingleO));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeO    (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheS(const Cosmos::Token &t, const std::string &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::SingleS));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeS    (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheBA(const Cosmos::Token &t, const Cosmos::ConstBitArray &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::SingleBA));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeBA   (_sendStream, val);
	closeTag(tagId);
}
//-------------------------------------------------------------------------
CapCommunicator::RequestID CapCommunicator::requestI(const Cosmos::Token &t) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::SingleI));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestLL(const Cosmos::Token &t) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::SingleLL));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestD(const Cosmos::Token &t) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::SingleD));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestB(const Cosmos::Token &t) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::SingleB));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestO(const Cosmos::Token &t) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::SingleO));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestS(const Cosmos::Token &t) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::SingleS));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestBA(const Cosmos::Token &t) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::SingleBA));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id);
	closeTag(tagId);
	return id;
}
//-------------------------------------------------------------------------
void CapCommunicator::retrieveI (CapCommunicator::RequestID id, int &val) {
	getResult(id).takeI(val);
}
void CapCommunicator::retrieveLL(CapCommunicator::RequestID id, Cosmos::long64 &val) {
	getResult(id).takeLL(val);
}
void CapCommunicator::retrieveD (CapCommunicator::RequestID id, double &val) {
	getResult(id).takeD(val);
}
void CapCommunicator::retrieveB (CapCommunicator::RequestID id, bool &val) {
	getResult(id).takeB(val);
}
void CapCommunicator::retrieveO (CapCommunicator::RequestID id, unsigned char &val) {
	getResult(id).takeO(val);
}
void CapCommunicator::retrieveS (CapCommunicator::RequestID id, std::string &val) {
	getResult(id).takeS(val);
}
void CapCommunicator::retrieveBA(CapCommunicator::RequestID id, Cosmos::BitArray &val) {
	getResult(id).takeBA(val);
}
//-------------------------------------------------------------------------
void CapCommunicator::getI (const Cosmos::Token &t, int &val) {
	retrieveI(requestI(t), val);
}
void CapCommunicator::getLL(const Cosmos::Token &t, Cosmos::long64 &val) {
	retrieveLL(requestLL(t), val);
}
void CapCommunicator::getD (const Cosmos::Token &t, double &val) {
	retrieveD(requestD(t), val);
}
void CapCommunicator::getB (const Cosmos::Token &t, bool &val) {
	retrieveB(requestB(t), val);
}
void CapCommunicator::getO (const Cosmos::Token &t, unsigned char &val) {
	retrieveO(requestO(t), val);
}
void CapCommunicator::getS (const Cosmos::Token &t, std::string &val) {
	retrieveS(requestS(t), val);
}
void CapCommunicator::getBA(const Cosmos::Token &t, Cosmos::BitArray &val) {
	retrieveBA(requestBA(t), val);
}
//-----------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------
void CapCommunicator::setIarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfInt &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::ArrayI));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAI   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::setLLarray(const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfLongLong &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::ArrayLL));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeALL  (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::setDarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfDouble &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::ArrayD));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAD   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::setBarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfBool &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::ArrayB));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAB   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::setOarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfOctet &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::ArrayO));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAO   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::setSarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfString &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::ArrayS));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAS   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::setBAarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfBitArray &val) {
	int tagId(openStreamTag(+SetCmdOpen+TransactionData::ArrayBA));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeABA  (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
//----------------------------
void CapCommunicator::validateIarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfInt &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::ArrayI));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAI   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::validateLLarray(const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfLongLong &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::ArrayLL));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeALL  (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::validateDarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfDouble &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::ArrayD));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAD   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::validateBarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfBool &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::ArrayB));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAB   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::validateOarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfOctet &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::ArrayO));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAO   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::validateSarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfString &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::ArrayS));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAS   (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
void CapCommunicator::validateBAarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfBitArray &val) {
	int tagId(openStreamTag(+ValidateOpen+TransactionData::ArrayBA));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeABA  (_sendStream, val);
	closeTag(tagId);
	performTransaction();
}
//----------------------------
void CapCommunicator::cacheIarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfInt &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::ArrayI));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAI   (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheLLarray(const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfLongLong &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::ArrayLL));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeALL  (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheDarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfDouble &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::ArrayD));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAD   (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheBarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfBool &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::ArrayB));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAB   (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheOarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfOctet &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::ArrayO));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAO   (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheSarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfString &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::ArrayS));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeAS   (_sendStream, val);
	closeTag(tagId);
}
void CapCommunicator::cacheBAarray (const Cosmos::Token &t, int offset, const Cosmos::ConstArrayOfBitArray &val) {
	int tagId(openStreamTag(+CacheCmdOpen+TransactionData::ArrayBA));
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeABA  (_sendStream, val);
	closeTag(tagId);
}
//----------------------------
CapCommunicator::RequestID CapCommunicator::requestIarray (const Cosmos::Token &t, int offset, int length) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::ArrayI));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeI    (_sendStream, length);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestLLarray(const Cosmos::Token &t, int offset, int length) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::ArrayLL));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeI    (_sendStream, length);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestDarray (const Cosmos::Token &t, int offset, int length) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::ArrayD));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeI    (_sendStream, length);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestBarray (const Cosmos::Token &t, int offset, int length) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::ArrayB));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeI    (_sendStream, length);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestOarray (const Cosmos::Token &t, int offset, int length) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::ArrayO));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeI    (_sendStream, length);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestSarray (const Cosmos::Token &t, int offset, int length) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::ArrayS));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeI    (_sendStream, length);
	closeTag(tagId);
	return id;
}
CapCommunicator::RequestID CapCommunicator::requestBAarray (const Cosmos::Token &t, int offset, int length) {
	int tagId(openStreamTag(+ReadCmdOpen+TransactionData::ArrayBA));
	RequestID id(allocateRequestID()); 
	SocketData::writeToken(_sendStream, t, ' ');
	SocketData::writeI    (_sendStream, id, ' ');
	SocketData::writeI    (_sendStream, offset, ' ');
	SocketData::writeI    (_sendStream, length);
	closeTag(tagId);
	return id;
}
//----------------------------
void CapCommunicator::retrieveIarray (CapCommunicator::RequestID id, Cosmos::ArrayOfInt &val) {
	getResult(id).takeIarray(val);
}
void CapCommunicator::retrieveLLarray(CapCommunicator::RequestID id, Cosmos::ArrayOfLongLong &val) {
	getResult(id).takeLLarray(val);
}
void CapCommunicator::retrieveDarray (CapCommunicator::RequestID id, Cosmos::ArrayOfDouble &val) {
	getResult(id).takeDarray(val);
}
void CapCommunicator::retrieveBarray (CapCommunicator::RequestID id, Cosmos::ArrayOfBool &val) {
	getResult(id).takeBarray(val);
}
void CapCommunicator::retrieveOarray (CapCommunicator::RequestID id, Cosmos::ArrayOfOctet &val) {
	getResult(id).takeOarray(val);
}
void CapCommunicator::retrieveSarray (CapCommunicator::RequestID id, Cosmos::ArrayOfString &val) {
	getResult(id).takeSarray(val);
}
void CapCommunicator::retrieveBAarray(CapCommunicator::RequestID id, Cosmos::ArrayOfBitArray &val) {
	getResult(id).takeBAarray(val);
}
//----------------------------
void CapCommunicator::getIarray (const Cosmos::Token &t, Cosmos::ArrayOfInt &val,      int offset, int length) {
	retrieveIarray(requestIarray(t, offset, length), val);
}
void CapCommunicator::getLLarray(const Cosmos::Token &t, Cosmos::ArrayOfLongLong &val, int offset, int length) {
	retrieveLLarray(requestLLarray(t, offset, length), val);
}
void CapCommunicator::getDarray (const Cosmos::Token &t, Cosmos::ArrayOfDouble &val,   int offset, int length) {
	retrieveDarray(requestDarray(t, offset, length), val);
}
void CapCommunicator::getBarray (const Cosmos::Token &t, Cosmos::ArrayOfBool &val,     int offset, int length) {
	retrieveBarray(requestBarray(t, offset, length), val);
}
void CapCommunicator::getOarray (const Cosmos::Token &t, Cosmos::ArrayOfOctet &val,    int offset, int length) {
	retrieveOarray(requestOarray(t, offset, length), val);
}
void CapCommunicator::getSarray (const Cosmos::Token &t, Cosmos::ArrayOfString &val,   int offset, int length) {
	retrieveSarray(requestSarray(t, offset, length), val);
}
void CapCommunicator::getBAarray(const Cosmos::Token &t, Cosmos::ArrayOfBitArray &val, int offset, int length) {
	retrieveBAarray(requestBAarray(t, offset, length), val);
}

//----------------------------------------------------------------------------------------------------------
void CapCommunicator::clearRequests()
{	// Clear any unconsumed requests.
	_recievedBase = _reqCount;
	while(!_recievedData.empty())
		_recievedData.pop_back(); // Clear unused entries without memory release
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CapCommunicator::SocketData::SocketData():
	TransactionData()
{
}
CapCommunicator::SocketData::~SocketData()
{
}

CapCommunicator::SocketData::SocketData(const CapCommunicator::SocketData &rhs):
	TransactionData()
{
	copy(rhs);
}

CapCommunicator::SocketData &CapCommunicator::SocketData::operator=(const CapCommunicator::SocketData &rhs)
{
	if (&rhs != this) copy(rhs);
	return *this;
}

//--------------------------------------------------
namespace { // Local helpers for reading String and BA array elements.
	void readSelement(std::string &str, CapCommunicator::Socket &sock, bool more) {
		if (sock.consumeC('(')) {
			int size(sock.readI(' '));
			str.reserve(size+1);
			for(int i(0); i<size; ++i) // For string, blindly read [size] chars.
				str += sock.getC();
			if (sock.consumeC(')')) {
				if (!more || sock.consumeC(','))
					return;
			}
		}
		COSMOS_THROW(Cosmos::CommError, "SocketData::readS array element: syntax error", "");
	}

	void readBAelement(Cosmos::BitArray &arr, CapCommunicator::Socket &sock, bool more) {
		if (sock.consumeC('(')) {
			int numBits(sock.readI(0));
			arr.resize(numBits);
			int size(arr.size());
			for(int i(0); i<size; ++i)
				arr[i] = sock.readI((i<size-1)?',':0);
			if (sock.consumeC(')')) {
				if (!more || sock.consumeC(','))
					return;
			}
		}
		COSMOS_THROW(Cosmos::CommError, "SocketData::readBA array element: syntax error", "");
	}
}
//------------------------------------------------------------------------
void CapCommunicator::SocketData::readData(int dataType, CapCommunicator::Socket &sock)
{
	dataType&=DataTypeMask;
	switch (dataType) {
	case SingleI:  _theData.valI  = sock.readI(0);        _state = SingleI;  return;
	case SingleLL: _theData.valLL = sock.readLL(0);       _state = SingleLL; return;
	case SingleD:  _theData.valD  = sock.readD(0);        _state = SingleD;  return;
	case SingleB:  _theData.valB  = sock.readI(0) != 0;   _state = SingleB;  return;
	case SingleO:  _theData.valO  = (unsigned char) sock.readI(0) & 0xff; _state = SingleO;  return;

	case SingleS:
	case SingleBA:
	case ArrayI:
	case ArrayLL:
	case ArrayD:
	case ArrayB:
	case ArrayO:
	case ArrayS:
	case ArrayBA: _state = dataType;  break;

	default: 
		COSMOS_THROW(CommError, "SocketData: unknown datatype", "");
	}
	
	int size(sock.readI(0));
	_theData.arr.size = size;
	if (size <= 0) return;

	sock.consumeC(' ');
	switch (dataType) {
	case SingleS:  
		_valS.reserve(size+1);
		for(int i(0); i<size; ++i)
			_valS += sock.getC();
		break;

	case SingleBA:
		// For BA, size is numBits, keep in struct for correct BitArray 
		//  update, but get real word size for reading data.
		size += std::numeric_limits<unsigned int>::digits -1;
		size /= std::numeric_limits<unsigned int>::digits;
	case ArrayI: 
		_theData.arr.ptrAI = new int[size];
		for(int i(0); i<size; ++i)
			_theData.arr.ptrAI[i] = sock.readI((i<size-1)?',':0);
		break;

	case ArrayLL: 
		_theData.arr.ptrALL = new long64[size];
		for(int i(0); i<size; ++i)
			_theData.arr.ptrALL[i] = sock.readLL((i<size-1)?',':0);
		break;

	case ArrayD: 
		_theData.arr.ptrAD = new double[size];
		for(int i(0); i<size; ++i)
			_theData.arr.ptrAD[i] = sock.readD((i<size-1)?',':0);
		break;

	case ArrayB: 
		_theData.arr.ptrAB = new bool[size];
		for(int i(0); i<size; ++i)
			_theData.arr.ptrAB[i] = sock.readI((i<size-1)?',':0) != 0;
		break;

	case ArrayO: 
		_theData.arr.ptrAO = new unsigned char[size];
		for(int i(0); i<size; ++i)
			_theData.arr.ptrAO[i] = (unsigned char) sock.readI((i<size-1)?',':0) & 0xff;
		break;

	case ArrayS: 
		_theData.arr.ptrAS = new std::string[size];
		for(int i(0); i<size; ++i)
			readSelement(_theData.arr.ptrAS[i], sock, (i<size-1));
		break;

	case ArrayBA: 
		_theData.arr.ptrABA = new BitArray[size];
		for(int i(0); i<size; ++i)
			readBAelement(_theData.arr.ptrABA[i], sock, (i<size-1));
		break;

	default: break;
	}
}

//------------------------------------------------------------------------
// Writers for all the interface datatypes, matching the readers.
void CapCommunicator::SocketData::writeToken(std::ostream &str, const Cosmos::Token &t, char tchar) {
	if (t.empty()) str<<(char)'.';
	else str<<t.c_str();
	if (tchar) str<<tchar;
}
void CapCommunicator::SocketData::writeI(std::ostream &str, int val, char tchar) {
	str<<val;
	if (tchar) str<<tchar;
}
void CapCommunicator::SocketData::writeLL(std::ostream &str, Cosmos::long64 val) {
	str<<val;
}
void CapCommunicator::SocketData::writeD(std::ostream &str, double val) {
	str<<val;
}
void CapCommunicator::SocketData::writeB(std::ostream &str, bool val) {
	str<<(unsigned int)val;
}
void CapCommunicator::SocketData::writeO(std::ostream &str, unsigned char val) {
	str<<(int)val;
}
void CapCommunicator::SocketData::writeS(std::ostream &str, const std::string &val) {
	str<<val.size()<<(char)' '<<val;
}
void CapCommunicator::SocketData::writeBA(std::ostream &str, const Cosmos::BitArray &val) {
	char sep(' ');
	str<<val.numBits();
	for(int i(0); i<val.size(); ++i, sep=',')
		str<<sep<<val[i];
}
void CapCommunicator::SocketData::writeBA(std::ostream &str, const Cosmos::ConstBitArray &val) {
	char sep(' ');
	str<<val.numBits();
	for(int i(0); i<val.size(); ++i, sep=',')
		str<<sep<<val[i];
}
void CapCommunicator::SocketData::writeAI(std::ostream &str, const Cosmos::ConstArrayOfInt &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',')
		str<<sep<<val[i];
}
void CapCommunicator::SocketData::writeALL(std::ostream &str, const Cosmos::ConstArrayOfLongLong &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',')
		str<<sep<<val[i];
}
void CapCommunicator::SocketData::writeAD(std::ostream &str, const Cosmos::ConstArrayOfDouble &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',')
		str<<sep<<val[i];
}
void CapCommunicator::SocketData::writeAB(std::ostream &str, const Cosmos::ConstArrayOfBool &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',')
		str<<sep<<val[i];
}
void CapCommunicator::SocketData::writeAO(std::ostream &str, const Cosmos::ConstArrayOfOctet &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',')
		str<<sep<<(int)val[i];
}
void CapCommunicator::SocketData::writeAS(std::ostream &str, const Cosmos::ConstArrayOfString &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',') {
		str<<sep<<(char)'(';
		writeS(str,val[i]);
		str<<(char)')';
	}
}
void CapCommunicator::SocketData::writeABA(std::ostream &str, const Cosmos::ArrayOfBitArray &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',') {
		str<<sep<<(char)'(';
		writeBA(str,val[i]);
		str<<(char)')';
	}
}
void CapCommunicator::SocketData::writeABA(std::ostream &str, const Cosmos::ConstArrayOfBitArray &val) {
	char sep(' ');
	str<<val.size();
	for(int i(0); i<val.size(); ++i, sep=',') {
		str<<sep<<(char)'(';
		writeBA(str,val[i]);
		str<<(char)')';
	}
}

//------------------------------------------------------------------------
void CapCommunicator::SocketData::writeExceptionData(std::ostream &ostr, const Cosmos::ErrorData &edata)
{
	ostr<<edata.isInternal()<<(char)' ';
	writeS(ostr, edata.getType());
	ostr<<(char)' ';
	writeS(ostr, edata.getSummary());
	ostr<<(char)' ';
	writeS(ostr, edata.getDetail());
	ostr<<(char)' ';
	writeS(ostr, edata.where());
}

namespace {
	void readSitem(std::string &str, CapCommunicator::Socket &sock, char expTail) {
		int size(sock.readI(' '));
		str.reserve(size+1);
		for(int i(0); i<size; ++i) // For string, blindly read [size] chars.
			str += sock.getC();
		if (expTail) 
			if (!sock.consumeC(expTail)) {
				std::stringstream msg;
				msg<<"String size="<<size<<" value="<<str<<std::endl;
				COSMOS_THROW(Cosmos::CommError, "SocketData::readS item: syntax error", msg.str());
			}
	}
}

Cosmos::ErrorData CapCommunicator::SocketData::readExceptionData(CapCommunicator::Socket &sock)
{
	bool isInternal(sock.readI(' ') != 0);
	std::string etype;
	std::string summary;
	std::string detail;
	std::string where;
	readSitem(etype,   sock, ' ');
	readSitem(summary, sock, ' ');
	readSitem(detail,  sock, ' ');
	readSitem(where,   sock, 0);

	size_t i(where.find_last_of(':'));
	unsigned int lnum(0);
	if ((i>0) && (i < where.size()))
		lnum = atoi(&where.c_str()[i]);
	else i = where.size();

	return ErrorData(isInternal, summary, detail, etype, where.substr(0,i).c_str(), lnum);
}

//------------------------------------------------------------------------
//------------------------------------------------------------------------
CapCommunicator::AccumulationBuffer::AccumulationBuffer(CapCommunicator::Socket &s):
	_socket(s)
{
}

CapCommunicator::AccumulationBuffer::~AccumulationBuffer()
{
}

int CapCommunicator::AccumulationBuffer::sync()
{
	if(_usedTable.empty()) return 0;

	// Sends data and re-freshes the buffer list.
	int numfull = _usedTable.size()-1;
	for(int i(0); i < numfull; ++i) {
		ComBuf *cBuf(_usedTable[i]);
		_socket.sendBuf(cBuf->getBuf(), cBuf->bufSize());
	}

	unsigned int used((unsigned long)pptr() - (unsigned long)pbase());
	if (used > 0)
		_socket.sendBuf(pbase(), used);

	// Refresh all buffers through the free list.
	for(; !_usedTable.empty(); _usedTable.pop_back())
		_freeTable.push_back(_usedTable.back());

	setp(0,0); // Clear the current std::streambuf pointers.
	return !_socket.isAlive(); // 0 return is good return.
}

std::streambuf::int_type CapCommunicator::AccumulationBuffer::overflow(std::streambuf::int_type c)
{
	if(_freeTable.empty()) 
		_usedTable.push_back(new ComBuf); // Allocate a new buffer.
	else {
		_usedTable.push_back(_freeTable.back()); // Use a free buffer.
		_freeTable.pop_back();
	}
	ComBuf *cBuf(_usedTable.back());
	char *buf(cBuf->getBuf());
	setp(buf, &buf[cBuf->bufSize()]);
	return sputc(c);
}

void CapCommunicator::AccumulationBuffer::disposeData()
{								// Dispose all data (no mem clear).
	unsigned int used((unsigned long)pptr() - (unsigned long)pbase());
	if (!_usedTable.empty()) used++;

	setp(0,0); // Clear the current std::streambuf pointers.
	// Put all buffers on the free list.
	for(; !_usedTable.empty(); _usedTable.pop_back())
		_freeTable.push_back(_usedTable.back());
}

//------------------------------------------------------------------------
//------------------------------------------------------------------------
CapCommunicator::Socket::Socket(int mySock, const std::string &n):
	_serverName(n), _linkRev(buildRevision()), _sockFd(mySock), _sockErr(0), 
	_curPtr(&_readBuf[0]), _endPtr(&_readBuf[0]), _currTagId(UnknownTag), 
	_activeTimeout(false), _replayTag(false), _errCount(0), _syncCount(0)
{
    int flg=1;
    setsockopt(mySock, IPPROTO_TCP, TCP_NODELAY, &flg, sizeof(flg)); // Disable Nagle delay processing.
	{
		ThreadTagger tagit; // Touch the tagLog to assure it is created before starting communication.
		if (tagit) {
			tagit<<ProcessInfo::getProcessName()<<":CapSocket:"<<this;
			if (_serverName.empty()) tagit<<"-Client.Rev"<<buildRevision();
			else tagit<<"-Server.Rev"<<buildRevision()<<":"<<_serverName;
			tagit<<std::endl;
		}
	}

	if (_serverName.empty()) {
		// We are on the CapServer/Servant side. Send name/rev to our counterpart as 1 message.
		std::string msgStr;
		msgStr += encodeTag(ServrNameOpen); // Re-use server name token.
		msgStr += ProcessInfo::getProcessName();
		msgStr += ".";
		msgStr += BasicThread::getThreadName();
		msgStr += ".";
		msgStr += ProcessInfo::getUserName();
		msgStr += encodeTag(ServrNameClose);
		msgStr += encodeTag(LinkRevOpen);
		msgStr += buildRevision();
		msgStr += encodeTag(LinkRevClose);
		sendBuf(msgStr.c_str(), msgStr.size());

		// We are on the Communicator side of the socket and need to read the serverName.
		//  It is the first message sent as part of the Socket creation in the CapServant.
		establishTimeout(100000); // Program enough time to assure we read the server name.
		if (readTag(true)  && (getTagId() == ServrNameOpen) &&
			readTag(false) && (getTagId() == ServrNameClose))
			_serverName = garbageText();
		else {
			std::stringstream msg;
			msg<<"Misconstructed server TagText= "<<tagText()<<" TagId=0x"
			   <<std::hex<<getTagId()<<", GarbageText= "<<garbageText();
			COSMOS_THROW(CommError, "Socket::construction() socket corruption detected", msg.str());
		}
		if (readTag(false) && (getTagId() == LinkRevOpen) &&
			readTag(false) && (getTagId() == LinkRevClose))
			_linkRev = garbageText();
		else {
			std::stringstream msg;
			msg<<"Misconstructed link revision TagText= "<<tagText()<<" TagId=0x"
			   <<std::hex<<getTagId()<<", GarbageText= "<<garbageText();
			COSMOS_THROW(CommError, "Socket::construction() socket corruption detected", msg.str());
		}

		if (_linkRev == "1.0") { //  Expect exception from server for Name/Rev message.
			bool pErr(true);
			if (readTag(true)) { 
				if (getTagId() == ExceptionOpen) {
					while (readTag(false)) { // Flush exception data in socket (no wait).
						int tag(getTagId());
						if (tag == GoodByeTag) {
							shutdown();	 // Trigger socket to go away so SIGPIPEs are not generated.
							replayTag(); // Assure goodbye sticks as last tag processed.
							break;		 // Orderly shutdown occured, simply exit.
						}
						if (tag == ExceptionClose) {
							pErr = false;
							break;
						}
						//std::cout<<" Consume:"<<tag<<" "<<garbageText()<<std::endl;
					}
				}
				else 
					replayTag(); // fall thru and let owner process any transaction request.
			}
			if (pErr && CapStaticInfo::get().onetimeLinkErrGen()) {
				std::cout<<"Warning: Processes from prior "
                         <<Cosmos::BaseException::getDefinedProductName()
                         <<" version may still be running. ";
                if (!_serverName.empty()) std::cout<<" Server= "<<_serverName<<", ";
				std::cout<<"ServerRev= "<<_linkRev<<", ClientRev= "<<buildRevision()
						 <<std::endl;
			}
		}
	}
	else {
		// We are on the CapServer/Servant side. Send name/rev to our counterpart as 1 message.
		std::string msgStr;
		msgStr += encodeTag(ServrNameOpen);
		msgStr += serverName();
		msgStr += encodeTag(ServrNameClose);
		msgStr += encodeTag(LinkRevOpen);
		msgStr += buildRevision();
		msgStr += encodeTag(LinkRevClose);
		sendBuf(msgStr.c_str(), msgStr.size());
	}
}

CapCommunicator::Socket::~Socket()
{
	if (isAlive()) {
		std::string msgStr;	// Tell the servant to go away as this end of the socket is dying.
		msgStr += encodeTag(GoodByeTag);
		sendBuf(msgStr.c_str(), msgStr.size());
	}
	shutdown();
}

void CapCommunicator::Socket::establishTimeout(unsigned int uSecTimeOut)
{
	if (CapStaticInfo::get().dbgDisableTimeout()) uSecTimeOut = 0; //ERT143502
	_timeOut       = uSecTimeOut; 
	_activeTimeout = (uSecTimeOut != 0);
}

void CapCommunicator::Socket::setClientRev(const std::string &rev)
{
	_linkRev = rev;
}

//-------------------------------------------------------------------------
void CapCommunicator::Socket::initStream(std::ostream &ostr)
{
	ostr<<std::dec;
	
	ostr.precision(16); // Hold to 1ppt (1 femtosec in a second).
}

//-------------------------------------------------------------------------
// Send routine, above the std::ostream object so exceptions 
//  can be thrown related to the send socket interface.
void CapCommunicator::Socket::flushStream(std::ostream &ostr)
{
	_sockErr = 0;
	if (ostr)
		ostr.flush(); // Flush the current data.

	// If an error was encountered throw an exception. 
	//  Send stream catches exceptions internally so we must issue the send exception here.
	if ((!ostr) || (_sockErr != 0)) {
		std::stringstream msg;
		msg<<"Connected to "<<_serverName
		   <<", total errCount="<<_errCount
		   <<", syncCount="<<_syncCount;
		if (_sockErr != 0)
			msg<<", "<<Cosmos::ErrorData::getSysErrNumString(_sockErr);
		if (_sockErr == EPIPE)
			COSMOS_THROW(CommError, "Socket::send() Connection broken", msg.str());
		COSMOS_THROW(CommError, "Socket::send() communication error", msg.str());
	}
}

//-------------------------------------------------------------------------
void CapCommunicator::Socket::shutdown()
{								// Do immediate shutdown of socket prior to full object destruction.
	int fd(_sockFd);			//  Will occur when a BYE command is detected on the interface.
	_sockFd = -1;			//  This can occur on either end of the link and needs to trigger
	if (fd >= 0) 				//  immediate shutdown of communication on this socket.  Otherwise	
		close(fd);              //  follow-on actions on the socket will cause SIGPIPE signaling.
}

//------------------------------------------------------------------------
bool CapCommunicator::Socket::hasData(bool wait, bool blockWait)
{
	if (!isAlive()) return false;

	fd_set rdFds;
	FD_ZERO(&rdFds);
	FD_SET(_sockFd, &rdFds);
	struct timeval waitTOut;
	if (wait) 
		_timeOut.extract(&waitTOut);
	else if (blockWait) {
		waitTOut.tv_sec  = 0;	// Do a poll checking for data availablity.
		waitTOut.tv_usec = 20000; // Use a 20ms wake up.
    }
	else {
		waitTOut.tv_sec  = 0;	// Do a poll checking for data availablity.
		waitTOut.tv_usec = 0;
	}

	// Wait for data available so we do not block without timeout.
	//  If timeout has expired, act as a poll to see if data is 
	//  available, allowing it to be read without waiting.
	while (true) {
        COSMOS_ABORT_CHECK("CAP::Socket:hasData", "query check");
		int stat(select(_sockFd+1, &rdFds, 0,0, &waitTOut));
		if (stat > 0) return true; 	// Data available.
		else if (stat == 0) { // No data.
            if (!blockWait) return 0; // No data / no time left.

            waitTOut.tv_usec = 20000; // Continue poll for data availablity.
            FD_SET(_sockFd, &rdFds);
            continue; // restart poll.
        }

		if (errno != EINTR) {
            ThreadTagger()<<this<<":CapSocket:hasData:exception: !EINTR errno="<<errno<<std::endl;

			std::stringstream msg;
			msg<<"Connected to "<<_serverName<<", "<<Cosmos::ErrorData::getSysErrNumString(errno);
			COSMOS_THROW(CommError, "Socket::hasData() select error", msg.str());
		}
	}
}

//------------------------------------------------------------------------
void CapCommunicator::Socket::clearInput()
{
	_curPtr = &_readBuf[0]; // Clear current input.
	_endPtr = &_readBuf[0];

	if (!isAlive()) return; // Socket is shutdown, nothing to do.

	while (hasData(false)) {
		int stat = recv(_sockFd, _readBuf, CommBufSize, 0);
		if (stat > 0) 
			ThreadTagger()<<this<<": CapSocket **InputCleared"<<std::endl;

		if (stat <= 0) {
			if (errno == EPIPE) {
				shutdown(); // Socket is dead, no need to do any more communication on it.
				std::stringstream msg;
				msg<<"Connected to "<<_serverName<<", total errCount="<<_errCount<<", syncCount="<<_syncCount;
				COSMOS_THROW(CommError, "Socket::clearInput() Connection broken", msg.str());
			}
			else if (errno != EINTR) {
				shutdown(); // Socket is dead, no need to do any more communication on it.
				std::stringstream msg;
				msg<<"Connected to "<<_serverName<<", "<<Cosmos::ErrorData::getSysErrNumString(errno);
				COSMOS_THROW(CommError, "Socket::clearInput() communication error", msg.str());
			}
		}
	}
}

//------------------------------------------------------------------------
void CapCommunicator::Socket::sendBuf(const char *wbuf, unsigned int wsize)
{
	if (!isAlive()) return;		// Socket is shutdown, nothing to do.

	{
		ThreadTagger tagger;
		if (tagger) {
			tagger<<this<<(!isAlive()?":CapSocket:Null:":":CapSocket:Send:");
			tagger.writeBlock(wbuf,wsize);
			tagger<<std::endl;
		}
	}

	unsigned int ssize(0); 
	while (ssize < wsize) {
		int stat (send(_sockFd, &wbuf[ssize], (wsize - ssize), 0));
		if (stat >= 0) ssize += stat;
		else {
			if (errno != EINTR) {
				shutdown(); // Socket is dead, no need to do any more communication on it.
				_sockErr = errno;	// Cannot see exception thrown here so capture data 
				incErrCount();	    //  usage above the std::ostream 
				break;
			}
		}
	}
}

//------------------------------------------------------------------------
char CapCommunicator::Socket::getC(bool wait)
{
	if (_curPtr >= _endPtr) {	// Need to read more data.

		if (!isAlive()) return 0; // Socket is shutdown, nothing to do.

		bool blockWait(false);//true); // Skip polling and do read. Cancelation still is usable
		if (_activeTimeout) {  	//  If timeout is active, honor it.
            Cosmos::CpuTickTime tag0;
			if (!hasData(wait)) {
                ThreadTagger tagger;
				if (tagger) {
                    Cosmos::CpuTickTime tag1;
					tagger<<this<<":CapSocket:getC:!hasData("<<wait<<"), actTout="<<_activeTimeout
                          <<" waitTime:"<<Cosmos::SecondsValue(tag1.time(tag0))<<std::endl;
				}
				return 0;		// No data return.
            }
			blockWait = false;
		}

		// Data is available, or block waiting, read what is available in one request.
		while (true) {
			if (blockWait) hasData(false, true); // Block waiting indefinitely.
			int rsize(recv(_sockFd, _readBuf, CommBufSize, 0));
			if (rsize > 0) {
                ThreadTagger tagger;
				if (tagger) {
					tagger<<this<<":CapSocket:Read:";
					tagger.writeBlock(_readBuf,rsize);
					tagger<<std::endl;
				}
                if (_activeTimeout) {
                    unsigned int remainingTimeout(_timeOut.remaining());
                    if (remainingTimeout < 100000)
                        _timeOut = 100000; // Set interblock timeout to 100ms
                }
				_curPtr = &_readBuf[0];
				_endPtr = &_readBuf[rsize];
				break; 	// We read some data, return first char in new buff.
			}
			if (errno == EPIPE) {
                ThreadTagger()<<this<<":CapSocket:getC:exception: EPIPE error"<<std::endl;
				shutdown(); // Socket is dead, no need to do any more communication on it.
				std::stringstream msg;
				msg<<"Connected to "<<_serverName<<", total errCount="<<_errCount<<", syncCount="<<_syncCount;
				COSMOS_THROW(CommError, "Socket::getC() Connection broken", msg.str());
			}
			else if (errno != EINTR) {
                ThreadTagger()<<this<<":CapSocket:getC:exception: !=EINTR, errno="<<errno<<std::endl;
				shutdown(); // Socket is dead, no need to do any more communication on it.
				std::stringstream msg;
				msg<<"Connected to "<<_serverName<<", "<<Cosmos::ErrorData::getSysErrNumString(errno);
				COSMOS_THROW(CommError, "Socket::getC() communication error", msg.str());
			}
		}
	}
	return *_curPtr++; // Return next character in readBuf.
}

//------------------------------------------------------------------------
void CapCommunicator::Socket::unget()
{
	if (_curPtr > &_readBuf[0]) --_curPtr;
	else
		COSMOS_THROW(CommError, "Socket::unget() Illegal condition", "");
}

bool CapCommunicator::Socket::consumeC(char expChar)
{
	char c = getC();
	if (c == expChar) return true;
	unget();
	return false;
}

bool CapCommunicator::Socket::readTag(bool wait)
{
	if (_replayTag) {
		_replayTag = false;
		return true;
	}
	_garbage = ""; // clear current tag string without release.
	_currTag = "";
	_currTagId = UnknownTag;
	char c;
 	// Read one complete tag <xxx>.
	while (isspace(c = getC(wait)));
	for(; (c != '<') && (c != 0); c = getC(wait))
		_garbage += c;

	bool valid(false);
	if (c != 0) {
		_currTag += c;  // Consume initial '<' here so we can detect re-sequenced tags.
		while ((c = getC(wait)) != 0) {
			if (c == '<') { // Handle tag resequencing.
				_garbage += _currTag;
				_currTag = "";
			}
			_currTag += c; 
			if (c == '>') {
				valid = true;
				break;
			}
		}
	}
	if (valid)
		_currTagId = decodeTag(_currTag);
	else { // Nonvalid characters collected, treat as garbage.
		_garbage += _currTag;
		_currTag = "";
		_currTagId = UnknownTag;
	}
	return valid;				// Valid simply means an <xxx> syntax tag was found.
}

std::string &CapCommunicator::Socket::readToken(std::string &val)
{
	char c;						// Read one token string.
	val = "";					// First ws or <> stops build up.
	while (isspace(c = getC()));
	for(; !isspace(c) && (c != '<') && (c != '>'); c=getC())
		val += c;
	if (!isspace(c)) unget();
	if (val == ".") val = "";	// Empty token is passed as a '.'
	return val;
}

int CapCommunicator::Socket::readI(char expTrailer)
{
	return (int) readLL(expTrailer, false);
}

Cosmos::long64 CapCommunicator::Socket::readLL(char expTrailer, bool allowL)
{
	char c; // Read one long64 value from the socket.
	long64 val(0); // First non-digit stops build up.
	while (isspace(c = getC()));
	bool neg(c == '-');
	if (neg) c = getC();
	for(; isdigit(c); c=getC()) {
		val *= 10;
		val += (c - '0');
	}
	if (neg) val = -val;

	// Python & Java add L to long values.
	if ((c == 'L') && (allowL)) c = getC();

	if (c && !expTrailer) unget();
	else if (c != expTrailer) {
		unget();
		std::stringstream msg;
		msg<<"Read value= "<<val<<", expectTrailer= '"<<expTrailer<<"', actual= '"<<c<<"'";
		COSMOS_THROW(CommError, (allowL?"Socket::readLL: syntax error":
								 "Socket::readI: syntax error"), msg.str());
	}
	return val;
}

double CapCommunicator::Socket::readD(char expTrailer)
{
	char c; // Read one double value from the socket.
	std::string str;
	while (isspace(c = getC()));
	do { // Accumulate characters till an expected separator is detected.
		str += c;
		c = getC();
	} while ((c != expTrailer) && (c != '<') &&  // Expected trailers
			 (c != '>') && (c != '(') && (c != ')') && // Unexpected but possible trailers.
			 (!isspace(c)) && (c != 0)); // 0 must always be include because it indicates time-out.

	if (c && !expTrailer) unget();
	else if (c != expTrailer) {
		unget();
		std::stringstream msg;
		msg<<"Read value= "<<str<<", expectTrailer= '"<<expTrailer<<"', actual= '"<<c<<"'";
		COSMOS_THROW(CommError, "Socket::readD: syntax error", msg.str());
	}
	return strtod(str.c_str(), 0);
}

//-------------------------------------------------------------------------------------------
