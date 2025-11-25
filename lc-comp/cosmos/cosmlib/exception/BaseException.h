/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*!
 * @class LTXC::Cosmos::BaseException
 * @brief The LTXC base exception class supporting usage in a multi-thread environment.
 *
 *  All system exception classes should inherit directly or indirectly from this class.
 *
 *  Supports multi-threading in that exception can be cloned from
 *   generation thread and can be re-thrown in the handling thread.
 *   Errors can also be built up in the throwing process, resulting 
 *   in a error hierarchy which establishes the full context and reasons
 *   behind an exception.
 *
 *  class ErrorData
 *    an concrete error data container class
 *
 *	class BaseException : public std::exception
 *    the Cosmos exception class, containing:
 *       a top-level ErrorData container.
 *          and a list of nested ErrorData's.
 *     can be duplicated for rethrowing across threads.
 *
 *     As in: Duplicate exception (using new()) so that the duplication can be stored.
 *         Since an exception cannot be thrown from one thread to another thread, 
 *         duplication is needed. For example, a worker thread catchs exception, calls
 *         duplicate() method, and stores it in a class data member. The main
 *         thread gets the stored exception from the class data member and then
 *         re-throw it using reThrow() method.
 *
 *         Here is the example code of usage:
 * @verbatim
 *         1. Worker thread code:
 *               try {
 *                   ...
 *               } 
 *               catch (BaseException& err) {
 *                   saveException(err.duplicate()); // store the duplicated exception
 *               }
 *               BaseException::clearException();
 *
 *         2. Main thread code:
 *               // Get exception stored from the worker thread.
 *               // Make sure to use unique_ptr here to guarantee that exception is deleted
 *               // when out of scope.
 *               std::unique_ptr <BaseException> err(getException());
 *               if (err.get() != NULL) {
 *                   err->reThrow(); // re-throw exception on this current thread
 *               }
 * @endverbatim
 * @sa LTXC::Cosmos::ErrorData
 * @{
 * @ingroup CosmLib
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <string>
#include <list>

namespace LTXC
{ 
	namespace Cosmos {

		//-----------------------------------------------------------------------------
		/** @class LTXC::Cosmos::ErrorData
		 ** @brief BaseException container with details about a single error.
		 **
		 ** A simple container of exception data and const accessor methods.
		 **
		 ** This data is used for an exception itself and also for any sub-errors
		 ** it contains.
		 **
		 ** @sa LTXC::Cosmos::BaseException
		 **/
		class ErrorData {

			std::string _exceptionName;
			std::string _summary;
			std::string _detail;
			std::string _fileName;
			unsigned int _lineNum;

			bool _internal;

		public:
			ErrorData(bool internal //! Flag set to true for "internal" (not user) errors
					  , const std::string &summary //! One-sentence summary of the error.
					  , const std::string &detail //! Detailed string describing all about the error.
					  , const std::string &exceptionName //! String with the exception name 
					  , const char *fileName //! File name where the error occurred.
					  , unsigned int lineNum //! Line number where the error occurred
					  );

			//! Explicit copy constructor
			ErrorData(const ErrorData&);

			//! Destructor is fully automatic.
			~ErrorData() {}

			//! Flag set to true for "internal" (not user) errors
			bool isInternal()               const { return _internal; }

			//! String with the exception name 
			const std::string &getType()    const { return _exceptionName; }

			//! One-sentence summary of the error.
			const std::string &getSummary() const { return _summary; }

			//! Detailed string describing all about the error.
			const std::string &getDetail()  const { return _detail; }

			// Raw file/line access, usefull when translating to other conventions.
			//! File name where the error occurred.
			const std::string &fileName()   const { return _fileName; }

			//! Line number where the error occurred
			unsigned int       lineNum()    const { return _lineNum; }

			//-------------------------------------------------------------------------
			//! Get a string describing the location of the error.  Returns 'filename:lineno'
			const std::string where() const;

			//! Get the full formatted description of the error (required for any std::exception subclass).
			const std::string what(bool isSubError = false) const;

			//! Logical equality operator
			bool operator == (const ErrorData &rhs) const;

			//! Change the summary string
			void setSummary(const std::string &summary);
			//! Add to the start of the detail string
			void prependDetail(const std::string &moreDetail, bool placeOnNewLine);
			//! Add to the end of the detail string
			void appendDetail(const std::string &moreDetail, bool placeOnNewLine);

			void setWhere(const char *fname, unsigned int lnum);

            //! Change the internal flag of the error
            void setInternal(bool isInternal);

			//! Retrieve the system error description for the errnum value.
			static std::string getSysErrNumString(int errNum);

			//! Get stack trace of current position. Truncate bottom# calls (including this call[1] and clib method[0])
			static void getStackTrace(std::ostream&, const char *header="", int trunc=3);            

			///@cond DoNotProcess
			static void markTraceItem(const std::string&,int);
			static std::string makeDetail(const std::string &summary, const std::string &detail);
			///@endcond

		private: //! Assignment is not allowed.
			ErrorData &operator=(const ErrorData&);
		};
		//! A list of errors
		typedef std::list<ErrorData> ErrorDataList;

		//-----------------------------------------------------------------------------
		class BaseException : public std::exception {
		protected:

			ErrorData _errorData; // Data about the exception
			ErrorDataList _subErrors; // List of sub-errors.

			mutable std::string _whatStr;  // Temporary storage for the string returned by what()
			mutable std::string _whereStr; // Temporary storage for the string returned by where()

			void startException();

		public:
			BaseException(bool internal //! Flag set to true for "internal" (not user) errors
						  , const std::string &summary //! One-sentence summary of the error.
						  , const std::string &detail //! Detailed string describing all about the error.
						  , const std::string &exceptionName //! String with the exception name 
						  , const char *fileName //! File name where the error occurred.
						  , unsigned int lineNum //! Line number where the error occurred
						  );

			//! Alternate constructor from an ErrorData object
			BaseException(const ErrorData &errorData);

			//! Explicit copy constructor 
			BaseException(const BaseException&);
			
			//! A virtual destructor is needed because this is a base class.
			virtual ~BaseException() throw() {}

			//-------------------------------------------------------------------------
			//! Get throwers exception message.  (aka 'what()' from std::exception)
			/*! 
			 * Create a complete formatted string describing the exception,
			 * including all the sub-errors.
			 *
			 * This is an override of the base-class method in std::exception.
			 */
			virtual const char *what() const throw();

			//! Change the summary string
			void setSummary(const std::string &summary);

            //! Change the internal flag of the error
            void setInternal(bool isInternal);

			//! Add to the start of the detail string
			void prependDetail(const std::string &moreDetail, bool placeOnNewLine);

			//! Add to the end of the detail string
			void appendDetail(const std::string &moreDetail, bool placeOnNewLine);

			//-------------------------------------------------------------------------
			//! Get thrower's filename and line number.  Returns 'filename:lineno'
			virtual const char *where(void) const;

			//! Append a sub-error
			void appendSubError(const ErrorData &errorData);

			//! Append a list of sub-errors
			void appendSubErrors(const ErrorDataList &errorDataList);

			//! Get the data for the main exception
			const ErrorData& getErrorData() const;

			//! Shortcut method to get the exception name (type)
			const char *name() const;

			//! Get the list of sub-errors
			const ErrorDataList& getSubErrors() const;

			//! Duplicate exception (using new()) so that the error can be stored / rethrown in another thread.
			virtual BaseException * duplicate();
			
			//! Re-throw exception on current thread. See duplicate() for more details.
			virtual void reThrow();

			static void defineProductName(const std::string&);
			static const std::string &getDefinedProductName();

			// Perform any needed exception cleanup for the OS type.
			//  To be called outside the catch statements.
            //  If performed in a cleanup operation, abort checks are skipped.
			static void clearException(bool skipAbortCheck=false);

		private: //! Exception assignment is not allowed.
			BaseException &operator=(const BaseException&);
		};
	}
} // End namespace declaration

//-----------------------------------------------------------------------------
/** @def COSMOS_DEFINE_EXCEPTION 
 **  A convenience macro for defining exceptions classes derived
 **  from LTXC::Cosmos::BaseException.
 **/
//-----------------------------------------------------------------------------
#define COSMOS_DEFINE_EXCEPTION(derivedClass,baseClass) \
	class derivedClass: public baseClass \
	{ \
	public: \
		derivedClass(bool internal, \
					 const std::string &summary, \
					 const std::string &detail, \
		             const std::string &exceptionName, \
		             const char *fileName, unsigned int lineNum) \
			: baseClass(internal,summary,detail,exceptionName,fileName,lineNum) \
		{ \
		} \
		derivedClass(const LTXC::Cosmos::ErrorData &e) : baseClass(e) {} \
		derivedClass(const derivedClass &d) : baseClass(d) {} \
		virtual ~derivedClass() throw() {} \
		virtual BaseException* duplicate() { return new derivedClass(*this); } \
		virtual void reThrow() { startException(); throw *this; } /* throw DERIVED exception */ \
	private: \
		derivedClass &operator=(const derivedClass&); \
	};

/** @} */
