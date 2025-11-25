/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include <sstream>
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/time/CpuTickTime.h"
#include "Abort.h"

#include <cstring> // Compatibility with GCC 4.3 and higher (Centos 6)
#include <execinfo.h> // backtrace support for SegV/SegBus error trace.
#include <malloc.h>
#include <signal.h>

using namespace LTXC;
using Cosmos::ErrorData;
using Cosmos::BaseException;

namespace
{
	std::string _productName("Cosmos");

    //************************************************************************
    // Capture time of shutdown items to help ID intermittent shutdown issues.
    class MarkInfo {
        Cosmos::CpuTickTime _mark;
        std::string _name;
        int         _id;
    public:
        ~MarkInfo() {}
        MarkInfo(const std::string &n, int i): _name(n), _id(i) {}
        MarkInfo(const MarkInfo &rhs): _mark(rhs._mark), _name(rhs._name), _id(rhs._id) {}
        MarkInfo &operator=(const MarkInfo &rhs) {
            if (&rhs != this) {
                _mark = rhs._mark;
                _name = rhs._name;
                _id   = rhs._id;
            }
            return *this;
        }

        void print(std::ostream &ostr, const Cosmos::CpuTickTime &ref) {
            ostr<<", "<<_name;
            if (_id != 0) ostr<<_id;
            ostr<<":"<<Cosmos::SecondsValue(ref.time(_mark));
        }
    };
    Cosmos::Mutex _markMu;
    std::vector<MarkInfo> _markTbl;

    Cosmos::CpuTickTime _lastExceptTime(0);
    Cosmos::CpuTickTime _lastClearTime(0);
    //************************************************************************

	//----------------------------------------------------------------------
	/**
	 * Place to put a breakpoint if you want to catch an exception.
	 *
	 * If you want to catch an exception at the base class creation
	 * (which is the lowest place in the exception throwing process
	 * that you could reasonably want to stop), then set a breakpoint
	 * here at cosmos_stop_here.  In dbx, say 'stop in cosmos_stop_here',
	 * then you can step back out of the exception creation and see exactly
	 * where the exception was thrown from, and what classes it made,
	 * and all that useful stuff.
	 */
	//----------------------------------------------------------------------
	void cosmos_stop_here(void)
	{
		// put a breakpoint here if you want to stop during exception throwing
	}
}

// Constructor for ErrorData
ErrorData::ErrorData(bool internal,
					 const std::string &summary,
					 const std::string &detail, 
					 const std::string &exceptionName,
					 const char *fileName, unsigned int lineNum) :
	_exceptionName(exceptionName),
	_summary(summary),
	_detail(detail),
	_fileName(fileName),
	_lineNum(lineNum),
	_internal(internal)
{
	if (fileName == NULL) fileName = "";
	// Remove the scope from the exception name
	int scopePos = _exceptionName.rfind("::");
	if (scopePos >= 0) { 
		_exceptionName.erase(0,scopePos+2); 
	}
}

// Copy constructor for Error Data
ErrorData::ErrorData(const ErrorData &rhs) : 
	_exceptionName(rhs._exceptionName),
	_summary(rhs._summary),
	_detail(rhs._detail),
	_fileName(rhs._fileName),
	_lineNum(rhs._lineNum),
	_internal(rhs._internal)
{
}

// Test if two ErrorData objects are identical
bool ErrorData::operator == (const ErrorData &rhs) const
{
	return ((_internal      == rhs._internal) &&
		    (_lineNum       == rhs._lineNum)  &&
		    (_fileName      == rhs._fileName) &&
		    (_summary       == rhs._summary)  &&
		    (_detail        == rhs._detail)   &&
		    (_exceptionName == rhs._exceptionName));
}

void ErrorData::setWhere(const char *fname, unsigned int lnum)
{
	if (!fname) return;
	_fileName = fname;
	_lineNum  = lnum;
}

//----------------------------------------------------------------------
/**
 *  Change the exception's summary string.
 */
//----------------------------------------------------------------------
void ErrorData::setSummary(const std::string &summary)
{
	_summary = summary;
}

//----------------------------------------------------------------------
/**
 *  Change the internal flag. Used if the error is found to be a possible user error after construction.
 */
