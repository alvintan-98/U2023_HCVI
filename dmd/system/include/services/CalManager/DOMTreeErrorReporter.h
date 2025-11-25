
#ifndef __CAL_DOM_TREE_ERROR_REPORTER_H__
#define __CAL_DOM_TREE_ERROR_REPORTER_H__


#include <xercesc/sax/ErrorHandler.hpp>
#include <iostream>


XERCES_CPP_NAMESPACE_USE


namespace CSC {
    namespace DMD {
	namespace CalManager {


	    class DOMTreeErrorReporter : public ErrorHandler
		{
		public:
		    // -----------------------------------------------------------------------
		    //  Constructors and Destructor
		    // -----------------------------------------------------------------------
		    DOMTreeErrorReporter() :
			fSawErrors(false)
			{
			}

		    ~DOMTreeErrorReporter()
			{
			}


		    // -----------------------------------------------------------------------
		    //  Implementation of the error handler interface
		    // -----------------------------------------------------------------------
		    void warning(const SAXParseException& toCatch);

		    void error(const SAXParseException& toCatch);

		    void fatalError(const SAXParseException& toCatch);

		    void resetErrors();

		    // -----------------------------------------------------------------------
		    //  Getter methods
		    // -----------------------------------------------------------------------

		    bool getSawErrors() const;

		    // -----------------------------------------------------------------------
		    //  Private data members
		    //
		    //  fSawErrors
		    //      This is set if we get any errors, and is queryable via a getter
		    //      method. Its used by the main code to suppress output if there are
		    //      errors.
		    // -----------------------------------------------------------------------

		    bool    fSawErrors;

		    std::string getMessage() const { return m_buffer;}
		private:

		    std::string m_buffer;
		};

	    //##ModelId=408FEF2400BD
	    inline bool DOMTreeErrorReporter::getSawErrors() const
		{
		    return fSawErrors;
		}

	} // CalManager
    } // DMD
} // CSC


#endif // __CAL_DOM_TREE_ERROR_REPORTER_H__1
