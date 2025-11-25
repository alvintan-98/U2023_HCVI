//****************************************************************************
//
//   File Name: CSCJobInterface.h 
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2004, 2005, 2006
//
//   Description:   CSCJobInterface class exposes the user to Job APIs. 
//                 
//-----------------------------------------------------------------------------
//=============================================================================


#ifndef __CSCJOBINTERFACE_H__
#define __CSCJOBINTERFACE_H__

#include <string>
#include <vector>

/**
 Description: 
 \n The Job interface class defines the interfaces allowing the user to access the Job API's.
 It is a pure abstract interface class which will be exposed and included at the end
 user's test program to allow access to the Job API's.
*/
class CSCJobInterface
{
public:
    virtual ~CSCJobInterface() {}
 
    /**
    Save STIL data to specified file
    \par Synopsis cscExec->Job()->saveSTIL(const std::vector<std::string>& keyBlockName, const std::string& fileName)
	\param[in] keyBlockName vector of strings \<stilKey\>::\<blockName\>
	\n The following are legal values of stilKey:
	\arg Spec
	\arg Category
	\arg Selector
	\arg Signals
	\arg SignalGroups
	\arg APGSteering
	\arg DCLevels
	\arg Timing
	\arg PatternBurst
	\arg PatternExec
	\arg Include
	\arg ScanChain
	\arg Pattern
    \param[in] fileName the stil file name with extension ".stil"
    \return void 
	\n Note: User will be responsible for the order of blocks and included files.
    \par Example
    \code
	std::vector<std::string> keyBlockName;
	keyBlockName.push_back("Include::mySignal.stil");
	keyBlockName.push_back("Spec::tmode_spec");
	keyBlockName.push_back("Timing::myTiming");
	std::string fileName = "testSTILFile.stil";
        cscExec->Job()->saveSTIL(keyBlockName, fileName);
    \endcode
    */
    virtual void saveSTIL(const std::vector<std::string>& keyBlockName,const std::string &fileName) = 0;

    /**
    Save RTOL data to original or specified directory for specified site
    \par Synopsis cscExec->Job()->saveJobImage(const std::string &directoryPath)
    \param[in] directoryPath the directory where saved RTOL files are.
    \return void 
	\n Note: A site must first be enabled and set to be active before call this API 
    \par Example
    \code
    // Activate site 0
    std::vector<unsigned long> siteList;
    if cscExec->Sites()->getStatus(0) != DISABLED)
        siteList.push_back(0);
    cscExec->Sites()->setActive(siteList);
    std::string directoryPath = "/functionalTest/RTOLData";
    cscExec->Job()->saveJobImage(directoryPath);
    \endcode
    */
    virtual void saveJobImage(const std::string &directoryPath) = 0;

    /**
    Returns the job directory path.
    \par Synopsis cscExec->Job()->getJobDirectory()
    \return the job directory path.
    \par Example
    \code
    std::string jobDirectory = cscExec->Job()->getJobDirectory();
    \endcode
    */
	virtual std::string getJobDirectory()const = 0;

    /**
    Returns the rtol directory path.
    \par Synopsis cscExec->Job()->getRTOLDirectory()
    \return the rtol directory path.
    \par Example
    \code
    std::string rtolDirectory = cscExec->Job()->getRTOLDirectory();
    \endcode
    */
	virtual std::string getRTOLDirectory()const = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
	/**
	Sets the name of the test flow to execute in user_main().
	\par Synopsis cscExec->Job()->setUserMainTestFlowName(const std::string& name)
	\param[in] name: The user_main() test flow name.
	\return void
	\pre Default Conditions: None.  No name is set.
	*/ 
	virtual void setUserMainTestFlowName(const std::string& name) = 0;

    /**
    Returns the name of the test flow to execute in user_main().
    \par Synopsis cscExec->Job()->getUserMainTestFlowName()
    \return the user_main() test flow name.
	*/
	virtual std::string getUserMainTestFlowName() const = 0;

	/**
	Sets the name of the test flow to execute in user_load().
	\par Synopsis cscExec->Job()->setUserLoadTestFlowName(const std::string& name)
	\param[in] name: The user_load() test flow name.
	\return void
	\pre Default Conditions: None.  No name is set.
	*/ 
	virtual void setUserLoadTestFlowName(const std::string& name) = 0;

    /**
    Returns the name of the test flow to execute in user_load().
    \par Synopsis cscExec->Job()->getUserLoadTestFlowName()
    \return the user_load() test flow name.
	*/
	virtual std::string getUserLoadTestFlowName() const = 0;

	/**
	Sets the name of the test flow to execute in user_unload().
	\par Synopsis cscExec->Job()->setUserUnloadTestFlowName(const std::string& name)
	\param[in] name: The user_unload() test flow name.
	\return void
	\pre Default Conditions: None.  No name is set.
	*/ 
	virtual void setUserUnloadTestFlowName(const std::string& name) = 0;

    /**
    Returns the name of the test flow to execute in user_unload().
    \par Synopsis cscExec->Job()->getUserUnloadTestFlowName()
    \return the user_unload() test flow name.
	*/
	virtual std::string getUserUnloadTestFlowName() const = 0;

	/**
	Sets the name of the test flow to execute in user_sot().
	\par Synopsis cscExec->Job()->setUserSOTTestFlowName(const std::string& name)
	\param[in] name: The user_sot() test flow name.
	\return void
	\pre Default Conditions: None.  No name is set.
	*/ 
	virtual void setUserSOTTestFlowName(const std::string& name) = 0;

    /**
    Returns the name of the test flow to execute in user_sot().
    \par Synopsis cscExec->Job()->getUserSOTTestFlowName()
    \return the user_sot() test flow name.
	*/
	virtual std::string getUserSOTTestFlowName() const = 0;

	/**
	Sets the name of the test flow to execute in user_eot().
	\par Synopsis cscExec->Job()->setUserEOTTestFlowName(const std::string& name)
	\param[in] name: The user_eot() test flow name.
	\return void
	\pre Default Conditions: None.  No name is set.
	*/ 
	virtual void setUserEOTTestFlowName(const std::string& name) = 0;

    /**
    Returns the name of the test flow to execute in user_eot().
    \par Synopsis cscExec->Job()->getUserEOTTestFlowName()
    \return the user_eot() test flow name.
	*/
	virtual std::string getUserEOTTestFlowName() const = 0;

	/**
	Sets the name of the test flow to execute in user_eos().
	\par Synopsis cscExec->Job()->setUserEOSTestFlowName(const std::string& name)
	\param[in] name: The user_eos() test flow name.
	\return void
	\pre Default Conditions: None.  No name is set.
	*/ 
	virtual void setUserEOSTestFlowName(const std::string& name) = 0;

    /**
    Returns the name of the test flow to execute in user_eos().
    \par Synopsis cscExec->Job()->getUserEOSTestFlowName()
    \return the user_eos() test flow name.
	*/
	virtual std::string getUserEOSTestFlowName() const = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
};


#endif // __CSCJOBINTERFACE_H__