//----------------------------------------------------------------------
void ErrorData::setInternal(bool isInternal)
{
    _internal = isInternal;
}

//----------------------------------------------------------------------
/**
 *  Add extra detail to the start of the exception message.
 */
//----------------------------------------------------------------------
void ErrorData::prependDetail(const std::string &moreDetail, bool placeOnNewLine)
{
	if (placeOnNewLine) {
		unsigned int len = moreDetail.size();
		if ( (len > 0) && (moreDetail[len-1] != '\n') ) {
			_detail.insert(0, "\n");
		}
	}
	_detail.insert(0, moreDetail);
}

//----------------------------------------------------------------------
/**
 *  Add extra detail to the end of the exception message.
 */
//----------------------------------------------------------------------
void ErrorData::appendDetail(const std::string &moreDetail, bool placeOnNewLine)
{
	if (placeOnNewLine) {
		unsigned int len = _detail.size();
		if ( (len > 0) && (_detail[len-1] != '\n') ) {
			_detail.push_back('\n');
		}
	}
	_detail.append(moreDetail);
}

//----------------------------------------------------------------------
/**
 * Return a string describing the location of the error
 */
//----------------------------------------------------------------------
const std::string ErrorData::where(void) const
{
	std::ostringstream str;
	str<<_fileName<<':'<<_lineNum;
	return str.str();
}

//----------------------------------------------------------------------
/**
 * Return a formatted string describing the error
 *
 *@param isSubError true if this is being called for a sub-error
 */
//----------------------------------------------------------------------
const std::string ErrorData::what(bool isSubError) const

{
	// NOTE: this algorithm should match the ones in Basic/Fatal
	//  (C++, Python, .. versions):

	std::ostringstream str;
	if (_internal) {
		str << "An internal "<<_productName<<" error has occurred";
		if (_detail == _summary) str << ". ";
		else str << ": " << _summary << std::endl;
		str << "Please stop tester operation immediately and report the following information to Cohu Service Group:" << std::endl;
		str << "Exception (" << _exceptionName + ")";
		std::string whereStr = where();
		if ( !whereStr.empty() ) {
			str << " at " << whereStr;
		}
		str << std::endl;
		str << _detail;
	}
	else {
		if (_detail == _summary) {
			// Special compatibility case for old exceptions with only one message
			str << "ERROR (" << _exceptionName << "): " << _summary;
		}
		else {
			if ( !isSubError ) {
				str << "ERROR: " << _summary << std::endl;
				str << "Full error description:" << std::endl;
			}
			str << "ERROR (" << _exceptionName << "): " << _detail;
		}
	}
	return str.str();
}

//----------------------------------------------------------------------
/**
 * Utility static method to construct the detail string. This is also used
 * when a Corba Basic or Fatal error is constructed.
 */
//----------------------------------------------------------------------
std::string ErrorData::makeDetail(const std::string &summary, const std::string &detail)
{
	// Ideally the summary and detail should be kept entirely separate and only
	// combined when the final formatted string is created for output. However
	// a lot of existing user code prints the "msg" field of the Corba Basic
	// and Fatal exception classes directly, so we include the summary as part
	// of the detail string as well as storing it separately.
	// Note: this algorithm must match the code in Basic.java.
	std::string fullDetail(summary);
	if ( !detail.empty() ) {
		unsigned int len = summary.size();
		if ( (len > 0) && (summary[len-1] != '\n') ) {
			fullDetail.push_back('\n');
		}
		fullDetail.append(detail);
	}
	return fullDetail;
}

std::string ErrorData::getSysErrNumString(int errNum) {
	std::stringstream msg;
        char szError[1024];
	char *estr(strerror_r(errNum, szError, 1024));
	if (!estr) msg<<"unknown errno["<<errNum<<"]";
	else msg<<estr;
	return msg.str();
}

