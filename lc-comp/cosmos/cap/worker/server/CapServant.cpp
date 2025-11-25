/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapServant.h" // Assure can build standalone.
#include "CapWorker.h"
#include "cosmos/cap/worker/server/RouteTree.h"
#include "CapServer.h"
#include "cosmlib/exception/Abort.h"
#include <cstddef>

#include "errno.h"
#define getErrNum() errno

using namespace LTXC;
using Cosmos::CapServant;

namespace {
	const std::string _nullStr("");
    std::string nextId() {
        static unsigned ucount(0);
        unsigned nId = ++ucount;
        return "CSrv"+std::to_string(nId);
    }
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
CapServant::CapServant(int fd, const std::string &n):
	BasicThread(n), _myId(nextId()), _socket(new CapCommunicator::Socket(fd, n)), 
	_sendBuff(*_socket.get()), _sendStream(&_sendBuff), _state(Waiting)
{
	startup(); // Our data is valid, startup.
}

CapServant::~CapServant()
{
	shutdown(); // Assure thread is shutdown prior to data going away.
}

void CapServant::Exec()	// MainLoop, called by the BasicThread handler.
{
	ExitHelper stackit(*this);
	_socket->initStream(_sendStream); // Assure we start in correct format and precision.
	_socket->flushStream(_sendStream);
	while(!CapWorker::inShutdown() && _socket->isAlive()) {
		COSMOS_ABORT_CHECK("CapServant","Process transaction loop");
		tagThreadState(WaitState); // Waiting for next transaction.
		processTransaction();
	}
}

CapServant::ExitHelper::~ExitHelper()
{
	if (_parent._socket->isAlive()) { // Send shutdown message to socket if available.
		_parent._sendBuff.disposeData();
		_parent._sendStream<<CapCommunicator::encodeTag(CapCommunicator::GoodByeTag);
		_parent._socket->flushStream(_parent._sendStream);
		_parent._socket->shutdown();
	}
	//  Destroy the workers now in the ownership thread.
	_parent._workerMap.clear();
	CapServer::dispose(&_parent); // Inform server we are exiting.
}

void CapServant::debugDisplay(std::ostream &ostr)
{
    ostr<<"CapServant:"<<getSrvId()<<"="<<activeName()<<" numWorkers="<<_workerMap.size()<<std::endl;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
bool CapServant::consumeTag(int expect, bool issueException)
{
	while (true) { // Process tags results until closing token found or exception.

		bool valid(_socket->readTag());
		int tag(_socket->getTagId());

		if (issueException && !_socket->garbageText().empty()) {
			std::stringstream msg;
			msg<<"Unexpected text detected processing tag:"<<CapCommunicator::encodeTag(expect);
			if (valid) msg<<", recievedTag:"<<_socket->tagText();
			msg<<", unexpected text:"<<_socket->garbageText();
			COSMOS_THROW(ServantCommError, "consumeTag() comm data error", msg.str());
		}

		if (tag == expect) return true;

		if (tag == CapCommunicator::GoodByeTag) {
			// Socket going away, not good but needs to be handled.
			//  Issue exception to break-out, but remember this is only to properly cleanup 
			//   whatever the worker is tied to, as we and the worker will be destructed.
			_socket->shutdown(); // Trigger socket to go away so SIGPIPEs are not generated.
			_socket->replayTag(); // assure goodbye sticks as last tag processed.
			_socket->incErrCount();
			return false;
		}

		if (!issueException) {
			if (valid) _socket->replayTag();
			_socket->incErrCount();
			return false;
		}

		std::stringstream msg;
		msg<<"ExpectingTag:"<<CapCommunicator::encodeTag(expect);
		if (!valid) {
			COSMOS_THROW(ServantCommError, "consumeTag() timeout waiting for tag", msg.str());
		}
		msg<<", recieved Tag:"<<_socket->tagText();
		COSMOS_THROW(ServantCommError, "consumeTag() unexpected tag", msg.str());
	}
}

//-------------------------------------------------------------------------
void CapServant::processTransaction()
{
	std::string tokenStr; // Token allocated here to use in exception handling messages.
	CapArea::Pointer worker;

	BaseAbort::SetIdle();
	bool openTransaction = false;
	bool threadWaiting = true;
	_state = Waiting;

	try {
		// Result list is only viable for correctly formated transaction.
		std::vector<ReturnResult> resultList;

		// Wait for transaction open has no timeout.
		_socket->establishTimeout(0);

		while (!CapWorker::inShutdown() && _socket->isAlive()) { // Process results until closing token found or exception.

			tokenStr="";
			_state &= ParseWait;
			bool validTag(_socket->readTag());
			int tag(_socket->getTagId());
			if (threadWaiting) {
				tagThreadState(RunState); // Have Buffer to process.
				threadWaiting = false;
			}

			// First message with Rev1.1 or later client is name&rev
			if ((tag == CapCommunicator::ServrNameOpen) && _socket->readTag(false)) {
				tag = _socket->getTagId();
				if (tag == CapCommunicator::ServrNameClose) { 
					updateName(_socket->garbageText()); // update thread name with connection info.
					if (!_socket->readTag(false)) return; // No rev, fall back to mainloop.
					tag = _socket->getTagId();
					if ((tag == CapCommunicator::LinkRevOpen) && _socket->readTag(false)) {
						tag = _socket->getTagId();
						if (tag == CapCommunicator::LinkRevClose) {
							_socket->setClientRev(_socket->garbageText());
							return;	// End of transaction, allow mainloop to recycle to next transaction.
						}
					}
				}
			}

			if (tag == CapCommunicator::SyncCmdTag) {
				_state = Syncing;

				cleanupState(worker); // Cleanup all current information.
				_sendStream<<CapCommunicator::encodeTag(CapCommunicator::SyncCmdTag);
				_socket->flushStream(_sendStream);
				_socket->incSyncCount();
				return;			// End of transaction, allow mainloop to recycle to next transaction.
			}

			_state = Parsing;
			_socket->establishTimeout(100000); // Wait up to 100ms for subsequent data.
			if (tag == CapCommunicator::GoodByeTag) {
				// Socket going away, mainloop will exit after we return, but first do cleanup.
				_socket->shutdown();	 // Trigger socket to go away so SIGPIPEs are not generated.
				_socket->replayTag(); // Assure goodbye sticks as last tag processed.

				if (!openTransaction)
					return;		// Orderly shutdown occured, simply exit.
					
				_socket->incErrCount(); // Unexpected shutdown, treat as error.
				// Throw an exception so we cleanup properly.
				COSMOS_THROW(ServantCommError, "performTransaction() unexpected shutdown detected", "");
			}

			if (!_socket->garbageText().empty()) {
				std::stringstream msg;
				msg<<"Unexpected text detected ";
				if (openTransaction) msg<<" in active transaction";
				else msg<<" waiting for transaction";
				if (validTag) msg<<", recievedTag:"<<CapCommunicator::encodeTag(tag);
				msg<<", unexpected text:"<<_socket->garbageText();
				COSMOS_THROW(ServantCommError, "performTransaction() comm data error", msg.str());
			}

			if (tag == CapCommunicator::TransactOpen) {
				if (openTransaction) {	// Already in an open transaction, issue exception and restart.
					_socket->replayTag(); // Make tag stick to re-start after exception.
					_socket->incErrCount();
					std::stringstream msg;
					if (worker.valid())
						msg<<"Current worker["<<worker->getWorkerId()<<"]";
					COSMOS_THROW(ServantCommError, 
								 "performTransaction() unexpected transaction open", msg.str());
				}
				unsigned int newId(_socket->readI(0));

				if (!BaseAbort::SetActive()) {
					std::stringstream msg;
					msg<<"CapServant::WorkerId["<<newId<<"]";
					COSMOS_THROW(RuntimeError, "performTransaction() abort action active", msg.str());
				}

				openTransaction = true; // We are in an open transaction now.
				if (newId) {
					worker = _workerMap[newId];
					if (!worker.valid()) {
						std::stringstream msg;
						msg<<"WorkerId["<<newId<<"] not found";
						COSMOS_THROW(ServantCommError, 
									 "performTransaction() worker not found", msg.str());
					}
				}
				continue; // Found expected tag, continue to read next tag.
			}

			if (openTransaction && (tag == CapCommunicator::TransactClose))
				break; // Break out of processing loop and handle return results.

			if (openTransaction && (tag == CapCommunicator::DeleteCmdTag)) {
				if (!consumeTag(CapCommunicator::TransactClose, false) || !worker.valid()) {
					std::stringstream msg;
					msg<<"WorkerId["<<(worker.valid()?worker->getWorkerId():0)
					   <<"] expectedTag:"<<CapCommunicator::encodeTag(CapCommunicator::TransactClose)
					   <<", recievedTag:"<<_socket->tagText();
					COSMOS_THROW(ServantCommError, 
								 "performTransaction() dispose worker syntax", msg.str());
				}
				cleanupState(worker); // Cleanup worker and delete table entry.
				_workerMap.erase(worker->getWorkerId()); // Worker will auto destruct.
				return;
			}

			if (openTransaction && ((tag & CapCommunicator::CloseMask) == 0)) {

				// Everything here requires a token string.
				_state = Processing;
				_socket->readToken(tokenStr);
				Token token(tokenStr.c_str());

				if (tag == CapCommunicator::NewCmdOpen) {
					unsigned int parentId(_socket->readI(0));

					// Verify state prior to creating new worker.
					if (!consumeTag(CapCommunicator::NewCmdClose)) continue;
					if (worker.valid()) { // Null worker assures result list is empty also.
						std::stringstream msg;
						msg<<"WorkerId["<<worker->getWorkerId()<<"] already active for transaction.";
						COSMOS_THROW(ServantCommError, 
									 "performTransaction() unexpected newArea state", msg.str());
 					}
					worker = createNewWorker(parentId, token);
					resultList.push_back(ReturnResult(CapCommunicator::AreaNameOpen));
					continue;
				}

				// Everything else requires a valid worker.
				if (!worker.valid()) {
					std::stringstream msg;
					msg<<"Transaction command: "<<CapCommunicator::encodeTag(tag)<<", token: "<<tokenStr;
					COSMOS_THROW(ServantCommError, "performTransaction() no worker active", msg.str());
				}
				if (tag == CapCommunicator::AreaNameOpen) {
					if (consumeTag(CapCommunicator::AreaNameClose)) {
						worker->setAreaName(token);
						resultList.push_back(ReturnResult(CapCommunicator::AreaNameOpen));
					}
					continue;
				}
				if (tag == CapCommunicator::InvokeCmdOpen) {
					if (consumeTag(CapCommunicator::InvokeCmdClose))
						worker->invoke(token);
					continue;
				}
				if (tag == CapCommunicator::AreaSetOpen) {
					unsigned int rhsId(_socket->readI(0));
					if (consumeTag(CapCommunicator::AreaSetClose)) {
						CapArea::Pointer rhs(_workerMap[rhsId]);
						if (!rhs.valid()) {
							std::stringstream msg;
							msg<<"AreaId["<<rhsId<<"] not found";
							COSMOS_THROW(ServantCommError, 
										 "performTransaction():setArea area not found", msg.str());
						}
						worker->setArea(token, rhs);
					}
					continue;
				}
				if (tag == CapCommunicator::HelpCmdOpen) {
					unsigned int rId(_socket->readI(0));
					// Help translates to a ReadS result tied to this ID.
					if (consumeTag(CapCommunicator::HelpCmdClose))
						resultList.push_back(ReturnResult(tag, rId, token));
					continue;
				}
				int cmdType(tag & CapCommunicator::CmdTypeMask);
				if (cmdType == CapCommunicator::SetCmdOpen) {
					processSetCommand(tag, worker, token);
					continue;
				}
				if (cmdType == CapCommunicator::CacheCmdOpen) {
					processCacheCommand(tag, worker, token);
					continue;
				}
				if (cmdType == CapCommunicator::ValidateOpen) {
					processValidateCommand(tag, worker, token);
					continue;
				}
				if (cmdType == CapCommunicator::ReadCmdOpen) {
					unsigned int rId(_socket->readI(0));
					resultList.push_back(ReturnResult(tag, rId, processReadRequest(tag, worker, token)));
					continue;
				}
			}

			std::stringstream msg;
			if (!validTag && openTransaction) {
				COSMOS_THROW(ServantCommError, "performTransaction() timeout waiting for full transaction", "");
			}
			else {
				if (validTag) 
					msg<<"Transaction command: "<<_socket->tagText()<<", token: "<<tokenStr;
				COSMOS_THROW(ServantCommError, "performTransaction() unknown processing request", msg.str());
			}
		}		
		// We must have a worker to get here.
		if (!worker.valid())
			COSMOS_THROW(ServantCommError, "performTransaction() no worker active", "Completed transaction");

		if (!CapWorker::inShutdown() && _socket->isAlive()) {
			// All commands have been processed:
			//  Now retrieve the results in the order requested.
			_state = Collecting;
			_sendStream<<CapCommunicator::encodeTag(CapCommunicator::TransactOpen);
			CapCommunicator::SocketData::writeI(_sendStream,worker->getWorkerId());
			for(unsigned int i(0); i < resultList.size(); ++i)
				resultList[i].appendResult(_sendStream, worker);
			_sendStream<<CapCommunicator::encodeTag(CapCommunicator::TransactClose);
			_socket->flushStream(_sendStream); // Assure all data is sent.
		}

		worker->clearRequests(); // Done with results, assure worker is cleaned out also.
	}
	// Need to handle all exception types since we are at top of CapServant thread.
	catch(ServantCommError &err) { // CAP comm error handled with extra information.
		recoverConnection(CapCommunicator::CapCommExcept, err, worker, tokenStr);
	}
	// Standard Utl exceptions transfer without detailed augmentation.
	//  Need to make sure they are caught in presidence order.
	//  First catch various sub-assertion types.
	catch(IllegalState &err) {
		recoverConnection(CapCommunicator::UtlIllStateExcept, err, worker, tokenStr);
	}
	catch(ValueSyntax &err) {
		recoverConnection(CapCommunicator::UtlValSyntaxExcept, err, worker, tokenStr);
	}
	catch(OutOfBounds &err) {
		recoverConnection(CapCommunicator::UtlOutOfBndExcept, err, worker, tokenStr);
	}
	catch(NULLPtrArg &err) {
		recoverConnection(CapCommunicator::UtlNullPtrExcept, err, worker, tokenStr);
	}

	//  Next catch the various RuntimeErrors types.
	catch(AllocationL2Error &err) {
		recoverConnection(CapCommunicator::UtlAllocL2Execpt, err, worker, tokenStr);
	}
	catch(AllocationError &err) {
		recoverConnection(CapCommunicator::UtlAllocExecpt, err, worker, tokenStr);
	}
	catch(SysMonitorAlarmException &err) {
		recoverConnection(CapCommunicator::UtlSysMAlarmExcept, err, worker, tokenStr);
	}
	catch(DpsAlarmException &err) {
		recoverConnection(CapCommunicator::UtlDpsAlarmExcept, err, worker, tokenStr);
	}
    // DO NOT Catch DmaInterrupt for transport.  This is a true RuntimeError if not handled locally.

	//  Next catch the various BaseException types.
	catch(AssertionFailure &err) {
		recoverConnection(CapCommunicator::UtlAssertExcept, err, worker, tokenStr);
	}
	catch(AbortException &err) {
		recoverConnection(CapCommunicator::UtlAbortExcept, err, worker, tokenStr);
	}
	catch(ValidationError &err) {
		recoverConnection(CapCommunicator::UtlValidateExcept, err, worker, tokenStr);
	}
	catch(RuntimeError &err) {
		recoverConnection(CapCommunicator::UtlRuntErrExcept, err, worker, tokenStr);
	}
	catch(HwError &err) {
		recoverConnection(CapCommunicator::UtlHwErrExcept, err, worker, tokenStr);
	}
	catch(OutOfMemory &err) {
		recoverConnection(CapCommunicator::UtlOutOfMemExcept, err, worker, tokenStr);
	}
	catch(BaseAbort &err) {
		recoverConnection(CapCommunicator::UtlBaseAbort, err, worker, tokenStr);
	}
	//  Last of all, catch the BaseException type.
	catch(BaseException &err) {
		recoverConnection(CapCommunicator::UtlBaseExcept, err, worker, tokenStr);
	}
	//  Now, catch the std::exception type.
	//   This is the base of all oldStyle Envision / Cosmos type exceptions.
	//   It is wrapped with a ServantCommError::BaseException for the reset of the processing.
	catch(std::exception &serr) {
		BaseException err(true,"performTransaction: Unknown stdErr detected", serr.what(), 
								  "BaseException", __FILE__, __LINE__);
		recoverConnection(CapCommunicator::UtlBaseExcept, err, worker, tokenStr);
	}
	//  Now, the char* type and everything else.
	//   It is wrapped with a ServantCommError::BaseException for the reset of the processing.
	catch(const char *str) {
		bool isSane(true);
		int i(0);
		if (str) // assure the string is sane before trying to build exception with it
			for(; i < 256; ++i) {
				char c(str[i]);
				if (c == 0) break;	// Normal end of printable string.
				if (!isprint(c)) {
					isSane = false;
					break;
				}
			}
		if ((i == 0) || (i > 250)) 
			isSane = false; // empty or unterminated string.
		std::stringstream emsg;
		if (isSane) emsg<<str;
		if (errno) {
			if (isSane) emsg<<", ";
			emsg<<Cosmos::ErrorData::getSysErrNumString(getErrNum());
		}
		BaseException err(true,"performTransaction: Unknown char* err detected", emsg.str(), 
								  "BaseException", __FILE__, __LINE__);
		recoverConnection(CapCommunicator::UtlBaseExcept, err, worker, tokenStr);
	}
	catch(...) {
		if (BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
			throw; // Doing anything other than to continue the throw will trigger a process abort.
		if (isInShutdown()) throw; // Continue to process thru call stack for shutdown.
		std::stringstream emsg;
		if (errno)
			emsg<<Cosmos::ErrorData::getSysErrNumString(getErrNum());
		BaseException err(true,"performTransaction: Unknown err detected", emsg.str(), 
								  "BaseException", __FILE__, __LINE__);
		recoverConnection(CapCommunicator::UtlBaseExcept, err, worker, tokenStr);
	}
	BaseException::clearException();
	BaseAbort::SetIdle();
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
Cosmos::CapArea::Pointer CapServant::createRootWorker()
{ // Make a Root worker for the CapServer to register to the local CapFactory.
	return new CapWorker(CapRoute::Node::getRootNode(), 0, "Local");
}

Cosmos::CapArea *CapServant::createNewWorker(unsigned int parentId, const Cosmos::Token &area)
{
	CapWorker *parent(0);
	if (parentId) {
		parent = _workerMap[parentId];
		if (!parent) {
			std::stringstream msg;
			msg<<"Parent WorkerId["<<parentId<<"] not found";
			COSMOS_THROW(ServantCommError, "createNewWorker() parent not found", msg.str());
		}
	}
	CapWorker *worker(parent ? parent->makeArea(area)
					  : new CapWorker(CapRoute::Node::getRootNode(), 0, getSrvId()));
	_workerMap.insert(worker->getWorkerId(), worker);

	if (!parent)
		worker->setAreaName(area);

	return worker;
}

//-------------------------------------------------------------------------
void CapServant::processSetCommand(unsigned int tag, Cosmos::CapArea *worker, const Cosmos::Token &token)
{
	CapCommunicator::SocketData theData;
	int offs(0);

	if (tag & CapCommunicator::SocketData::ArrayMask)
		offs = _socket->readI(' ');

	theData.readData(tag, *_socket.get());
	if (!consumeTag(tag | CapCommunicator::CloseMask)) return;

	switch(tag & CapCommunicator::SocketData::DataTypeMask) {
	case CapCommunicator::SocketData::SingleI : worker->setI (token, theData.valI ()); break;
	case CapCommunicator::SocketData::SingleLL: worker->setLL(token, theData.valLL()); break;
	case CapCommunicator::SocketData::SingleD : worker->setD (token, theData.valD ()); break;
	case CapCommunicator::SocketData::SingleB : worker->setB (token, theData.valB ()); break;
	case CapCommunicator::SocketData::SingleO : worker->setO (token, theData.valO ()); break;
	case CapCommunicator::SocketData::SingleS : worker->setS (token, theData.valS ()); break;
	case CapCommunicator::SocketData::SingleBA: worker->setBA(token, theData.valBA()); break;
	case CapCommunicator::SocketData::ArrayI  : worker->setIarray (token, offs, theData.valIarray());  break;
	case CapCommunicator::SocketData::ArrayLL : worker->setLLarray(token, offs, theData.valLLarray()); break;
	case CapCommunicator::SocketData::ArrayD  : worker->setDarray (token, offs, theData.valDarray());  break;
	case CapCommunicator::SocketData::ArrayB  : worker->setBarray (token, offs, theData.valBarray());  break;
	case CapCommunicator::SocketData::ArrayO  : worker->setOarray (token, offs, theData.valOarray());  break;
	case CapCommunicator::SocketData::ArrayS  : worker->setSarray (token, offs, theData.valSarray());  break;
	case CapCommunicator::SocketData::ArrayBA : worker->setBAarray(token, offs, theData.valBAarray()); break;
	default:
		std::stringstream msg;
		msg<<"Tag type:"<<_socket->tagText();
		COSMOS_THROW(ServantCommError, "processSetCommand() unknown tag", msg.str());
	}
}

//-------------------------------------------------------------------------
void CapServant::processCacheCommand(unsigned int tag, Cosmos::CapArea *worker, const Cosmos::Token &token)
{
	CapCommunicator::SocketData theData;
	int offs(0);

	if (tag & CapCommunicator::SocketData::ArrayMask)
		offs = _socket->readI(' ');

	theData.readData(tag, *_socket.get());
	if (!consumeTag(tag | CapCommunicator::CloseMask)) return;

	switch(tag & CapCommunicator::SocketData::DataTypeMask) {
	case CapCommunicator::SocketData::SingleI : worker->cacheI (token, theData.valI ()); break;
	case CapCommunicator::SocketData::SingleLL: worker->cacheLL(token, theData.valLL()); break;
	case CapCommunicator::SocketData::SingleD : worker->cacheD (token, theData.valD ()); break;
	case CapCommunicator::SocketData::SingleB : worker->cacheB (token, theData.valB ()); break;
	case CapCommunicator::SocketData::SingleO : worker->cacheO (token, theData.valO ()); break;
	case CapCommunicator::SocketData::SingleS : worker->cacheS (token, theData.valS ()); break;
	case CapCommunicator::SocketData::SingleBA: worker->cacheBA(token, theData.valBA()); break;
	case CapCommunicator::SocketData::ArrayI  : worker->cacheIarray (token, offs, theData.valIarray());  break;
	case CapCommunicator::SocketData::ArrayLL : worker->cacheLLarray(token, offs, theData.valLLarray()); break;
	case CapCommunicator::SocketData::ArrayD  : worker->cacheDarray (token, offs, theData.valDarray());  break;
	case CapCommunicator::SocketData::ArrayB  : worker->cacheBarray (token, offs, theData.valBarray());  break;
	case CapCommunicator::SocketData::ArrayO  : worker->cacheOarray (token, offs, theData.valOarray());  break;
	case CapCommunicator::SocketData::ArrayS  : worker->cacheSarray (token, offs, theData.valSarray());  break;
	case CapCommunicator::SocketData::ArrayBA : worker->cacheBAarray(token, offs, theData.valBAarray()); break;
	default:
		std::stringstream msg;
		msg<<"Tag type:"<<_socket->tagText();
		COSMOS_THROW(ServantCommError, "processCacheCommand() unknown tag", msg.str());
	}
}

//-------------------------------------------------------------------------
void CapServant::processValidateCommand(unsigned int tag, Cosmos::CapArea *worker, const Cosmos::Token &token)
{
	CapCommunicator::SocketData theData;
	int offs(0);

	if (tag & CapCommunicator::SocketData::ArrayMask)
		offs = _socket->readI(' ');

	theData.readData(tag, *_socket.get());
	if (!consumeTag(tag | CapCommunicator::CloseMask)) return;

	switch(tag & CapCommunicator::SocketData::DataTypeMask) {
	case CapCommunicator::SocketData::SingleI : worker->validateI (token, theData.valI ()); break;
	case CapCommunicator::SocketData::SingleLL: worker->validateLL(token, theData.valLL()); break;
	case CapCommunicator::SocketData::SingleD : worker->validateD (token, theData.valD ()); break;
	case CapCommunicator::SocketData::SingleB : worker->validateB (token, theData.valB ()); break;
	case CapCommunicator::SocketData::SingleO : worker->validateO (token, theData.valO ()); break;
	case CapCommunicator::SocketData::SingleS : worker->validateS (token, theData.valS ()); break;
	case CapCommunicator::SocketData::SingleBA: worker->validateBA(token, theData.valBA()); break;
	case CapCommunicator::SocketData::ArrayI  : worker->validateIarray (token, offs, theData.valIarray());  break;
	case CapCommunicator::SocketData::ArrayLL : worker->validateLLarray(token, offs, theData.valLLarray()); break;
	case CapCommunicator::SocketData::ArrayD  : worker->validateDarray (token, offs, theData.valDarray());  break;
	case CapCommunicator::SocketData::ArrayB  : worker->validateBarray (token, offs, theData.valBarray());  break;
	case CapCommunicator::SocketData::ArrayO  : worker->validateOarray (token, offs, theData.valOarray());  break;
	case CapCommunicator::SocketData::ArrayS  : worker->validateSarray (token, offs, theData.valSarray());  break;
	case CapCommunicator::SocketData::ArrayBA : worker->validateBAarray(token, offs, theData.valBAarray()); break;
	default:
		std::stringstream msg;
		msg<<"Tag type:"<<_socket->tagText();
		COSMOS_THROW(ServantCommError, "processValidateCommand() unknown tag", msg.str());
	}
}

//-------------------------------------------------------------------------
Cosmos::CapArea::RequestID CapServant::processReadRequest(unsigned int tag, Cosmos::CapArea *worker, const Cosmos::Token &token)
{
	CapCommunicator::SocketData theData;
	int offs(0);
	int len(0);

	if (tag & CapCommunicator::SocketData::ArrayMask) {
		offs = _socket->readI(' ');
		len  = _socket->readI(0);
	}
	if (!consumeTag(tag | CapCommunicator::CloseMask)) return 0;

	CapArea::RequestID id(0);
	switch(tag & CapCommunicator::SocketData::DataTypeMask) {
	case CapCommunicator::SocketData::SingleI : id = worker->requestI (token); break;
	case CapCommunicator::SocketData::SingleLL: id = worker->requestLL(token); break;
	case CapCommunicator::SocketData::SingleD : id = worker->requestD (token); break;
	case CapCommunicator::SocketData::SingleB : id = worker->requestB (token); break;
	case CapCommunicator::SocketData::SingleO : id = worker->requestO (token); break;
	case CapCommunicator::SocketData::SingleS : id = worker->requestS (token); break;
	case CapCommunicator::SocketData::SingleBA: id = worker->requestBA(token); break;
	case CapCommunicator::SocketData::ArrayI  : id = worker->requestIarray (token, offs, len); break;
	case CapCommunicator::SocketData::ArrayLL : id = worker->requestLLarray(token, offs, len); break;
	case CapCommunicator::SocketData::ArrayD  : id = worker->requestDarray (token, offs, len); break;
	case CapCommunicator::SocketData::ArrayB  : id = worker->requestBarray (token, offs, len); break;
	case CapCommunicator::SocketData::ArrayO  : id = worker->requestOarray (token, offs, len); break;
	case CapCommunicator::SocketData::ArrayS  : id = worker->requestSarray (token, offs, len); break;
	case CapCommunicator::SocketData::ArrayBA : id = worker->requestBAarray(token, offs, len); break;
	default:
		std::stringstream msg;
		msg<<"Tag type:"<<_socket->tagText();
		COSMOS_THROW(ServantCommError, "processReadRequest() unknown tag", msg.str());
	}
	return id;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
// Cleanup all current information.
void CapServant::cleanupState(Cosmos::CapArea *worker)
{
	// Dispose any pending data, so next message 
	//  (beginning of) is assured to go as 1 message.
	_sendBuff.disposeData();

	if (worker)					// Clean out any requested data.
		worker->clearRequests();
}

//-------------------------------------------------------------------------
void CapServant::recoverConnection(int exceptionType, Cosmos::BaseException &err, 
								   Cosmos::CapArea *worker, const std::string &curToken)
{
	if (CapWorker::inShutdown() || !_socket->isAlive()) 
		return; // No socket, nothing to recover for this connection.

	std::stringstream emsg;
	if      (_state == Waiting)    emsg<<"Waiting for begining of transaction";
	else if (_state == Syncing)    emsg<<"Performing a connection syncronization";
	else if (_state == ParseWait)  emsg<<"Waiting for completion of an transaction";
	else if (_state == Collecting) emsg<<"Collecting results for transaction";
	else if (_state == Processing) emsg<<"Processing "<<_socket->tagText()<<" for token: "<<curToken;
	else if (_state == Parsing) {
		emsg<<"Parsing current tag "<<_socket->tagText();
		if (!curToken.empty()) emsg<<" for token: "<<curToken;
	}
	else emsg<<"Unexpected CapServer state encountered.";
	err.appendDetail(emsg.str(), true);

	// Sequence to next transaction.
	_socket->establishTimeout(100); // Error recovery only processes available data.
	while ((_socket->readTag()) && // Read valid tags until next open or end of data.
		   (_socket->getTagId() != CapCommunicator::TransactOpen));

	if (_socket->getTagId() == CapCommunicator::TransactOpen)
		_socket->replayTag(); // Assure TransactOpen is held for beginning of next transaction.

	cleanupState(worker); // Rem this disposes the socket data for a clean buffer.

	if (!_socket->isAlive()) return; // If not alive no need for send.

	// Send the exception data.
	_sendStream<<CapCommunicator::encodeTag(CapCommunicator::ExceptionOpen);
	CapCommunicator::SocketData::writeI(_sendStream,(worker?worker->getWorkerId():0),' ');
	CapCommunicator::SocketData::writeI(_sendStream,exceptionType);
	const ErrorDataList &errList(err.getSubErrors());
	for(ErrorDataList::const_iterator itr(errList.begin()); itr != errList.end(); ++itr) {
		_sendStream<<CapCommunicator::encodeTag(CapCommunicator::ExcepDataOpen);
		CapCommunicator::SocketData::writeExceptionData(_sendStream, *itr);
		_sendStream<<CapCommunicator::encodeTag(CapCommunicator::ExcepDataClose);
	}
	// Write the top level last, so is end of list for CapCommunicator.
	_sendStream<<CapCommunicator::encodeTag(CapCommunicator::ExcepDataOpen);
	CapCommunicator::SocketData::writeExceptionData(_sendStream, err.getErrorData());
	_sendStream<<CapCommunicator::encodeTag(CapCommunicator::ExcepDataClose);
	_sendStream<<CapCommunicator::encodeTag(CapCommunicator::ExceptionClose);
	_socket->flushStream(_sendStream); // Done building, push the data out.
}

//------------------------------------------------------------------------
//------------------------------------------------------------------------
CapServant::SocketBuffer::SocketBuffer(Cosmos::CapCommunicator::Socket &s):
	_socket(s)
{
}

CapServant::SocketBuffer::~SocketBuffer()
{
}

int CapServant::SocketBuffer::sync()
{
	ptrdiff_t used = pptr() - pbase();
	if (used > 0)
		_socket.sendBuf(pbase(), used);

	setp(0,0); // Clear the current pointers also.
	return !_socket.isAlive(); // 0 return is good return.
}

std::streambuf::int_type CapServant::SocketBuffer::overflow(std::streambuf::int_type c)
{
	ptrdiff_t used = pptr() - pbase();
	if (used > 0)
		_socket.sendBuf(pbase(), used);

	setp(_buf, &_buf[BufSize]);
	return sputc(c);
}

void CapServant::SocketBuffer::disposeData()
{
	setp(0,0); // Clear buffer without send.
}

//------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CapServant::ReturnResult::~ReturnResult()
{
}

CapServant::ReturnResult::ReturnResult(unsigned int t, Cosmos::CapArea::RequestID c, Cosmos::CapArea::RequestID w): 
	_tag(t), _comRId(c), _wrkRId(w)
{
}

CapServant::ReturnResult::ReturnResult(unsigned int t, Cosmos::CapArea::RequestID c, const Cosmos::Token &h):
	_tag(t), _comRId(c), _helpToken(h)
{
}

CapServant::ReturnResult::ReturnResult(const CapServant::ReturnResult &rhs):
	_tag(rhs._tag), _comRId(rhs._comRId), _wrkRId(rhs._wrkRId), _helpToken(rhs._helpToken) 
{
}

CapServant::ReturnResult &CapServant::ReturnResult::operator=(const CapServant::ReturnResult &rhs)
{
	if (this != &rhs) {
		_tag = rhs._tag; _comRId = rhs._comRId; _wrkRId = rhs._wrkRId; _helpToken = rhs._helpToken; }
	return *this;
}

void CapServant::ReturnResult::appendResult(std::ostream &sender, Cosmos::CapArea *worker)
{
	if (_tag == CapCommunicator::HelpCmdOpen) {
		// Help result (std::string) goes back as a getS result. 
		sender<<CapCommunicator::encodeTag(+CapCommunicator::ReadCmdOpen+CapCommunicator::TransactionData::SingleS);
		CapCommunicator::SocketData::writeI (sender,_comRId,' '); // The ID matches it to the help request.
		CapCommunicator::SocketData::writeS (sender, worker->help(_helpToken));
		sender<<CapCommunicator::encodeTag(+CapCommunicator::ReadCmdClose+CapCommunicator::TransactionData::SingleS);
		return;
	}

	// send the result open tag.
	sender<<CapCommunicator::encodeTag(_tag);

	if      (_tag == CapCommunicator::AreaNameOpen) 
		sender<<worker->getAreaName();

	else {
		// First send back the communicator Id so it can match up the request.
		CapCommunicator::SocketData::writeI(sender,_comRId,' ');

		switch(_tag & CapCommunicator::TransactionData::DataTypeMask) {
		case CapCommunicator::TransactionData::SingleI : { 
			int val;  
			worker->retrieveI (_wrkRId, val); 
			CapCommunicator::SocketData::writeI (sender, val);
			break;
		}
		case CapCommunicator::TransactionData::SingleLL: {
			long64 val;
			worker->retrieveLL(_wrkRId, val); 
			CapCommunicator::SocketData::writeLL(sender, val);
			break;
		}
		case CapCommunicator::TransactionData::SingleD : {
			double val;
			worker->retrieveD (_wrkRId, val); 
			CapCommunicator::SocketData::writeD (sender, val);
			break;
		}
		case CapCommunicator::TransactionData::SingleB : {
			bool val;
			worker->retrieveB (_wrkRId, val);
			CapCommunicator::SocketData::writeB (sender, val);
			break;
		}
		case CapCommunicator::TransactionData::SingleO : {
			unsigned char val;
			worker->retrieveO (_wrkRId, val);
			CapCommunicator::SocketData::writeO (sender, val);
			break;
		}
		case CapCommunicator::TransactionData::SingleS : {
			std::string val;   
			worker->retrieveS (_wrkRId, val); 
			CapCommunicator::SocketData::writeS (sender, val);
			break;
		}
		case CapCommunicator::TransactionData::SingleBA: {
			BitArray val;
			worker->retrieveBA(_wrkRId, val);
			CapCommunicator::SocketData::writeBA(sender, val);
			break;
		}
		case CapCommunicator::TransactionData::ArrayI : {
			ArrayOfInt arr;
			worker->retrieveIarray (_wrkRId, arr);
			CapCommunicator::SocketData::writeAI (sender, arr);
			break;
		}
		case CapCommunicator::TransactionData::ArrayLL: {
			ArrayOfLongLong arr;
			worker->retrieveLLarray(_wrkRId, arr);
			CapCommunicator::SocketData::writeALL(sender, arr);
			break;
		}
		case CapCommunicator::TransactionData::ArrayD : {
			ArrayOfDouble arr;
			worker->retrieveDarray (_wrkRId, arr);
			CapCommunicator::SocketData::writeAD (sender, arr);
			break;
		}
		case CapCommunicator::TransactionData::ArrayB : {
			ArrayOfBool arr;
			worker->retrieveBarray (_wrkRId, arr);
			CapCommunicator::SocketData::writeAB (sender, arr);
			break;
		}
		case CapCommunicator::TransactionData::ArrayO : {
			ArrayOfOctet arr;
			worker->retrieveOarray (_wrkRId, arr);
			CapCommunicator::SocketData::writeAO (sender, arr);
			break;
		}
		case CapCommunicator::TransactionData::ArrayS : {
			ArrayOfString arr;
			worker->retrieveSarray (_wrkRId, arr);
			CapCommunicator::SocketData::writeAS (sender, arr);
			break;
		}
		case CapCommunicator::TransactionData::ArrayBA: {
			ArrayOfBitArray arr;
			worker->retrieveBAarray(_wrkRId, arr);
			CapCommunicator::SocketData::writeABA(sender, arr);
			break;
		}
		default:
			std::stringstream msg;
			msg<<"Tag type:"<<_tag;
			COSMOS_THROW(ServantCommError, "ReturnResult::appendResult() unknown tag", msg.str());
		}
	}
	// Done, send the close tag.
	sender<<CapCommunicator::encodeTag(_tag+CapCommunicator::CloseMask);;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
