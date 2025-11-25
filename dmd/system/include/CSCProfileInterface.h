#ifndef _CSC_PROFILE_INTERFACE_H_

#include <string>

class CSCProfileInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
	virtual ~CSCProfileInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

	/**
	Sets the profiling mode. The modes can be OR'ed together to enable
	multiple profiling types.
	\par Synopsis cscExec->Profile()->setMode(const unsigned int mode)
	\param[in] mode Profiling mode
	\arg PROFILE_OFF Turns off all profiling
	\arg PROFILE_FLOWS Profile flows
	\arg PROFILE_NODES Profile flow nodes
	\arg PROFILE_OBJECTS Profile test objects
	\arg PROFILE_USER Profile user measurements
	\arg PROFILE_ALL Prifle all types
	\return void
	\pre Default Conditions: mode = PROFILE_OFF
	*/ 
	virtual void setMode(const unsigned int mode) = 0;

	/**
	Returns the profiling mode. Use this API to retrieve the current profile
	mode. The mode returned can be a combination of multiple profile types.
	\par Synopsis cscExec->Profile()->->getMode()
	\return unsigned int - enabled profile mode(s). 
	\pre Default Conditions: mode = PROFILE_OFF
	*/
	virtual unsigned int getMode() const = 0;

	/**
	Add a user profile measurment to the profile data queue. User measurements
	are only displayed when the mode PROFILE_USER is enabled.
	\par Synopsis cscExec->Profile()->addMeasurement()
	\param[in] description Brief description of the measurment
	\param[in] measurement The measurement in seconds.
	\return void
	*/
	virtual void addMeasurement(const std::string& description,
	  const double measurement = 0.0) = 0;

	/**
	Flushes the profile data queue.  Profile measurements are queued during
	device testing.  This function will flush all profile data in the queue to
	std:cout and the profile data file if opened.  This function has no effect
	except during device testing.
	\par Synopsis cscExec->Profile()->flushQueue()
	\return void
	*/ 
	virtual void flushQueue() = 0;

	/**
	Enables the queuing of profiling measurement during device testing so that		the profile data is flushed just before end-of-test (EOT) handling. In
	this way, a formatted profiling summary is generated after any user
	output and any real-time datalog.
	\par Synopsis cscExec->Profile()->enableQueue()
	\return void
	\pre	Default Conditions: Queing is enabled.
	*/ 
	virtual void enableQueue() = 0;

	/**
	Disables the queuing of profiling measurements during device testing.  When
	queing is disabled, profile meausements are sent directly to std::cout
	(and profile data file if opened). Measurements are not formatted and
	will be interspersed with any user output and real-time datalog.
	\par Synopsis cscExec->Profile()->disableQueue()
	\return void
	\pre	Default Conditions: Queing is enabled.
	*/ 
	virtual void disableQueue() = 0;

	/**
	Returns the profile queue mode.
	\par Synopsis cscExec->Profile()->getQueueMode()
	\retval true queue enabled
	\retval false queue disabled
	*/
	virtual bool getQueueMode() const = 0;

	/**
	Open a file in which to write the profiling data.  Only one profile data
	file can be open at a time. Therefore, if a file is already open,
	openFile() will close that file before opening the new one.
	\par Synopsis cscExec->Profile()->openFile(const std::string& path)
	\param[in] path Profile data filename to open
	\return void
	\see closeFile()
	*/
	virtual void openFile(const std::string& path) = 0;

	/**
	Closes the profile data file if it is open.
	\par Synopsis cscExec->Profile()->closeFile()
	\return void
	\see openFile()
	*/
	virtual void closeFile() = 0;
};

#define  _CSC_PROFILE_INTERFACE_H_
#endif //_CSC_PROFILE_INTERFACE_H_