//! Get stack trace of current position. Truncate bottom# calls (including this call[1] and clib method[0])
void ErrorData::getStackTrace(std::ostream &ostr, const char *offs, int trunc)
{
	stack_t stkState;
	memset(&stkState,0,sizeof(stkState));
	sigaltstack(0, &stkState);

    CpuTickTime currTime;
    ostr<<offs<<"TraceTime:"<<currTime.count();
    {
        Mutex::Lock lock(_markMu);
        for(unsigned int i(0); i<_markTbl.size(); ++i)
            _markTbl[i].print(ostr, currTime);
    }
    if (_lastExceptTime.count() != 0) ostr<<", lastExc:" <<SecondsValue(currTime.time(_lastExceptTime));
    if (_lastClearTime.count()  != 0) ostr<<", lastClr:" <<SecondsValue(currTime.time(_lastClearTime));
    offs=", ";
	if (stkState.ss_flags & SS_ONSTACK) {
		ostr<<offs<<"On SignalStack";
		offs = ", ";
	}
	const int bufferSize = 32; // Get limited stack trace.
	void *backtraceBuffer[bufferSize];
	int size(backtrace(backtraceBuffer, bufferSize));
	const char *sep="StackTrace:\n  ";
	char **buffer(backtrace_symbols(backtraceBuffer, size));
	for(int i((trunc<0)?0:trunc); i < size; ++i, sep="\n  ", offs="")  // Skip handler and this trace method.
		ostr<<offs<<sep<<buffer[i];
	free(buffer);
}

void ErrorData::markTraceItem(const std::string &name, int id) 
{
    Mutex::Lock lock(_markMu);
    _markTbl.push_back(MarkInfo(name,id));
}

void BaseException::defineProductName(const std::string &pname)
{
	_productName = pname;
}

const std::string &BaseException::getDefinedProductName()
{
	return _productName;
}

//----------------------------------------------------------------------
/**
 * The constructor for the base exception class.
 *
 * see the header files for much more information.
 */
//----------------------------------------------------------------------
BaseException::BaseException(bool internal,
							 const std::string &summary,
							 const std::string &detail, 
							 const std::string &exceptionName,
							 const char *fileName, unsigned int lineNum) :
	_errorData(internal, summary, ErrorData::makeDetail(summary, detail), exceptionName, fileName, lineNum)
{
	startException(); // Disable thread cancelation.
	cosmos_stop_here();
}


//----------------------------------------------------------------------
/**
 * Alternate constructor for the base exception class.
 */
//----------------------------------------------------------------------
BaseException::BaseException(const ErrorData &errorData)
	: _errorData(errorData)
{
}

//----------------------------------------------------------------------
/**
 * The base exception copy constructor.  My, what a surprise.
 *
 * see the header files for much more information.
 */
//----------------------------------------------------------------------
BaseException::BaseException(const BaseException &rhs)
	: std::exception(rhs),
	  _errorData(rhs._errorData),
	  _subErrors(rhs._subErrors) // Note: deep copy
{
}

//----------------------------------------------------------------------
/**
 * Return the 'what' string (don't blame me, that's what std::exception says)
 *
 * Yes, 'what' is a stupid name for the explanation of the exception
 * information, but that's what you get (pun intended) when you 
 * decide that your exception must not only inherit from std::exception
 * but also mimic it exactly.  This design accident should be reviewed
 * by the EH group and perhaps changed.
 */
//----------------------------------------------------------------------
const char * BaseException::what() const throw()
{
	_whatStr = _errorData.what();

	if ( !_subErrors.empty() ) {
		ErrorDataList::const_iterator itr;
		for (itr = _subErrors.begin(); itr != _subErrors.end(); ++itr) {
			_whatStr.append("\n\n");
			_whatStr.append(itr->what(true));
		}
		_whatStr.append("\n");
	}
	return _whatStr.c_str();
}

//----------------------------------------------------------------------
/**
 * Tell what line the exception was thrown from
 *
 * see the header files for much more information.
 */
//----------------------------------------------------------------------
const char *  BaseException::where(void) const
{
	_whereStr = _errorData.where();
	return _whereStr.c_str();
}

//----------------------------------------------------------------------
/**
 *  Change the exception's summary string.
 */
//----------------------------------------------------------------------
void BaseException::setSummary(const std::string &summary)
{
	_errorData.setSummary(summary);
	// The summary is also always included as part of the detail (see makeDetail)
	_errorData.prependDetail(summary, true);
}

//----------------------------------------------------------------------
/**
 *  Change the internal flag. Used if the error is found to be a possible user error after construction.
 */
//----------------------------------------------------------------------
void BaseException::setInternal(bool isInternal)
{
    _errorData.setInternal(isInternal);
}

//----------------------------------------------------------------------
/**
 *  Add extra detail to the start of the exception message.
 */
//----------------------------------------------------------------------
void BaseException::prependDetail(const std::string &moreDetail, bool placeOnNewLine)
{
	_errorData.prependDetail(moreDetail, placeOnNewLine);
}

//----------------------------------------------------------------------
/**
 *  Add extra detail to the end of the exception message.
 */
//----------------------------------------------------------------------
void BaseException::appendDetail(const std::string &moreDetail, bool placeOnNewLine)
{
	_errorData.appendDetail(moreDetail, placeOnNewLine);
}

//----------------------------------------------------------------------
/**
 *  Add a sub-error to the end of the sub-error list.
 */
//----------------------------------------------------------------------
void BaseException::appendSubError(const ErrorData &errorData)
{
	_subErrors.push_back(errorData);
}

//----------------------------------------------------------------------
/**
 *  Add multiple sub-errors to the end of the sub-error list.
 */
//----------------------------------------------------------------------
void BaseException::appendSubErrors(const Cosmos::ErrorDataList &errorDataList)
{
	_subErrors.insert(_subErrors.end(), errorDataList.begin(), errorDataList.end());
}

//----------------------------------------------------------------------
/**
 *  Get read-only access to the data for the exception.
 *
 *  @return a reference to the error data for the main exception
 */
//----------------------------------------------------------------------
const ErrorData& BaseException::getErrorData() const
{
	return _errorData;
}

//----------------------------------------------------------------------
/**
 *  Get the name (type) of the exception.
 *  This is a shortcut for getErrorData().getType().
 *  It is provided for compatibility with old code.
 *
 *  @return the exception name
 */
//----------------------------------------------------------------------
const char *BaseException::name() const
{
	return _errorData.getType().c_str();
}

//----------------------------------------------------------------------
/**
 *  Get read-only access to the data for the sub-errors.
 *  These are things like block loading or validation errors, where a
 *  number of issues are collected in one operation and thrown as a
 *  single exception at the end.
 *
 *  @return a reference to the list of error data objects for the sub-errors
 */
//----------------------------------------------------------------------
const Cosmos::ErrorDataList &BaseException::getSubErrors() const
{
	return _subErrors;
}

//----------------------------------------------------------------------
/** Duplicate exception (using new()) so that the duplication can be stored.
 * Since an exception cannot be thrown from one thread to another thread, 
 *  this method is needed. For example, a worker thread catchs exception, calls
 *  duplicate() method, and stores it in a class data member. The main
 *  thread gets the stored exception from the class data member and then
 *  re-throw it using reThrow() method.
 *
 *  Here is the example code of usage:
 *  1. Worker thread code:
 *    try {
 *      ...
 *    } catch (BaseException& err) {
 *      setException(err.duplicate()); // store the duplicated exception
 *    }
 *  2. Main thread code:
 *    // Get exception stored from the worker thread.
 *    // Make sure to use unique_ptr here to guarantee that exception is deleted
 *    // when out of scope.
 *    std::unique_ptr <BaseException> err(getException());
 *    if (err.get() != NULL) {
 *      err.get()->reThrow(); // re-throw exception on this current thread
 *    }
 */
//----------------------------------------------------------------------
BaseException * BaseException::duplicate()
{
	return new BaseException(*this);
}

//----------------------------------------------------------------------
/**
 * Re-throw exception on current thread. See duplicate() for more details.
 */
//----------------------------------------------------------------------
void BaseException::reThrow()
{
	startException(); // Disable thread cancelation.
	throw *this;
}

void BaseException::startException()
{
    _lastExceptTime.tag();
	BasicThread::disableCancelation(); // Disable thread cancelation while in an exception.
}

void BaseException::clearException(bool skipAbortCheck)
{
    //??_lastClearTime.tag();
    BasicThread::enableCancelation(); // Re-enble the thread cancel state.
    if (skipAbortCheck) return;
	// Also check for an abort being active.
    COSMOS_ABORT_CHECK("Cosmos::BaseException", "clearingExceptions cancelation request.");
}

//----------------------------------------------------------------------
