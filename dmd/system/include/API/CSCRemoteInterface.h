#ifndef  _CSC_REMOTE_INTERFACE_H_

#include <map>
#include <string>
#include <vector>
#include <time.h>
#include "CSCRemoteTypes.h"
#include "CSCDatalog.h"
#include "system/include/cscDatalog/CSCDatalogParametricTestRecord.h"
#include "CscDmdApi.h"

namespace CSC {
namespace Remote {

class Interface
{
public:
	Interface();
	virtual ~Interface();

	/////////////////////////////////////////////////////////////////////////
	//                        *** Communication ***                        //
	/////////////////////////////////////////////////////////////////////////

	/// \name Communication
	//@{

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	// Obosolete.
	void suppressStartupMessages(bool suppress = true) const;
#endif //DOXYGEN_SHOULD_SKIP_THIS

	/////////////////////////////////////////////////////////////////////////
	/// \brief Connect to test executive
	///
	/// Establish a connection to a Sapphire D test executive. If the first
	/// connection attempt fails and the parameter, \p startExe, is set to
	/// \p true, the Sapphire D test executive will attempt to be started.
	///
	/// Upon a successful connection to the test executive, the executive's
	/// current state is sent and a CSC::Remote::Interface::onTestExecState
	/// event is generated.
	///
	/// If the test executive is started via a call to \p connect, it must
	/// initialize itself and all of the instruments. Upon either a
	/// successful of failed initialization, a
	/// CSC::Remote::Interface::onInitStatus event is generated. If the
	/// test executive was already running and fully initialized at the time
	/// of connect, the event is still generated with a success status.
	///
	/// \param [in] hostname Hostname or IP address of Sapphire D test
	///             executive. Default value \p localhost.
	/// \param [in] startExe Start Sapphire D test executive flag (valid only
	///             if hostname is \p localhost). If \p true and the first
	///             attempt connect fails, an attempt will be made to start the
	///             test executive. Default is \p true.
	/// \param [in] connectParser If \p true, connect the test executive
	///             parser to standard in. In this mode, can be executed
    ///             with CSC::Remote::Interface::sendUserText. This is
	///             equivalent to the test executive command line interface.
	///             Default is \p false.
	/// \return void
	/// \exception CSC::Remote::ConnectionRefusedException Connection refused
	///    by test executive.
	/// \exception CSC::Remote::FileAccessException \p startExe is \p true and
	///    the test executive executable file is not found or has the wrong
	///    permissions.
	/// \exception CSC::Remote::HostResolveException \p hostname cannot be
	///    resolved.
	/// \exception CSC::Remote::RemoteForkException \p startExe is \p true and
	///    \p hostname is not \p localhost.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket during attempt to connect.
	/// \exception CSC::Remote::SystemErrorException \p startExec is \p true
	///    and attempt to fork test executive failed.
	/// \exception CSC::Remote::UndefinedDmdEnvException \p startExe is \p true
	///    and the environment variable \p DMD is not defined.
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Remote;
	/// extern myRemoteInterface *g_remote;
	/// bool myConnect(const std::string& hostname)
	/// {
	/// 	bool startExe = hostname == "localhost" ? true : false;
	/// 	try {
	/// 		g_remote->connect(hostname, startExe);
	/// 	} catch (HostResolveException) {
	/// 		// Unknown host
	/// 		cerr << "ERROR: Connect: " << hostname << ": unknown host." << endl;
	/// 		return false;
	/// 	} catch (ConnectionRefusedException) {
	/// 		// Tester hardware busy
	/// 		cerr << "ERROR: Connect: " << hostname << ": tester busy." << endl;
	/// 		return false;
	/// 	} catch (SocketErrorException& e) {
	/// 		// Failed to negotiate test executive connection
	/// 		cerr << "ERROR: Connect: " << hostname << ": " << e.getMessage() << endl;
	/// 		return false;
	/// 	} catch (Exception& e) {
	/// 		// All other exceptions are fatal cannot be recovered from.
	/// 		cerr << "FATAL ERROR: Connect: " << e.getMessage() << "!" << endl;
	/// 		exit(1);
	/// 	}
	/// 	return true;
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::isConnected
	/// \see CSC::Remote::Interface::disconnect
	/// \see CSC::Remote::Interface::onTestExecState
	/// \see CSC::Remote::Interface::onInitStatus
	/////////////////////////////////////////////////////////////////////////
	void connect(const std::string& hostname = "localhost",
	  bool startExe = true, bool connectParser = false) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Determine status of test executive connection
	///
	/// \retval true Connected to the Sapphire D test executive.
	/// \retval false Not connected to the Sapphire D test executive.
	/// \see CSC::Remote::Interface::connect
	/// \see CSC::Remote::Interface::disconnect
	/////////////////////////////////////////////////////////////////////////
	bool isConnected() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Disconnect from test executive
	///
	/// Disconnect from the Sapphire D test executive. Calling disconnect
	/// does not generate the CSC::Remote::Interface::onDisconnect event.
	///
	/// If \p shutdownExe is set to \p false, the disconnect is passive
	/// leaving the Sapphire D test executive in it's current state. Another
	/// tool can later connect to the test executive with the state of the
	/// executive unchanged. This is useful to switch from a production tool
	/// (OIC) to a development/debug tool (ITE).
	///
	/// \param [in] shutdownExe  Shutdown Sapphire D test executive flag. If
	///             set to \p true, the Sapphire D test executive will be
	///             gracefully shutdown after the connection is closed.
	///             Default is \p true.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \see CSC::Remote::Interface::isConnected
	/// \see CSC::Remote::Interface::connect
	/// \see CSC::Remote::Interface::shutdown
	/////////////////////////////////////////////////////////////////////////
	void disconnect(bool shutdownExe = true) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Shutdown test executive
	///
	/// Request the test executive to shutdown. This function returns after
	/// test executive acknowledges the receipt of the request. The
	/// CSC::Remote::Interface::onDisconnect event is received when the
	/// test executive has completed shutdown.
	///
	/// The request to exit is a synchronous command and can only be processed
	/// by the test executive when it is not busy. If the test executive is in
	/// the process of loading or executing a test program,
	/// CSC::Remote::Interface::requestStop() needs to be called first
	/// to stop the processing.
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::isConnected
	/// \see CSC::Remote::Interface::connect
	/// \see CSC::Remote::Interface::disconnect
	/// \see CSC::Remote::Interface::onDisconnect
	/// \see CSC::Remote::Interface::requestStop
	/////////////////////////////////////////////////////////////////////////
	void shutdown() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get the test executive current working directory
	///
	/// \retval std::string The current working directory of the test
	///    executive.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setCwd
	/////////////////////////////////////////////////////////////////////////
	std::string getCwd() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set the test executive current working directory
	///
	/// \param [in] path Absolute or relative path to the new working directory.
	///             The path must be accessable on the test executive host.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getCwd
	/////////////////////////////////////////////////////////////////////////
	void setCwd(const std::string& path) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get the input socket.
	///
	/// \retval Socket The input socket.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \see CSC::Remote::Interface::processInput
	/////////////////////////////////////////////////////////////////////////
	Socket getInputSocket() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Process data on the input socket
	///
	/// Process data pending on the input socket. Checking for pending input
	/// on the socket needs to be done at regular intervals, otherwise, events
	/// will not occur in a timely manner. Ideally, the socket should be
	/// monitored in an asynchronous thread or under the control of the
	/// windowing system dispatcher.
	///
	/// \p processInput checks for a remote close on the socket. If the socket
	/// is closed, a CSC::Remote::Interface::onDisconnect event is generated.
	/// No exceptions are thrown. If an error occurs, it is assumed the
	/// connection has been lost and a CSC::Remote::Interface::onDisconnect
	/// event is generated.
	///
	/// \return void
	/// \par Example
	/// Using a thread to process socket input:
	/// \code
	/// void *entry(void *arg)
	/// {
	/// 	myRemoteInterface *remote = reinterpret_cast<myRemoteInterface*>(arg);
	/// 	while (1) {
	/// 		::pthread_testcancel();
	/// 		fd_set read_fds;	
	/// 		FD_ZERO(&read_fds);
	/// 		int sock;
	/// 		try {
	/// 			sock = remote->getInputSocket();
	/// 		} catch(CSC::Remote::NotConnectedException) {
	/// 			// Connection closed. Terminate thread.
	/// 			break;
	/// 		}
	/// 		FD_SET(sock, &read_fds);
	/// 		int pending = ::select(sock + 1, &read_fds, 0, 0, 0);
	/// 		if (pending == -1 && errno == EINTR) {
	/// 			continue;
	/// 		} else if (pending == 0) {
	/// 			continue;
	/// 		} else if (pending == -1) {
	/// 			::perror("entry: select()");
	/// 			break;
	/// 		}
	/// 		remote->processInput();
	/// 	}
	/// 	return 0;
	/// }
	/// \endcode
	/////////////////////////////////////////////////////////////////////////
	void processInput() const;

	//@}

	/////////////////////////////////////////////////////////////////////////
	//                        *** Test Program ***                         //
	/////////////////////////////////////////////////////////////////////////

	/// \name Test Program
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Start job load
	///
	/// Start the load of the job. This member function returns after sending
	/// the request to load the job. Upon completion, the callback,
	/// CSC::Remote::Interface::onLoadStatus, is called with the status of the
	/// job load.
	///
	/// \p startJobLoad does not throw CSC::Remote::TestExecutiveException. If
	/// an error occurs during the job load,
	/// CSC::Remote::Interface::onLoadStatus is called with the status
	/// CSC::Remote::LoadError. The text of the error is passed to the callback.
	///
	/// Loading the job will cause the tester to go busy.
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Remote;
	/// extern myRemoteInterface *g_remote;
	/// extern bool g_jobLoaded;
	/// bool myLoadJob(const std::string& path)
	/// {
	/// 	g_jobLoaded = false;
	/// 	try {
	/// 		g_remote->loadJob(path);
	/// 	} catch (Exception& e) {
	/// 		cerr << "ERROR: Load Job: " << e.getMessage() << endl;
	/// 		return false;
	/// 	}
	/// 	return true;
	/// }
	///
	/// void myRemoteInterface::onLoadComplete(LoadStatus status, const string& error)
	/// {
	/// 	if (status == LoadCompleted) {
	/// 		g_jobLoaded = true;
	/// 		cout << "Job load complete." << endl;
	/// 	} else {
	/// 		cerr << "Job load failed: " << error << endl;
	/// 	}
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::isJobLoaded
	/// \see CSC::Remote::Interface::getLoadedJobPath
	/// \see CSC::Remote::Interface::onLoadStatus
	/// \see CSC::Remote::Interface::onTesterBusy
	/////////////////////////////////////////////////////////////////////////
	void startJobLoad(const std::string& path) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Determine if a job has been loaded.
	///
	/// \retval true A job is loaded.
	/// \retval false No job has been loaded.
	/// \see CSC::Remote::Interface::startJobLoad
	/// \see CSC::Remote::Interface::getLoadedJobPath
	/////////////////////////////////////////////////////////////////////////
	bool isJobLoaded() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get the loaded job path.
	///
	/// \retval std::string The loaded job path. An empty string is returned
	///    if no job has been loaded.
	/// \see CSC::Remote::Interface::startJobLoad
	/// \see CSC::Remote::Interface::isJobLoaded
	/////////////////////////////////////////////////////////////////////////
	std::string getLoadedJobPath() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get number of sites.
	///
	/// \retval unsigned int Number of sites.
	/// \see CSC::Remote::Interface::getEnabledSites
	/// \see CSC::Remote::Interface::getDisabledSites
	/// \see CSC::Remote::Interface::enableSites
	/// \see CSC::Remote::Interface::disableSites
	/////////////////////////////////////////////////////////////////////////
	unsigned int getNumberOfSites() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get enabled sites.
	///
	/// \retval std::vector<unsigned int> List of zero-based, enabled site
	///   numbers.
	/// \see CSC::Remote::Interface::getDisabledSites
	/// \see CSC::Remote::Interface::enableSites
	/// \see CSC::Remote::Interface::disableSites
	/////////////////////////////////////////////////////////////////////////
	std::vector<unsigned int>getEnabledSites() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get disabled sites.
	///
	/// \retval std::vector<unsigned int> List of zero-based, disabled site
	///   numbers.
	/// \see CSC::Remote::Interface::getEnabledSites
	/// \see CSC::Remote::Interface::enableSites
	/// \see CSC::Remote::Interface::disableSites
	/////////////////////////////////////////////////////////////////////////
	std::vector<unsigned int>getDisabledSites() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Enable sites.
	///
	/// Enable a list of sites. A CSC::Remote::Interface::onEnableSite
	/// event is generated for each site.
	///
	/// \param [in] siteNumbers A zero-based list of site numbers to enable.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getEnabledSites
	/// \see CSC::Remote::Interface::getDisabledSites
	/// \see CSC::Remote::Interface::disableSites
	/// \see CSC::Remote::Interface::onEnableSite
	/////////////////////////////////////////////////////////////////////////
	void enableSites(const std::vector<unsigned int>siteNumbers) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Disable sites.
	///
	/// Disable a list of sites. A CSC::Remote::Interface::onDisableSite
	/// event is generated for each site.
	///
	/// \param [in] siteNumbers A zero-based list of site numbers to disable.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getEnabledSites
	/// \see CSC::Remote::Interface::getDisabledSites
	/// \see CSC::Remote::Interface::enableSites
	/// \see CSC::Remote::Interface::onDisableSite
	/////////////////////////////////////////////////////////////////////////
	void disableSites(const std::vector<unsigned int>siteNumbers) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get hard bin descriptions.
	///
	/// \retval "const std::map<unsigned int,CSC::Datalog::Bin>&" Constant
	///   reference to the hard bin descriptions indexed by hard bin number.
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Datalog;
	/// using namespace CSC::Remote;
	/// extern myRemoteInterface *g_remote;
	/// .
	/// .
	/// .
	/// const map<unsigned int,Bin>&hardBins = g_remote->getHardBins();
	/// cout << "Hard Bins" << endl;
	/// cout << "=========" << endl;
	/// for (map<unsigned int,Bin>::const_iterator pos = hardBins.begin();
	///   pos != hardBins.end(); ++pos) {
	/// 	cout << pos->first;
	/// 	switch (pos->second.getType()) {
	/// 	  case PassBin: cout << " Pass"; break;
	/// 	  case FailBin: cout << " Fail"; break;
	/// 	  default: cout " Unknown"; break;
	/// 	}
	/// 	if (pos->second.getName().empty() == false) {
	/// 		cout << " " << pos->second.getName();
	/// 	}
	/// 	cout << endl;
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::getSoftBins
	/////////////////////////////////////////////////////////////////////////
	const std::map<unsigned int,CSC::Datalog::Bin>&getHardBins() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get soft bin descriptions.
	///
	/// \retval "const std::map<unsigned int,CSC::Datalog::Bin>&" Constant
	///   reference to the soft bin descriptions indexed by soft bin number.
	/// \par Example
	/// See CSC::Remote::Interface::getHardBins
	/// \see CSC::Remote::Interface::getHardBins
	/////////////////////////////////////////////////////////////////////////
	const std::map<unsigned int,CSC::Datalog::Bin>&getSoftBins() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get elemental signals
	///
	/// \retval std::vector<CSC::Datalog::Pin> List of elemental signals
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/////////////////////////////////////////////////////////////////////////
	std::vector<CSC::Datalog::Pin>getElementalSignals() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Start the test program
	///
	/// Start the run of the test program. For production testing using
	/// robots (probers, handlers, etc), the Sapphire D test executive is
	/// under the control of the robot and will continue to run until an
	/// end of lot or a stop request is received.
	///
	/// For other testing, the parameter, \p timesToRun, specifies the
	/// number of executions. To predefined constants can control the
	/// number of executions. CSC::Remote::RunSingleStep will pause the
	/// test program after each run. CSC::Remote::RunContinuous will
	/// loop the test program continuous until a stop request is recieved.
	///
	/// The callback CSC::Remote::onRunStatus is called each time the run
	/// status changes. \p startRun does not throw
	/// CSC::Remote::TestExecutiveException. If an error occurs trying to
	/// start a run, CSC::Remote::onRunStatus is called with the status
	/// CSC::Remote::RunError. The text of the error is passed to the callback.
	///
	/// The test program execution can be manually paused and resumed with
	/// CSC::Remote::Interface::pauseRun and CSC::Remote::Interface::resumeRun.
	///
	/// Running the test program will cause the tester to go busy.
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Remote;
	/// extern myRemoteInterface *g_remote;
	/// extern bool g_testRunning;
	/// extern bool g_testPaused;
	/// bool myRun()
	/// {
	/// 	g_testRunning = false;
	/// 	g_testPaused = false;
	/// 	try {
	/// 		g_remote->startRun();
	/// 	} catch (Exception& e) {
	/// 		cerr << "ERROR: Start Run: " << e.getMessage() << endl;
	/// 		return false;
	/// 	}
	/// 	return true;
	/// }
	///
	/// void myRemoteInterface::onRunStatus(RunStatus status, const string& error)
	/// {
	/// 	switch (status) {
	/// 	  case RunStarted:
	/// 		g_testRunning = true;
	/// 		break;
	/// 	  case RunCompleted:
	/// 		cout << "Test program completed." << endl;
	/// 		g_testRunning = false;
	/// 		break;
	/// 	  case RunStopped:
	/// 		cout << "Test program stopped." << endl;
	/// 		g_testRunning = false;
	/// 		break;
	/// 	  case RunPaused:
	/// 		cout << "Test program paused." << endl;
	/// 		g_testPaused = true;
	/// 		break;
	/// 	  case RunContinued:
	/// 		g_testPaused = false;
	/// 		break;
	/// 	  case RunError:
	/// 		cerr << "Test program run failed: " << error << endl;
	/// 		break;
	/// 	}
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::pauseRun
	/// \see CSC::Remote::Interface::resumeRun
	/// \see CSC::Remote::Interface::requestStop
	/// \see CSC::Remote::Interface::onRunStatus
	/// \see CSC::Remote::Interface::onTesterBusy
	/////////////////////////////////////////////////////////////////////////
	void startRun(unsigned long timesToRun = 1) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Pause the test program.
	///
	/// Send a request to pause the test execution. Testing will pause
	/// at next EOT. The callback CSC::Remote::Interface::onRunStatus
	/// is called with CSC::Remote::RunPaused when the actual pause occurs.
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \see CSC::Remote::Interface::resumeRun
	/// \see CSC::Remote::Interface::onRunStatus
	/////////////////////////////////////////////////////////////////////////
	void pauseRun() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Resume the test program.
	///
	/// Resume testing. The callback CSC::Remote::Interface::onRunStatus
	/// is called with CSC::Remote::RunContinued when testing resumes.
	///
	/// If \p stop is set to \p true, execute an immediate stop after
	/// testing is resumed. No parts are tested. The callback
	/// CSC::Remote::Interface::onRunStatus is called with
	/// CSC::Remote::RunCompleted when testing has completed.
	/// \param [in] stop Stop flag. If set to to \p true, testing is immediately
	///             stopped. Default is \p false.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::pauseRun
	/// \see CSC::Remote::Interface::onRunStatus
	/////////////////////////////////////////////////////////////////////////
	void resumeRun(bool stop = false) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Stop test program execution or load.
	///
	/// Send a request to stop test execution. Testing will stop at the
	/// next safe stop point. If EOT has not be reached, parts are binned
	/// to the default exception bin. The callback
	/// CSC::Remote::Interface::onRunStatus
	/// is called with CSC::Remote::RunStopped when the actual stop occurs.
	/// Testing cannot resumed from a stop.
	///
	/// This function may also be used to stop a test program load. Loading
	/// will stop at the next safe point and the callback
	/// CSC::Remote::Interface::onLoadStatus is call with
	/// CSC::Remote::LoadAborted.
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \see CSC::Remote::Interface::pauseRun
	/// \see CSC::Remote::Interface::onRunStatus
	/// \see CSC::Remote::Interface::onLoadStatus
	/////////////////////////////////////////////////////////////////////////
	void requestStop() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief ClearAlarm
	///
	/// Clear the current alarm. Alarms can be generated during production
	/// testing and are reported through the callback
	/// CSC::Remote::Interface::onAlarm. The callback
	/// CSC::Remote::Interface::onClearAlarm is called after the alarm
	/// has been cleared.
	///
	/// \param [in] rearm If set to \p true, the arm count for all alarmed
	///             sites will be reset.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \see CSC::Remote::Interface::onAlarm
	/// \see CSC::Remote::Interface::onClearAlarm
	/////////////////////////////////////////////////////////////////////////
	void clearAlarm(bool rearm) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Send user text.
	///
	/// Send text to the standard in of the test program.
	///
	/// \param [in] text The text.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/////////////////////////////////////////////////////////////////////////
	void sendUserText(const std::string& text) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate summary, All Sites
	///
	/// Generate a summary for all sites. The summary is sent to standard
	/// output. If \p path is not empty, the summary is also saved to the
	/// file pointed to by path.
	///
	/// \param [in] path The path of the file to write the summary to.
	///             The path must be accessable on the test executive host.
	///             Default value is no path.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::resetSummary
	/////////////////////////////////////////////////////////////////////////
	void generateSummary(const std::string& path = "") const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate summary, List of Sites
	///
	/// Generate a summary for specified sites. The summary is sent to standard
	/// output. If \p path is not empty, the summary is also saved to the
	/// file pointed to by path.
	///
	/// \param [in] siteNumbers The list of sites.
	/// \param [in] path The path of the file to write the summary to.
	///             The path must be accessable on the test executive host.
	///             Default value is no path.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::resetSummary
	/////////////////////////////////////////////////////////////////////////
	void generateSummary(const std::vector<unsigned int>&siteNumbers,
	  const std::string& path = "") const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Reset summary.
	///
	/// Reset all of the summary counts.
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::generateSummary
	/////////////////////////////////////////////////////////////////////////
	void resetSummary() const;

	//@}

	/////////////////////////////////////////////////////////////////////////
	//                          *** Datalog ***                            //
	/////////////////////////////////////////////////////////////////////////

	/// \name General Datalog
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set capture count
	///
	/// Set the number of failed cycles to capture in a functional test record.
	/// There is overhead in capturing vectors. If functional records are not
	/// being datalogged, the value should be set to zero.
	///
	/// \pre The capture count is set to zero at job load.
	/// \param [in] count The number of cycles to capture.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setDatalogCaptureCount
	/////////////////////////////////////////////////////////////////////////
	void setDatalogCaptureCount(unsigned long count) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get capture count
	///
	/// Get the number of failed cycles to capture in a functional test record.
	///
	/// \pre The capture count is set to zero at job load.
	/// \retval "unsigned long" The number of cycles to capture.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setDatalogCaptureCount
	/////////////////////////////////////////////////////////////////////////
	unsigned long getDatalogCaptureCount() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set capture source
	///
	/// Set the capture source for functional test datalog records. When set to
	/// \p CSC::DMD::HRAM, the Omni History RAM is used to capture functional
	/// failures. When set to \p CSC::DMD::DCM, Deep Capture Memory is used
	/// to capture functional failures.  History RAM is limited to 64 cycles
	/// of capture data but can capture the measured value.  DCM is limited
	/// to 16/32MB cycles of capture data but can only capture pass/fail
	/// status.
	///
	/// \pre The capture mode is set to \p CSC::DMD::HRAM at job load.
	/// \param [in] source The capture source, \p CSC::DMD::HRAM or \p
	///             CSC::DMD::DCM.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getDatalogCaptureSource
	/// \see CSC::Remote::Interface::setDatalogCaptureCount
	/// \see CSC::Remote::Interface::setRealTimeDatalogMode
	/// \see CSC::Remote::Interface::setSTDFDatalogMode
	/// \see CSC::Remote::Interface::setXMLDatalogMode
	/////////////////////////////////////////////////////////////////////////
	void setDatalogCaptureSource(CSC::DMD::CSCCaptureSource source) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get capture source
	///
	/// Get the capture source for functional test datalog records.
	///
	/// \pre The capture mode is set to \p CSC::DMD::HRAM at job load.
	/// \retval CSC::DMD::HRAM Capture source is Omni History RAM.
	/// \retval CSC::DMD::DCM Capture source is Deep Capture Memory.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getDatalogCaptureSource
	/////////////////////////////////////////////////////////////////////////
	CSC::DMD::CSCCaptureSource getDatalogCaptureSource() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set capture mode
	///
	/// Set the capture of test datalog records. When set to \p true, datalog
	/// records are generated for every test regardless of the modes settings.
	/// When set to \p false, no records are generated.
	///
	/// \pre The capture mode is set to \p true at job load.
	/// \param [in] mode The capture mode. Set to \p true to capture \b all
	///             test records. Set to \p false to capture \b no test records.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getDatalogCaptureMode
	/// \see CSC::Remote::Interface::setRealTimeDatalogMode
	/// \see CSC::Remote::Interface::setSTDFDatalogMode
	/// \see CSC::Remote::Interface::setXMLDatalogMode
	/////////////////////////////////////////////////////////////////////////
	void setDatalogCaptureMode(bool mode) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get capture mode
	///
	/// Get the capture of test datalog records.
	///
	/// \pre The capture mode is set to \p true at job load.
	/// \retval true Capture \b all test records.
	/// \retval false Capture \b no test records.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setDatalogCaptureCount
	/////////////////////////////////////////////////////////////////////////
	bool getDatalogCaptureMode() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set expanded mode
	///
	/// Set the expanded mode. When set to \p true, the Pin PMU test will
	/// perform both an ADC and a GONOGO test regardless of the setting of
	/// the \p testType parameter in cscExec->Test()->pinPmu().
	///
	/// \pre The expanded mode is set to \p false at job load.
	/// \param [in] mode The expanded mode. Set to \p true to perform both
	///             ADC and GONOGO tests. Set to \p false to perform the
	///             test specified by \p testType parameter in
	///             cscExec->Test()->pinPmu()
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getDatalogExpandedMode
	/////////////////////////////////////////////////////////////////////////
	void setDatalogExpandedMode(bool mode) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get expanded mode
	///
	/// Get the expanded of test datalog records.
	///
	/// \pre The expanded mode is set to \p false at job load.
	/// \retval true Perform both ADC and GONOGO tests in
	///   cscExec->Test()->pinPmu().
	/// \retval false Perform test specified by \p testType parameter in
	///   cscExec->Test()->pinPmu().
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setDatalogExpandedMode
	/////////////////////////////////////////////////////////////////////////
	bool getDatalogExpandedMode() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set serial number
	///
	/// Set the serial number of the next device to be tested.
	///
	/// \pre The serial number is set to one at job load.
	/// \param [in] number The serial number of the next device to be tested.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getDatalogSerialNumber
	/////////////////////////////////////////////////////////////////////////
	void setDatalogSerialNumber(unsigned long number) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get serial number
	///
	/// Get the serial number of the next device to be tested.
	///
	/// \pre The serial number is set to one at job load.
	/// \retval "unsigned long" The serial number of the next device to be
	///    tested
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setDatalogSerialNumber
	/////////////////////////////////////////////////////////////////////////
	unsigned long getDatalogSerialNumber() const;

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	std::vector<unsigned int>getLoggedTestNumbers() const;
	std::vector<std::string>getLoggedTestNames(
	  const std::vector<unsigned int>&testNumbers) const;
	std::vector<CSC::Datalog::TestType>getLoggedTestTypes(
	  const std::vector<unsigned int>&testNumbers) const;
#endif //DOXYGEN_SHOULD_SKIP_THIS

	/// \name Real-Time Datalog
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set real-time datalog mode
	///
	/// Set the real-time datalog mode. The real-time datalog modes can be set
	/// at anytime during testing.
	///
	/// \pre The real-time mode is set to \p OFF at job load.
	/// \param [in] mode The real-time mode. Mode may be any combination
	///             datalog mode values or'd together.
	/// \par Datalog Mode Values
	///
	/// <table border="1">
	/// <tr> <th>Mode</th> <th>Descipriton</th> </tr>
	/// <tr> <td>OFF</td> <td>No datalog.</td> </tr>
	/// <tr> <td>FCPASS</td> <td>Log passing functional tests.</td> </tr>
	/// <tr> <td>FCFAIL</td> <td>Log failing functional tests.</td> </tr>
	/// <tr> <td>DCPASS</td> <td>Log passing DC tests.</td> </tr>
	/// <tr> <td>DCFAIL</td> <td>Log failing DC tests.</td> </tr>
	/// <tr> <td>ACPASS</td> <td>Log passing AC tests.</td> </tr>
	/// <tr> <td>ACFAIL</td> <td>Log failing AC tests.</td> </tr>
	/// <tr> <td>DCMEAS</td> <td>Log DC measurements.</td> </tr>
	/// <tr> <td>ACMEAS</td> <td>Log AC measurements.</td> </tr>
	/// <tr> <td>VPASS</td> <td>Log passing variable tests.</td> </tr>
	/// <tr> <td>VFAIL</td> <td>Log failing variable tests.</td> </tr>
	/// <tr> <td>SOL</td> <td>Log the Start of lot.</td> </tr>
	/// <tr> <td>SOM</td> <td>Log the Start of map.</td> </tr>
	/// <tr> <td>SOT</td> <td>Log the Start of test.</td> </tr>
	/// <tr> <td>EOT</td> <td>Log the End of test.</td> </tr>
	/// <tr> <td>EOM</td> <td>Log the End of map.</td> </tr>
	/// <tr> <td>EOL</td> <td>Log the End of lot.</td> </tr>
	/// <tr> <td>FCTEST</td> <td>Log the functional tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>DCTEST</td> <td>Log the DC tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>ACTEST</td> <td>Log the AC tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>VTEST</td> <td>Log the variable only. Includes the pass and fail.</td> </tr>
	/// <tr> <td>PASS</td> <td>Log the all passing tests.</td> </tr>
	/// <tr> <td>FAIL</td> <td>Log the all failing tests.</td> </tr>
	/// <tr> <td>MEAS</td> <td>Log all the measurements.</td> </tr>
	/// <tr> <td>TESTS</td> <td>Log all tests.</td> </tr>
	/// <tr> <td>EVENTS</td> <td>Log all events.</td> </tr>
	/// <tr> <td>ALL</td> <td>Log all.</td> </tr>
	/// </table>
	///
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getRealTimeDatalogMode
	/// \see CSC::Remote::Interface::getSTDFDatalogMode
	/// \see CSC::Remote::Interface::getXMLDatalogMode
	/////////////////////////////////////////////////////////////////////////
	void setRealTimeDatalogMode(unsigned long mode) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get real-time datalog mode
	///
	/// Get the real-time datalog mode.
	///
	/// \pre The real-time mode is set to \p OFF at job load.
	/// \retval "unsigned long" The real-time datalog mode. See
	///    CSC::Remote::Interface::setRealTimeDatalogMode for mode values.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setRealTimeDatalogMode
	/// \see CSC::Remote::Interface::getSTDFDatalogMode
	/// \see CSC::Remote::Interface::getXMLDatalogMode
	/////////////////////////////////////////////////////////////////////////
	unsigned long getRealTimeDatalogMode() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set real-time datalog test names
	///
	/// Sets the test names of the real-time datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// The list of test names is absolute. There are no functions to add
	/// or remove a single or multiple test names. To change the list of
	/// test names, get the list with
	/// CSC::Remote::Interface::getRealTimeTestNames. Modify the
	/// vector to add or remove names and set the list with this function.
	///
	/// \param [in] names  The list of test names to datalog.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getRealTimeTestNames
	/// \see CSC::Remote::Interface::setRealTimeTestNumbers
	/// \see CSC::Remote::Interface::getRealTimeTestNumbers
	/////////////////////////////////////////////////////////////////////////
	void setRealTimeTestNames(const std::vector<std::string>& names) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get real-time datalog test names
	///
	/// Gets the test names of the real-time datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// \retval std::vector<std::string> The list of test names to datalog.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setRealTimeTestNames
	/// \see CSC::Remote::Interface::setRealTimeTestNumbers
	/// \see CSC::Remote::Interface::getRealTimeTestNumbers
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::string>getRealTimeTestNames() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set real-time datalog test numbers
	///
	/// Sets the test numbers of the real-time datalog test filter list.
	/// Numbers can either be individual test numbers or a range of test
	/// numbers.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// The list of test numbers is absolute. There are no functions to add
	/// or remove a single test number or range of test numbers. To change the
	/// list of test names, get the list with
	/// CSC::Remote::Interface::getRealTimeTestNumbers. Modify the
	/// vector to add or remove numbers and set the list with this function.
	///
	/// The class CSC::Datalog::TestFilter can be used to manage test
	/// numbers. With this class numbers and ranges can be added and
	/// removed. It will automatically keep the numbers and ranges
	/// up to date.
	///
	/// \param [in] numbers  The list of test numbers and ranges to datalog.
	///             For ranges, the \p first member of the \p std::pair is the
	///             lower limit and the \p second memeber is the upper limit.
	///             For individual test numbers, both \p first and \p second
	///             are the same number.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setRealTimeTestNumbers
	/// \see CSC::Remote::Interface::getRealTimeTestNames
	/// \see CSC::Remote::Interface::setRealTimeTestNames
	/// \see CSC::Datalog::TestFilter
	/////////////////////////////////////////////////////////////////////////
	void setRealTimeTestNumbers(
	  const std::vector<std::pair<unsigned long,unsigned long> >& numbers)
	  const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get real-time datalog test numbers
	///
	/// Gets the test numbers of the real-time datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// \retval "std::vector<std::pair<unsigned long,unsigned long> >"
	///    The list of test numbers and ranges to datalog.  For ranges, the
	///    \p first member of the \p std::pair is the lower limit and the
	///    \p second memeber is the upper limit.  For individual test numbers,
	///     both \p first and \p second are the same number.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setRealTimeTestNumbers
	/// \see CSC::Remote::Interface::setRealTimeTestNames
	/// \see CSC::Remote::Interface::getRealTimeTestNames
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::pair<unsigned long,unsigned long> >
	  getRealTimeTestNumbers() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set real-time display width
	///
	/// Set the width of the real-time datalog output device. The width is
	/// used to format the datalog output to match the display.
	///
	/// \pre The default display width is 80 characters.
	/// \param [in] width The width in characters of the real-time datalog
	///             output device.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getRealTimeDatalogDisplayWidth
	/////////////////////////////////////////////////////////////////////////
	void setRealTimeDatalogDisplayWidth(unsigned int width) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get real-time display width
	///
	/// Get the width of the real-time datalog output device.
	///
	/// \pre The default display width is 80 characters.
	/// \retval "unsigned int" The width in characters of the real-time datalog
	///	   output device.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setRealTimeDatalogDisplayWidth
	/////////////////////////////////////////////////////////////////////////
	unsigned int getRealTimeDatalogDisplayWidth() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Open real-time datalog file.
	///
	/// Set the path for the real-time datalog file. The real-time datalog
	/// file maybe opened and closed at any time during testing.
	///
	/// \param [in] path The path to the real-time datalog file.  The path must
	///             be accessable on the test executive host.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::closeRealTimeDatalogFile
	/////////////////////////////////////////////////////////////////////////
	void openRealTimeDatalogFile(const std::string& path) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Close real-time datalog file.
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::openRealTimeDatalogFile
	/////////////////////////////////////////////////////////////////////////
	void closeRealTimeDatalogFile() const;

	//@}
	/// \name STDF Datalog
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set STDF datalog mode
	///
	/// Set the STDF datalog mode. The STDF file is a strictly structured
	/// file format requiring information to be in a well-defined order.
	/// Setting some modes will automatically enable other modes to ensure
	/// a valid STDF file (.i.e. setting EOT automatically enables SOT (for
	/// the PIR record), SOL (for FAR and MIR) and EOL (for summary records
	/// and MRR).
	///
	/// STDF datalog modes need to be set before lot start and should not be
	/// changed during testing.
	///
	/// \pre The STDF mode is set to \p OFF at job load.
	/// \param [in] mode The STDF mode. Mode may be any combination
	///             datalog mode values or'd together.
	/// \par Datalog Mode Values
	///
	/// <table border="1">
	/// <tr> <th>Mode</th> <th>Descipriton</th> </tr>
	/// <tr> <td>OFF</td> <td>No datalog.</td> </tr>
	/// <tr> <td>FCPASS</td> <td>Log passing functional tests.</td> </tr>
	/// <tr> <td>FCFAIL</td> <td>Log failing functional tests.</td> </tr>
	/// <tr> <td>DCPASS</td> <td>Log passing DC tests.</td> </tr>
	/// <tr> <td>DCFAIL</td> <td>Log failing DC tests.</td> </tr>
	/// <tr> <td>ACPASS</td> <td>Log passing AC tests.</td> </tr>
	/// <tr> <td>ACFAIL</td> <td>Log failing AC tests.</td> </tr>
	/// <tr> <td>DCMEAS</td> <td>Log DC measurements.</td> </tr>
	/// <tr> <td>ACMEAS</td> <td>Log AC measurements.</td> </tr>
	/// <tr> <td>VPASS</td> <td>Log passing variable tests.</td> </tr>
	/// <tr> <td>VFAIL</td> <td>Log failing variable tests.</td> </tr>
	/// <tr> <td>SOL</td> <td>Log the Start of lot.</td> </tr>
	/// <tr> <td>SOM</td> <td>Log the Start of map.</td> </tr>
	/// <tr> <td>SOT</td> <td>Log the Start of test.</td> </tr>
	/// <tr> <td>EOT</td> <td>Log the End of test.</td> </tr>
	/// <tr> <td>EOM</td> <td>Log the End of map.</td> </tr>
	/// <tr> <td>EOL</td> <td>Log the End of lot.</td> </tr>
	/// <tr> <td>FCTEST</td> <td>Log the functional tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>DCTEST</td> <td>Log the DC tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>ACTEST</td> <td>Log the AC tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>VTEST</td> <td>Log the variable only. Includes the pass and fail.</td> </tr>
	/// <tr> <td>PASS</td> <td>Log the all passing tests.</td> </tr>
	/// <tr> <td>FAIL</td> <td>Log the all failing tests.</td> </tr>
	/// <tr> <td>MEAS</td> <td>Log all the measurements.</td> </tr>
	/// <tr> <td>TESTS</td> <td>Log all tests.</td> </tr>
	/// <tr> <td>EVENTS</td> <td>Log all events.</td> </tr>
	/// <tr> <td>ALL</td> <td>Log all.</td> </tr>
	/// </table>
	///
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getSTDFDatalogMode
	/// \see CSC::Remote::Interface::getRealTimeDatalogMode
	/// \see CSC::Remote::Interface::getXMLDatalogMode
	/////////////////////////////////////////////////////////////////////////
	void setSTDFDatalogMode(unsigned long mode) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get STDF datalog mode
	///
	/// Get the STDF datalog mode.
	///
	/// \pre The STDF mode is set to \p OFF at job load.
	/// \retval "unsigned long" The STDF datalog mode. See
	///    CSC::Remote::Interface::setSTDFDatalogMode for mode values.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setSTDFDatalogMode
	/// \see CSC::Remote::Interface::getRealTimeDatalogMode
	/// \see CSC::Remote::Interface::getXMLDatalogMode
	/////////////////////////////////////////////////////////////////////////
	unsigned long getSTDFDatalogMode() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set STDF datalog test names
	///
	/// Sets the test names of the STDF datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// The list of test names is absolute. There are no functions to add
	/// or remove a single or multiple test names. To change the list of
	/// test names, get the list with
	/// CSC::Remote::Interface::getRealTimeTestNames. Modify the
	/// vector to add or remove names and set the list with this function.
	///
	/// \param [in] names  The list of test names to datalog.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getSTDFTestNames
	/// \see CSC::Remote::Interface::setSTDFTestNumbers
	/// \see CSC::Remote::Interface::getSTDFTestNumbers
	/////////////////////////////////////////////////////////////////////////
	void setSTDFTestNames(const std::vector<std::string>& names) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get STDF datalog test names
	///
	/// Gets the test names of the STDF datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// \retval std::vector<std::string> The list of test names to datalog.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setSTDFTestNames
	/// \see CSC::Remote::Interface::setSTDFTestNumbers
	/// \see CSC::Remote::Interface::getSTDFTestNumbers
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::string>getSTDFTestNames() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set STDF datalog test numbers
	///
	/// Sets the test numbers of the STDF datalog test filter list.
	/// Numbers can either be individual test numbers or a range of test
	/// numbers.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// The list of test numbers is absolute. There are no functions to add
	/// or remove a single test number or range of test numbers. To change the
	/// list of test names, get the list with
	/// CSC::Remote::Interface::getSTDFTestNumbers. Modify the vector to add
	/// or remove numbers and set the list with this function.
	///
	/// The class CSC::Datalog::TestFilter can be used to manage test
	/// numbers. With this class numbers and ranges can be added and
	/// removed. It will automatically keep the numbers and ranges
	/// up to date.
	///
	/// \param [in] numbers  The list of test numbers and ranges to datalog.
	///             For ranges, the \p first member of the \p std::pair is the
	///             lower limit and the \p second memeber is the upper limit.
	///             For individual test numbers, both \p first and \p second
	///             are the same number.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setSTDFTestNumbers
	/// \see CSC::Remote::Interface::getSTDFTestNames
	/// \see CSC::Remote::Interface::setSTDFTestNames
	/// \see CSC::Datalog::TestFilter
	/////////////////////////////////////////////////////////////////////////
	void setSTDFTestNumbers(
	  const std::vector<std::pair<unsigned long,unsigned long> >& numbers)
	  const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get STDF datalog test numbers
	///
	/// Gets the test numbers of the STDF datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// \retval "std::vector<std::pair<unsigned long,unsigned long> >"
	///    The list of test numbers and ranges to datalog.  For ranges, the
	///    \p first member of the \p std::pair is the lower limit and the
	///    \p second memeber is the upper limit.  For individual test numbers,
	///     both \p first and \p second are the same number.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setSTDFTestNumbers
	/// \see CSC::Remote::Interface::setSTDFTestNames
	/// \see CSC::Remote::Interface::getSTDFTestNames
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::pair<unsigned long,unsigned long> >
	  getSTDFTestNumbers() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set STDF datalog file
	///
	/// Set the path for the STDF datalog file. A valid STDF file must contain
	/// an MIR record that is generated at lot start from the
	/// CSC::Datalog::LotInformationRecord. The path for the STDF file must be
	/// set before lot start. If STDF datalogging has been enabled but no
	/// path set, at lot start, the STDF datalog file will be created in 
	/// the current directory formed from the following file spec:
	///
	/// Job_<Job Name>_LotID_<Lot ID>_YYYY-MM-DD_HHMM.std
	///
	/// Trying to set the STDF file after lot start will not affect the
	/// current lot being tested. The setting will take affect for the
	/// next lot.
	///
	/// \param [in] path The path to the STDF datalog file.  The path must be
	///             accessable on the test executive host.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/////////////////////////////////////////////////////////////////////////
	void setSTDFFileName(const std::string& path) const;

	//@}
	/// \name XML Datalog
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set XML datalog mode
	///
	/// Set the XML datalog mode. The XML datalog modes can be set at anytime
	/// during testing.
	///
	/// \pre The XML mode is set to \p OFF at job load.
	/// \param [in] mode The XML mode. Mode may be any combination datalog
	///             mode values or'd together.
	/// \par Datalog Mode Values
	///
	/// <table border="1">
	/// <tr> <th>Mode</th> <th>Descipriton</th> </tr>
	/// <tr> <td>OFF</td> <td>No datalog.</td> </tr>
	/// <tr> <td>FCPASS</td> <td>Log passing functional tests.</td> </tr>
	/// <tr> <td>FCFAIL</td> <td>Log failing functional tests.</td> </tr>
	/// <tr> <td>DCPASS</td> <td>Log passing DC tests.</td> </tr>
	/// <tr> <td>DCFAIL</td> <td>Log failing DC tests.</td> </tr>
	/// <tr> <td>ACPASS</td> <td>Log passing AC tests.</td> </tr>
	/// <tr> <td>ACFAIL</td> <td>Log failing AC tests.</td> </tr>
	/// <tr> <td>DCMEAS</td> <td>Log DC measurements.</td> </tr>
	/// <tr> <td>ACMEAS</td> <td>Log AC measurements.</td> </tr>
	/// <tr> <td>VPASS</td> <td>Log passing variable tests.</td> </tr>
	/// <tr> <td>VFAIL</td> <td>Log failing variable tests.</td> </tr>
	/// <tr> <td>SOL</td> <td>Log the Start of lot.</td> </tr>
	/// <tr> <td>SOM</td> <td>Log the Start of map.</td> </tr>
	/// <tr> <td>SOT</td> <td>Log the Start of test.</td> </tr>
	/// <tr> <td>EOT</td> <td>Log the End of test.</td> </tr>
	/// <tr> <td>EOM</td> <td>Log the End of map.</td> </tr>
	/// <tr> <td>EOL</td> <td>Log the End of lot.</td> </tr>
	/// <tr> <td>FCTEST</td> <td>Log the functional tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>DCTEST</td> <td>Log the DC tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>ACTEST</td> <td>Log the AC tests. Includes the pass and fail.</td> </tr>
	/// <tr> <td>VTEST</td> <td>Log the variable only. Includes the pass and fail.</td> </tr>
	/// <tr> <td>PASS</td> <td>Log the all passing tests.</td> </tr>
	/// <tr> <td>FAIL</td> <td>Log the all failing tests.</td> </tr>
	/// <tr> <td>MEAS</td> <td>Log all the measurements.</td> </tr>
	/// <tr> <td>TESTS</td> <td>Log all tests.</td> </tr>
	/// <tr> <td>EVENTS</td> <td>Log all events.</td> </tr>
	/// <tr> <td>ALL</td> <td>Log all.</td> </tr>
	/// </table>
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getXMLDatalogMode
	/// \see CSC::Remote::Interface::getRealTimeDatalogMode
	/// \see CSC::Remote::Interface::getSTDFDatalogMode
	/////////////////////////////////////////////////////////////////////////
	void setXMLDatalogMode(unsigned long mode) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get XML datalog mode
	///
	/// Get the XML datalog mode.
	///
	/// \pre The XML mode is set to \p OFF at job load.
	/// \retval "unsigned long" The XML datalog mode. See
	///    CSC::Remote::Interface::setXMLDatalogMode for mode values.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setXMLDatalogMode
	/// \see CSC::Remote::Interface::getRealTimeDatalogMode
	/// \see CSC::Remote::Interface::getSTDFDatalogMode
	/////////////////////////////////////////////////////////////////////////
	unsigned long getXMLDatalogMode() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set XML datalog test names
	///
	/// Sets the test names of the XML datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// The list of test names is absolute. There are no functions to add
	/// or remove a single or multiple test names. To change the list of
	/// test names, get the list with
	/// CSC::Remote::Interface::getRealTimeTestNames. Modify the
	/// vector to add or remove names and set the list with this function.
	///
	/// \param [in] names  The list of test names to datalog.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getXMLTestNames
	/// \see CSC::Remote::Interface::setXMLTestNumbers
	/// \see CSC::Remote::Interface::getXMLTestNumbers
	/////////////////////////////////////////////////////////////////////////
	void setXMLTestNames(const std::vector<std::string>& names) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get XML datalog test names
	///
	/// Gets the test names of the XML datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// \retval std::vector<std::string> The list of test names to datalog.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setXMLTestNames
	/// \see CSC::Remote::Interface::setXMLTestNumbers
	/// \see CSC::Remote::Interface::getXMLTestNumbers
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::string>getXMLTestNames() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set XML datalog test numbers
	///
	/// Sets the test numbers of the XML datalog test filter list.
	/// Numbers can either be individual test numbers or a range of test
	/// numbers.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// The list of test numbers is absolute. There are no functions to add
	/// or remove a single test number or range of test numbers. To change the
	/// list of test names, get the list with
	/// CSC::Remote::Interface::getXMLTestNumbers. Modify the vector to add
	/// or remove numbers and set the list with this function.
	///
	/// The class CSC::Datalog::TestFilter can be used to manage test
	/// numbers. With this class numbers and ranges can be added and
	/// removed. It will automatically keep the numbers and ranges
	/// up to date.
	///
	/// \param [in] numbers  The list of test numbers and ranges to datalog.
	///             For ranges, the \p first member of the \p std::pair is the
	///             lower limit and the \p second memeber is the upper limit.
	///             For individual test numbers, both \p first and \p second
	///             are the same number.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setXMLTestNumbers
	/// \see CSC::Remote::Interface::getXMLTestNames
	/// \see CSC::Remote::Interface::setXMLTestNames
	/// \see CSC::Datalog::TestFilter
	/////////////////////////////////////////////////////////////////////////
	void setXMLTestNumbers(
	  const std::vector<std::pair<unsigned long,unsigned long> >& numbers)
	  const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get XML datalog test numbers
	///
	/// Gets the test numbers of the XML datalog test filter list.
	///
	/// The datalog test filter list works in conjunction with the datalog
	/// modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	/// is enabled and any test number(s) and/or test name(s) associated with
	/// that mode are on the test filter list, then only those test numbers
	/// and/or test names will be datalogged.
	///
	/// \retval "std::vector<std::pair<unsigned long,unsigned long> >"
	///    The list of test numbers and ranges to datalog.  For ranges, the
	///    \p first member of the \p std::pair is the lower limit and the
	///    \p second memeber is the upper limit.  For individual test numbers,
	///     both \p first and \p second are the same number.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setXMLTestNumbers
	/// \see CSC::Remote::Interface::setXMLTestNames
	/// \see CSC::Remote::Interface::getXMLTestNames
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::pair<unsigned long,unsigned long> >
	  getXMLTestNumbers() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set XML datalog file
	///
	/// Set the path for the XML datalog file. If XML datalogging has been
	/// enabled but no path set, the datalog will be written to a file in
	/// the current directory formed from the following file spec:
	///
	/// Job_<Job Name>_LotID_<Lot ID>_YYYY-MM-DD_HHMM.xml
	/// 
	/// \param [in] path The path to the XML datalog file.  The path must be
	///             accessable on the test executive host.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/////////////////////////////////////////////////////////////////////////
	void setXMLFileName(const std::string& path) const;

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void setRemoteDatalogMode(unsigned long mode) const;
	unsigned long getRemoteDatalogMode() const;
	void setRemoteDatalogTestNames(const std::vector<std::string>& names) const;
	std::vector<std::string>getRemoteDatalogTestNames() const;
	void setRemoteDatalogTestNumbers(
	  const std::vector<std::pair<unsigned long,unsigned long> >& numbers)
	  const;
	std::vector<std::pair<unsigned long,unsigned long> >
	  getRemoteDatalogTestNumbers() const;
	void setRemoteDatalogSites(const std::vector<unsigned int>&sites) const;
	std::vector<unsigned int>getRemoteDatalogSites() const;
#endif //DOXYGEN_SHOULD_SKIP_THIS

	//@} 

	/////////////////////////////////////////////////////////////////////////
	//                       *** Datalog Values ***                        //
	/////////////////////////////////////////////////////////////////////////

	/// \name Datalog Values
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set datalog value
	///
	/// Set a datalog value. Datalog values correspond to members in the
	/// datalog records generated at Lot Start. If values have been defined,
	/// they will appear in the datalog record. To reset (remove) a value,
	/// set to an empty string.
	///
	/// \param [in] key Datalog value key. See
	///             CSC::Remote::Interface::getDatalogKeyDescription for a
	///             list of keys.
	/// \param [in] value New value.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getDatalogValue
	/// \see CSC::Remote::Interface::getDatalogDescriptionKey
	/// \see CSC::Remote::Interface::setDatalogValues
	/////////////////////////////////////////////////////////////////////////
	void setDatalogValue(DatalogKey key, std::string value) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get datalog value
	///
	/// \param [in] key Datalog value key. See
	///             CSC::Remote::Interface::getDatalogKeyDescription for a
	///             list of keys.
	/// \retval std::string The value for key. If no value has been defined
	///    for key, an empty string is returned.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setDatalogValue
	/// \see CSC::Remote::Interface::getDatalogDescriptionKey
	/////////////////////////////////////////////////////////////////////////
	std::string getDatalogValue(DatalogKey key) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get defined datalog values
	///
	/// Get all the defined datalog values.
	///
	/// \retval std::map<DatalogKey,std::string> A map of datalog values
	///    indexed by key values.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Remote;
	/// extern myRemoteInterface *g_remote;
	/// void showDefinedDatalogValues()
	/// {
	/// 	std::map<CSC::Remote::DatalogKey,std::string>values
	/// 	try {
	/// 		values = g_remote->getDefinedDatalogValues();
	/// 	} catch (Exception& e) {
	/// 		cerr << "Get Defined Datalog Values: " << e.getMessage() << endl;
	/// 		return;
	/// 	}
	/// 	for (std::map<CSC::Remote::DatalogKey,std::string>::const_iterator
	/// 	  pos = values.begin(); pos != values.end(); ++pos) {
	/// 		cout << g_remote->getDatalogKeyDescription(pos->first) << " = "
	/// 		  << pos->second << endl;
	/// 	}
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::getDatalogValue
	/// \see CSC::Remote::Interface::setDatalogValue
	/// \see CSC::Remote::Interface::getDatalogDescriptionKey
	/////////////////////////////////////////////////////////////////////////
	std::map<DatalogKey,std::string>getDefinedDatalogValues() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set datalog values
	///
	/// \param [in] values A map of values indexed by key. See
	///             CSC::Remote::Interface::getDatalogKeyDescription for a
	///             list of keys.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setDatalogValue
	/// \see CSC::Remote::Interface::getDatalogValue
	/// \see CSC::Remote::Interface::getDatalogDescriptionKey
	/////////////////////////////////////////////////////////////////////////
	void setDatalogValues(const std::map<DatalogKey,std::string>& values);

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get a description of the datalog value
	///
	/// Get a description of the datalog value. The key values
	/// CSC::Remote::KeyFirst and CSC::Remote::KeyLast define the range of
	/// key values and can be used to loop through all the keys.
	///
	/// \param [in] key Datalog value key.
	/// \par Datalog Value Keys
	///
	/// <table border="1">
	/// <tr> <th>Key</th> <th>Descipriton</th> <th>Valid Values</th> </tr>
	/// <tr> <td>KeyLotID</td> <td>Lot ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyStationNumber</td> <td>Station Number</td> <td><tt>unsigned integer</tt></td> </tr>
	/// <tr> <td>KeyTestMode</td> <td>Test Mode</td> <td> <tt>Engineering, Maintenance, Production, Quality</tt> </td> </tr>
	/// <tr> <td>KeyRetestCode</td> <td>Retest Code</td> <td>Single character:  \p Y, \p N, or <tt>0-9</tt> </td> </tr>
	/// <tr> <td>KeyProtectionCode</td> <td>Protection Code</td> <td>Single character: <tt>0-9</tt>, or <tt>A-X</tt> </td> </tr>
	/// <tr> <td>KeyBurninTime</td> <td>Burnin Time</td> <td> <tt>unsigned integer</tt> </td> </tr>
	/// <tr> <td>KeyCommandModeCode</td> <td>Command Mode Code</td> <td>Single character: <tt>0-9</tt>, or <tt>A-Z</tt> </td> </tr>
	/// <tr> <td>KeyPartType</td> <td>Part Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyNodeName</td> <td>Node Name</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTesterType</td> <td>Tester Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyJobName</td> <td>Job Name</td> <td>Any</td> </tr>
	/// <tr> <td>KeyJobRevision</td> <td>Job Revision</td> <td>Any</td> </tr>
	/// <tr> <td>KeySublotID</td> <td>Sublot ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyOperatorName</td> <td>Operator Name</td> <td>Any</td> </tr>
	/// <tr> <td>KeyExecutiveType</td> <td>Executive Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyExecutiveVersion</td> <td>Executive Version</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTestCode</td> <td>Test Code</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTemperature</td> <td>Temperature</td> <td>Any</td> </tr>
	/// <tr> <td>KeyUserText</td> <td>User Text</td> <td>Any</td> </tr>
	/// <tr> <td>KeyAuxiliaryFile</td> <td>Auxiliary File</td> <td>Any</td> </tr>
	/// <tr> <td>KeyPackageType</td> <td>Package Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyFamilyID</td> <td>Family ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyDateCode</td> <td>Date Code</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTestFacilityID</td> <td>Test Facility ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTestFloorID</td> <td>Test Floor ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyProcessID</td> <td>Process ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyOperationFrequency</td> <td>Operation Frequency</td> <td>Any</td> </tr>
	/// <tr> <td>KeySpecificationName</td> <td>Specification Name</td> <td>Any</td> </tr>
	/// <tr> <td>KeySpecificationVersion</td> <td>Specification Version</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTestFlowID</td> <td>Test Flow ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTestSetupID</td> <td>Test Setup ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyDesignRevision</td> <td>Design Revision</td> <td>Any</td> </tr>
	/// <tr> <td>KeyEngineeringID</td> <td>Engineering ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyROMCode</td> <td>ROM Code</td> <td>Any</td> </tr>
	/// <tr> <td>KeyTesterSerialNumber</td> <td>Tester Serial Number</td> <td>Any</td> </tr>
	/// <tr> <td>KeySupervisorName</td> <td>Supervisor Name</td> <td>Any</td> </tr>
	/// <tr> <td>KeyHandlerType</td> <td>Handler Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyHandlerID</td> <td>Handler ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyProbeCardType</td> <td>Probe Card Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyProbeCardID</td> <td>Probe Card ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyLoadBoardType</td> <td>Load Board Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyLoadBoardID</td> <td>Load Board ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyDIBBoardType</td> <td>DIB Board Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyDIBBoardID</td> <td>DIB Board ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyCableType</td> <td>Cable Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyCableID</td> <td>Cable ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyContactorType</td> <td>Contactor Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyContactorID</td> <td>Contactor ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyLaserType</td> <td>Laser Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyLaserID</td> <td>Laser ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyExtraType</td> <td>Extra Type</td> <td>Any</td> </tr>
	/// <tr> <td>KeyExtraID</td> <td>Extra ID</td> <td>Any</td> </tr>
	/// <tr> <td>KeyMapSize</td> <td>Map Size</td> <td><tt>double</tt></td> </tr>
	/// <tr> <td>KeyMapDieHeight</td> <td>Map Die Height</td> <td><tt>double</tt></td> </tr>
	/// <tr> <td>KeyMapDieWidth</td> <td>Map Die Width</td> <td><tt>double</tt></td> </tr>
	/// <tr> <td>KeyMapUnits</td> <td>Map Units</td> <td><tt>Inches, Centimeters, Millimeters, Mils</tt></td> </tr>
	/// <tr> <td>KeyMapOrientation</td> <td>Map Orientation</td> <td> <tt>Up, Down, Left, Right</tt> </td> </tr>
	/// <tr> <td>KeyMapCenterX</td> <td>Map Center X</td> <td><tt>integer</tt></td> </tr>
	/// <tr> <td>KeyMapCenterY</td> <td>Map Center Y</td> <td><tt>integer</tt></td> </tr>
	/// <tr> <td>KeyMapPositiveX</td> <td>Map Positive X</td> <td> <tt>Left, Right</tt> </td> </tr>
	/// <tr> <td>KeyMapPositiveY</td> <td>Map Positive Y</td> <td> <tt>Up, Down </tt></td> </tr>
	/// </table>
	///
	/// \retval std::string Description of a datalog value.
	/// \exception CSC::Remote::InvalidArgumentException \p key is not a
	///    valid datalog key.
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Remote;
	/// extern myRemoteInterface *g_remote;
	/// void showDatalogKeyDescriptions()
	/// {
	/// 	cout << "Descriptions:" << endl;
	/// 	for (unsigned int key = static_cast<unsigned int>(KeyFirst);
	/// 	  key < static_cast<unsigned int>(KeyLast); ++key) {
	/// 		cout << g_remote->getDatalogKeyDescription(
	/// 		  static_cast<DatalogKey>(key)) << endl;
	/// 	}
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::getDatalogDescriptionKey
	/////////////////////////////////////////////////////////////////////////
	std::string getDatalogKeyDescription(DatalogKey key) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get datalog key by description
	///
	/// \param [in] description Datalog value description.
	///             CSC::Remote::Interface::getDatalogKeyDescription for a
	///             list of descriptions.
	/// \retval DatalogKey The datalog key.
	/// \exception CSC::Remote::InvalidArgumentException \p description does
	///    not match any datalog key.
	/// \see CSC::Remote::Interface::setDatalogValue
	/// \see CSC::Remote::Interface::getDatalogValue
	/// \see CSC::Remote::Interface::getDatalogDescriptionKey
	/////////////////////////////////////////////////////////////////////////
	DatalogKey getDatalogDescriptionKey(const std::string& description) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set user datalog value
	///
	/// Set an user datalog value. User datalog values do not directly
	/// correspond to any datalog record. The values are accessable within
	/// the test program and do appear in the default summary.
	///
	/// To reset (remove) a value, set to an empty string.
	///
	/// \param [in] key User datalog value key
	/// \param [in] value New value.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getUserDatalogValue
	/// \see CSC::Remote::Interface::getUserDefinedDatalogValues
	/////////////////////////////////////////////////////////////////////////
	void setUserDatalogValue(std::string key, std::string value) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get user datalog value
	///
	/// \param [in] key User datalog value key
	/// \retval std::string The value for key. If no value has been defined
	///    for key, an empty string is returned.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setUserDatalogValue
	/// \see CSC::Remote::Interface::getUserDefinedDatalogValues
	/////////////////////////////////////////////////////////////////////////
	std::string getUserDatalogValue(std::string key) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get user defined datalog values
	///
	/// Get all the user defined datalog values.
	///
	/// \retval std::map<std::string,std::string> A map of user datalog values
	///    indexed by key values.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Remote;
	/// extern myRemoteInterface *g_remote;
	/// void showUserDefinedDatalogValues()
	/// {
	/// 	std::map<std::string,std::string>values
	/// 	try {
	/// 		values = g_remote->getUserDefinedDatalogValues();
	/// 	} catch (Exception& e) {
	/// 		cerr << "Get User Defined Datalog Values: " << e.getMessage() << endl;
	/// 		return;
	/// 	}
	/// 	for (std::map<std::string,std::string>::const_iterator pos =
	/// 	  values.begin(); pos != values.end(); ++pos) {
	/// 		cout << pos->first << " = " << pos->second << endl;
	/// 	}
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::getUserDatalogValue
	/// \see CSC::Remote::Interface::setUserDatalogValue
	/////////////////////////////////////////////////////////////////////////
	std::map<std::string,std::string>getUserDefinedDatalogValues() const;

	//@ }

	/////////////////////////////////////////////////////////////////////////
	//                     *** Production Testing ***                      //
	/////////////////////////////////////////////////////////////////////////

	/// \name Production Testing
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get robot type names.
	///
	/// Gets the list of supported robot types. The Sapphire D internally
	/// supports manual testing with the robots, "Manual" and "Manual
	/// Continuous". The names of supported problers, handlers, etc. is
	/// dependent on the configuration of the CURI, <b>C</b>redence
	/// <b>U</b>nified <b>R</b>obot <b>I</b>nterFace.
	///
	/// \retval std::vector<std::string> The list of robot type names.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::setRobotType
	/// \see CSC::Remote::Interface::getRobotType
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::string>getRobotTypeNames() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set the robot type name
	///
	/// \param [in] type The robot type name.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getRobotTypeNames
	/// \see CSC::Remote::Interface::getRobotType
	/// \see CSC::Remote::Interface::getRobotGPIBAddress
	/////////////////////////////////////////////////////////////////////////
	void setRobotType(const std::string& type) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get the robot type name
	///
	/// \retval std::string The robot type name.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getRobotTypeNames
	/// \see CSC::Remote::Interface::setRobotType
	/// \see CSC::Remote::Interface::getRobotGPIBAddress
	/////////////////////////////////////////////////////////////////////////
	std::string getRobotType() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get the GPIB address for the robot.
	///
	/// \retval unsigned int The robot GPIB address.
	/// \exception CSC::Remote::InvalidArgumentException The robot type has
	///    not been set or the robot is not a GPIB device.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getRobotType
	/////////////////////////////////////////////////////////////////////////
	unsigned int getRobotGPIBAddress() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate a manual Lot Start
	///
	/// Manually generate a Lot Start event. The callback
	/// CSC::Remote::Interface::onLotStart is called upon the event.
	///
	/// Manual events should \b only be generated when using the manual
	/// testing robots, "Manual" and "Manual Continuous".
	///
	/// \param [in] id The lot id. Overrides any previous datalog value
	///             setting for KeyLotID. Default is no lot id.
	/// \param [in] mapping The mapping flag. If set to \p true, indicates
	///             map testing is being performed and a
	///             CSC::Datalog::MapConfigurationRecord is generated.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::manualLotEnd
	/// \see CSC::Remote::Interface::onLotStart
	/////////////////////////////////////////////////////////////////////////
	void manualLotStart(const std::string& id = "", bool mapping = false) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate a manual Lot End
	///
	/// Manually generate a Lot End event. The callback
	/// CSC::Remote::Interface::onLotEnd is called upon the event.
	///
	/// Manual events should \b only be generated when using the manual
	/// testing robots, "Manual" and "Manual Continuous".
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::manualLotStart
	/// \see CSC::Remote::Interface::onLotEnd
	/////////////////////////////////////////////////////////////////////////
	void manualLotEnd() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate a manual Map Start
	///
	/// Manually generate a Map Start event. The callback
	/// CSC::Remote::Interface::onMpStart is called upon the event.
	///
	/// Manual events should \b only be generated when using the manual
	/// testing robots, "Manual" and "Manual Continuous".
	///
	/// \param [in] id The map id. Default is no map id.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::manualMapEnd
	/// \see CSC::Remote::Interface::onMapStart
	/////////////////////////////////////////////////////////////////////////
	void manualMapStart(const std::string& id = "") const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate a manual Map End
	///
	/// Manually generate a Map End event. The callback
	/// CSC::Remote::Interface::onMapEnd is called upon the event.
	///
	/// Manual events should \b only be generated when using the manual
	/// testing robots, "Manual" and "Manual Continuous".
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::manualMapStart
	/// \see CSC::Remote::Interface::onMapEnd
	/////////////////////////////////////////////////////////////////////////
	void manualMapEnd() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate a manual Sublot Start
	///
	/// Manually generate a Sublot Start event. The callback
	/// CSC::Remote::Interface::onSublotStart is called upon the event.
	///
	/// Manual events should \b only be generated when using the manual
	/// testing robots, "Manual" and "Manual Continuous".
	///
	/// \param [in] id The sublot id. Default is no sublot id.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::manualSublotEnd
	/// \see CSC::Remote::Interface::onSublotStart
	/////////////////////////////////////////////////////////////////////////
	void manualSublotStart(const std::string& id = "") const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Generate a manual Sublot End
	///
	/// Manually generate a Sublot End event. The callback
	/// CSC::Remote::Interface::onSublotEnd is called upon the event.
	///
	/// Manual events should \b only be generated when using the manual
	/// testing robots, "Manual" and "Manual Continuous".
	///
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::manualSublotStart
	/// \see CSC::Remote::Interface::onSublotEnd
	/////////////////////////////////////////////////////////////////////////
	void manualSublotEnd() const;

	//@ }

	/////////////////////////////////////////////////////////////////////////
	//                         *** Callbacks ***                           //
	/////////////////////////////////////////////////////////////////////////

	/// \name Callbacks
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Test executive state callback
	///
	/// Called immediately upon a successful connection. The state is only
	/// guaranteed to be valid for the life of this callback. It can immedately
	/// change and another event will be generated.
	///
	/// If event will always be followed by
	/// CSC::Remote::Interface::onInitStatus event.
	///
	/// If state is either CSC::Remote::Loading or CSC::Remote::Running,
	/// the CSC::Remote::Interface::onInitStatus event will immediately be
	/// followed by a CSC::Remote::Interface::onTesterBusy with \p busy set
	/// to \p true.
	///
	/// \param [in] state The test executive state at the time of connect.
	/// \return void
	/// \see CSC::Remote::Interface::connect
	/// \see CSC::Remote::Interface::onInitStatus
	/////////////////////////////////////////////////////////////////////////
	virtual void onTestExecState(TestExecState state) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Test executive initialization callback
	///
	/// Called when the test executive has completed it's initialization
	/// from a successful call to CSC::Remote::Interface::connect.
	///
	/// If \p status is CSC::Remote::InitCompleted, the initialization was
	/// successful and the test executive is ready to process commands.
	///
	/// If \p status is CSC::Remote::InitError, the initialization failed
	/// and \p error contains the reason for the failure (if known). A
	/// failure for the test executive to initialize is always a fatal
	/// error and is impossible to continue on from. Most errors are
	/// catastrophic and indicate a hardware failure or some other serious
	/// condition requiring service of the system. A failed initialization
	/// will always generate a CSC::Remote::Interface::onDisconnect event as
	/// the test executive will exit closing all connections.
	///
	/// If the test executive is already running and fully initialized
	/// at the time the connection was established, this event is immediately
	/// generated with a \p status of CSC::Remote::InitCompleted.
	///
	/// \param [in] status CSC::Remote::InitCompleted is test executive
	///             successfully initialized.  Otherwise,
	///             CSC::Remote::InitError.
	/// \param [in] error The test executive error (only for \p status,
	///             CSC::Remote::InitError).
	/// \return void
	/// \see CSC::Remote::Interface::connect
	/// \see CSC::Remote::Interface::onDisconnect
	/////////////////////////////////////////////////////////////////////////
	virtual void onInitStatus(InitStatus status, const std::string& error) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Disconnect callback
	///
	/// Called if the connection to the Sapphire D test executive is closed.
	///
	/// \return void
	/// \see CSC::Remote::Interface::processInput
	/////////////////////////////////////////////////////////////////////////
	virtual void onDisconnect() {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief TSEM control mode callback
	///
	/// Called when a client has changed the TSEM control mode.
	///
	/// \return void
	/// \see CSC::Remote::Interface::setTSEMControlMode
	/////////////////////////////////////////////////////////////////////////
	virtual void onTSEMControlMode(TSEMControlMode newMode) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Tester busy callback
	///
	/// Called when the Sapphire D test executive goes busy or free. While
	/// the test executive is busy, all requests except pause and stop requests
	/// cannot be processed.
	///
	/// \param [in] busy If set to \p true, the test executive has gone busy
	///             and cannot process requests. If set to \p false, the test
	///             executive is ready to process requests.
	///
	/// \return void
	/// \see CSC::Remote::Interface::startJobLoad
	/// \see CSC::Remote::Interface::startRun
	/////////////////////////////////////////////////////////////////////////
	virtual void onTesterBusy(bool busy) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Text callback
	///
	/// Called when display text is received from the Sapphire D test executive.
    /// The test executive distinguishes between normal output, warnings and
	/// errors for display purposes in Sapphire D tools. The parameter \p type
	/// indicates the text type.
	///
	/// The test executive buffers normal text and sends the data in large
	/// messages. More than one line of text may be received at a time.
	/// Warnings and errors are sent in a single message.
	///
	/// \param [in] type The text type.
	/// \param [in] text The text.
	/// \return void
	/////////////////////////////////////////////////////////////////////////
	virtual void onText(TextType type, const std::string& text) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Load status callback
	///
	/// Called when the status of the test program load is changed. This
	/// callback is called twice. At the start of the test program load
	/// with the status, CSC::Remote::LoadStarted. And at the end of the
	/// test load. A status of CSC::Remote::LoadCompleted indicates a
	/// successful load of the test program. A status of
	/// CSC::Remote::LoadAborted inidicates the load was aborted. And a
	/// status of CSC::Remote::LoadError indicates the load failed. If
	/// the load failed, the test executive error message is in the parameter,
	/// \p error.
	///
	/// \param [in] status The current status of the test program load.
	/// \param [in] error The test executive error (only for \p status,
	///             CSC::Remote::LoadError).
	/// \return void
	/// \see CSC::Remote::Interface::startJobLoad
	/// \see CSC::Remote::Interface::requestStop
	/////////////////////////////////////////////////////////////////////////
	virtual void onLoadStatus(LoadStatus status, const std::string& error) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Run status callback
	///
	/// Called when the status of the test program execution has changed.
	/// This callback is called at least twice on the start and completion
	/// of test program execution.  If may be called additional times if the
	/// test program execution is paused and resumed.
	///
	/// \param [in] status The current status of the test program execution.
	/// \param [in] error The test executive error (only for \p status,
	///             CSC::Remote::RunError).
	/// \return void
	/// \see CSC::Remote::Interface::startRun
	/// \see CSC::Remote::Interface::pauseRun
	/// \see CSC::Remote::Interface::resumeRun
	/// \see CSC::Remote::Interface::requestStop
	/////////////////////////////////////////////////////////////////////////
	virtual void onRunStatus(RunStatus status, const std::string& error) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Alarm callback
	///
	/// Called when an alarm has been generated by either the test executive
	/// or the robot.  There are two types of alarms, critical and noncritical.
	/// A Critical alarm stops production testing until it has been cleared.
	/// Noncritical alarms are generated only by the robot and are considered
	/// informational warnings only.
	///
	/// Alarms generated by the test executive can be cleared by calling
	/// CSC::Remote::Interface::clearAlarm. Alarms generated by the robot
	/// can only be cleared on the robot.
	///
	/// \param [in] systemAlarm If set to \p true, the alarm was generated by
	///             the test executive.  Otherwise by the robot.
	/// \param [in] criticalAlarm If set to \p true, device testing has been
	///             stopped until the alarm has been cleared.
	/// \param [in] alarmText The text of the alarm
	/// \return void
	/// \see CSC::Remote::Interface::clearAlarm
	/// \see CSC::Remote::Interface::onClearAlarm
	/////////////////////////////////////////////////////////////////////////
	virtual void onAlarm(bool systemAlarm, bool criticalAlarm,
	  const std::string& alarmText) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Clear alarm callback
	///
	/// Called when an alarm has been cleared.
	///
	/// \return void
	/// \see CSC::Remote::Interface::clearAlarm
	/// \see CSC::Remote::Interface::onAlarm
	/////////////////////////////////////////////////////////////////////////
	virtual void onClearAlarm() {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Enable site callback
	///
	/// Called when a site has been enabled.
	///
	/// \param [in] siteNumber Enabled site number
	/// \return void
    /// \see CSC::Remote::Interface::getEnabledSites
    /// \see CSC::Remote::Interface::getDisabledSites
	/// \see CSC::Remote::Interface::enableSites
    /// \see CSC::Remote::Interface::disableSites 
	/////////////////////////////////////////////////////////////////////////
	virtual void onEnableSite(unsigned int siteNumber) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Disable site callback
	///
	/// Called when a site has been disabled.
	///
	/// \param [in] siteNumber Diabled site number
	/// \return void
    /// \see CSC::Remote::Interface::getEnabledSites
    /// \see CSC::Remote::Interface::getDisabledSites
	/// \see CSC::Remote::Interface::enableSites
    /// \see CSC::Remote::Interface::disableSites 
	/////////////////////////////////////////////////////////////////////////
	virtual void onDisableSite(unsigned int siteNumber) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Sites ready event callback
	///
	/// Process the sites ready event. Sites ready indicates testing is
	/// about to begin for the given sites. Use the
	/// CSC::Remote::Interface::onDeviceStart to get the information
	/// about each site being tested.
	///
	/// \param [in] siteNumbers The list of sites being tested.
	/// \return void
	/// \see CSC::Remote::Interface::onDeviceStart
	/// \see CSC::Remote::Interface::onDeviceEnd
	/// \see CSC::Remote::Interface::onEot
	/////////////////////////////////////////////////////////////////////////
	virtual void onSitesReady(const std::vector<unsigned int>& siteNumbers) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief EOT event callback
	///
	/// Process the EOT event.  EOT indicates all sites have completed
	/// testing and the parts have been binned.  Use the
	/// CSC::Remote::Interface::onDeviceEnd callback for information
	/// on each site.
	///
	/// \return void
	/// \see CSC::Remote::Interface::onDeviceEnd
	/// \see CSC::Remote::Interface::onSitesReady
	/////////////////////////////////////////////////////////////////////////
	virtual void onEot() {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Lot start event callback / no mapping
	///
	/// Process the lot start event with a non-mapping robot. The lot and site
	/// information datalog records contains all the relevant information
	/// about the lot.
	///
	/// \param [in] lotInfo The lot information datalog record.
	/// \param [in] siteInfo The site information datalog record.
	/// \return void
	/// \see CSC::Remote::Interface::onLotEnd
	/////////////////////////////////////////////////////////////////////////
	virtual void onLotStart(
	  const CSC::Datalog::LotInformationRecord& lotInfo,
	  const CSC::Datalog::SiteInformationRecord& siteInfo) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Lot start event callback / with mapping
	///
	/// Process the lot start event with a mapping robot. The lot and site
	/// information datalog records contains all the relevant information
	/// about the lot. The map configuration record contains map information.
	///
	/// \param [in] lotInfo The lot information datalog record.
	/// \param [in] siteInfo The site information datalog record.
	/// \param [in] mapConfig The map configuration datalog record.
	/// \return void
	/// \see CSC::Remote::Interface::onLotEnd
	/////////////////////////////////////////////////////////////////////////
	virtual void onLotStart(
	  const CSC::Datalog::LotInformationRecord& lotInfo,
	  const CSC::Datalog::SiteInformationRecord& siteInfo,
	  const CSC::Datalog::MapConfigurationRecord& mapConfig) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Lot end event callback
	///
	/// Process the lot end event.
	///
	/// \param [in] testSummaries Test summary datalog records. The records
	///             are ordered by test number. For each test number, ordered
	///             by site number.
	/// \param [in] hardBinSummaries Hard bin summary datalog records. The
	///             records are ordered by hard bin number. For each bin,
	///             ordered by site number.
	/// \param [in] softBinSummaries Soft bin summary datalog records. The
	///             records are ordered by soft bin number. For each bin,
	///             ordered by site number.
	/// \param [in] deviceSummaries Device summary datalog records. The records
	///             are ordered by site number.
	/// \param [in] lotResult The lot result datalog record.
	/// \return void
	/// \see CSC::Remote::Interface::onLotStart
	/////////////////////////////////////////////////////////////////////////
	virtual void onLotEnd(
	  const std::vector<CSC::Datalog::TestSummaryRecord>& testSummaries,
	  const std::vector<CSC::Datalog::HardBinSummaryRecord>& hardBinSummaries,
	  const std::vector<CSC::Datalog::SoftBinSummaryRecord>& softBinSummaries,
	  const std::vector<CSC::Datalog::DeviceSummaryRecord>& deviceSummaries,
	  const CSC::Datalog::LotResultRecord& lotResult) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Map start event callback
	///
	/// Process the map start event. The map information datalog record
	/// contains all the relevant information about the map.
	///
	/// \param [in] mapInfo The map information datalog record.
	/// \return void
	/// \see CSC::Remote::Interface::onMapEnd
	/////////////////////////////////////////////////////////////////////////
	virtual void onMapStart(
	  const CSC::Datalog::MapInformationRecord& mapInfo) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Map end event callback
	///
	/// Process the map end event. The map result datalog record contains all
	/// the relevant information about the map.
	///
	/// \param [in] mapResult The map result datalog record.
	/// \return void
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Datalog;
	/// void myRemoteInterface::onMapEnd(const MapResultRecord& mapResult)
	/// {
	/// 	cout << "--- Map Result ";
	/// 	if (mapResult.getId().empty() == false) {
	/// 		cout << "(Id: " << mapResult.getId() << ") ";
	/// 	}
	/// 	cout << "---" << endl;
	/// 	unsigned long deviceCount = mapResult.getDeviceCount() != MissingULong
	/// 	  ? 0 : mapResult.getDeviceCount();
	/// 	cout << "Device Count: " << deviceCount << endl;
	/// 	unsigned long passCount = mapResult.getGoodCount() != MissingULong
	/// 	  ? 0 : mapResult.getGoodCount();
	/// 	cout << "Pass Count  : " << passCount << endl;
	/// 	unsigned long failCount = deviceCount - passCount;
	/// 	cout << "Fail Count  : " << failCount << endl;
	/// 	cout << "Test Time: ";
	/// 	unsigned long elapsedTime = mapResult.getFinishTime() -
	/// 	  mapResult.getStartTime();
	/// 	unsigned int hours = static_cast<unsigned int>(elapsedTime / 3600);
	/// 	elapsedTime -= hours * 3600;
	/// 	unsigned int minutes = static_cast<unsigned int>(elapsedTime / 60);
	/// 	elapsedTime -= minutes * 60;
	/// 	if (hours > 0) {
	/// 		cout << hours;
	/// 		cout << (hours == 1 ? " hour, " : " hours, ");
	/// 	}
	/// 	if (minutes > 0) {
	/// 		cout << minutes;
	/// 		cout << (minutes == 1 ? " minute, " : " minutes, ");
	/// 	}
	/// 	cout << elapsedTime;
	/// 	cout << (elapsedTime == 1 ? " second" : " seconds");
	/// 	cout << endl;
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::onMapEnd
	/////////////////////////////////////////////////////////////////////////
	virtual void onMapEnd(const CSC::Datalog::MapResultRecord& mapResult) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Device start event callback
	///
	/// Process the device start event. The device information datalog record
	/// contains all the relevant information about the device.
	///
	/// \param [in] deviceInfo The device information datalog record.
	/// \return void
	/// \see CSC::Remote::Interface::onDeviceEnd
	/// \see CSC::Remote::Interface::onSitesReady
	/////////////////////////////////////////////////////////////////////////
	virtual void onDeviceStart(
	  const CSC::Datalog::DeviceInformationRecord& deviceInfo) {}

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void onTestEnd(const CSC::Datalog::TestRecord& testRecord) {}
#endif //DOXYGEN_SHOULD_SKIP_THIS

	/////////////////////////////////////////////////////////////////////////
	/// \brief Device end event callback
	///
	/// Process the device end event. The device result datalog record contains
	/// all the relevant information about the device.
	///
	/// Note the device end events are generated when I device is binned.
	/// Other sites may still be executing.  The CSC::Remote::Interface::onEot
	/// event is generated when all sites have completed testing.
	///
	/// \param [in] deviceResult The device result datalog record.
	/// \return void
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Datalog;
	/// void myRemoteInterface::onDeviceEnd(const DeviceResultRecord& deviceResult)
	/// {
	/// 	cout << "--- Device Result (Serial Number: " << deviceResult.getId()
	/// 	  << ", Site: " << deviceResult.getSiteNumber() << ") ---" << endl;
	/// 	cout << "Status: ";
	/// 	switch (deviceResult.getStatus()) {
	/// 	  case Pass: cout << "PASS"; break;
	/// 	  case Fail: cout << "FAIL"; break;
	/// 	  default: cout << "Unknown"; break;
	/// 	}
	/// 	cout << endl;
	/// 	if (deviceResult.getHardBinNumber() != MissingUInt) {
	/// 		cout << "Hard Bin: " << deviceResult.getHardBinNumber();
	/// 		switch (deviceResult.getHardBinType()) {
	/// 		  case PassBin: cout << " PASS"; break;
	/// 		  case FailBin: cout << " FAIL"; break;
	/// 		  default: cout << " Unknown"; break;
	/// 		}
	/// 		if (deviceResult.getHardBinName().empty() == false) {
	/// 			cout << " (" << deviceResult.getHardBinName() << ")";
	/// 		}
	/// 		cout << endl;
	/// 	}
	/// 	if (deviceResult.getSoftBinNumber() != MissingUInt) {
	/// 		cout << "Soft Bin: " << deviceResult.getSoftBinNumber();
	/// 		switch (deviceResult.getSoftBinType()) {
	/// 		  case PassBin: cout << "PASS"; break;
	/// 		  case FailBin: cout << "FAIL"; break;
	/// 		  default: cout << "Unknown"; break;
	/// 		}
	/// 		if (deviceResult.getSoftBinName().empty() == false) {
	/// 			cout << " (" << deviceResult.getSoftBinName() << ")";
	/// 		}
	/// 		cout << endl;
	/// 	}
	/// 	if (deviceResult.getXCoordinate() != MissingLong) {
	/// 		cout << "X: " << deviceResult.getXCoordinate();
	/// 		if (deviceResult.getYCoordinate() != MissingLong) {
	/// 			cout << " Y: " << deviceResult.getYCoordinate();
	/// 		}
	/// 		if (deviceResult.getZCoordinate() != MissingLong) {
	/// 			cout << " Z: " << deviceResult.getZCoordinate();
	/// 		}
	/// 		cout << endl;
	/// 	}
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::onDeviceStart
	/// \see CSC::Remote::Interface::onEot
	/////////////////////////////////////////////////////////////////////////
	virtual void onDeviceEnd(
	  const CSC::Datalog::DeviceResultRecord& deviceResult) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Sublot start event callback
	///
	/// Process the sublot start event. The sublot information datalog record
	/// contains all the relevant information about the sublot.
	///
	/// \param [in] sublotInfo The sublot information datalog record.
	/// \return void
	/// \see CSC::Remote::Interface::onSublotEnd
	/////////////////////////////////////////////////////////////////////////
	virtual void onSublotStart(
	  const CSC::Datalog::SublotInformationRecord& sublotInfo) {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Sublot end event callback
	///
	/// Process the sublot end event. The sublot result datalog record contains
	//  all the relevant information about the sublot.
	///
	/// \param [in] sublotResult The sublot result datalog record.
	/// \return void
	/// \par Example
	/// \code
	/// using namespace std;
	/// using namespace CSC::Datalog;
	/// void myRemoteInterface::onSublotEnd(const SublotResultRecord& sublotResult)
	/// {
	/// 	cout << "--- Sublot Result ";
	/// 	if (sublotResult.getId().empty() == false) {
	/// 		cout << "(Id: " << sublotResult.getId() << ") ";
	/// 	}
	/// 	cout << "---" << endl;
	/// 	cout << "Test Time: ";
	/// 	unsigned long elapsedTime = sublotResult.getFinishTime() -
	/// 	  sublotResult.getStartTime();
	/// 	unsigned int hours = static_cast<unsigned int>(elapsedTime / 3600);
	/// 	elapsedTime -= hours * 3600;
	/// 	unsigned int minutes = static_cast<unsigned int>(elapsedTime / 60);
	/// 	elapsedTime -= minutes * 60;
	/// 	if (hours > 0) {
	/// 		cout << hours;
	/// 		cout << (hours == 1 ? " hour, " : " hours, ");
	/// 	}
	/// 	if (minutes > 0) {
	/// 		cout << minutes;
	/// 		cout << (minutes == 1 ? " minute, " : " minutes, ");
	/// 	}
	/// 	cout << elapsedTime;
	/// 	cout << (elapsedTime == 1 ? " second" : " seconds");
	/// 	cout << endl;
	/// }
	/// \endcode
	/// \see CSC::Remote::Interface::onSublotStart
	/////////////////////////////////////////////////////////////////////////
	virtual void onSublotEnd(
	  const CSC::Datalog::SublotResultRecord& sublotResult) {}

	//@ }

	/////////////////////////////////////////////////////////////////////////
	//                       *** Miscellaneous ***                         //
	/////////////////////////////////////////////////////////////////////////

	/// \name Miscellaneous
	//@{

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get printer names
	///
	/// Get the list of available printers on the test executive host.
	///
	/// \retval std::vector<std::string> The list of printer names.
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::printFile
	/////////////////////////////////////////////////////////////////////////
	std::vector<std::string>getPrinters() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Print file
	///
	/// Submit a file to the printer. The file is printed on the test
	/// executive host.
	///
	/// \param [in] dest The name of the destination printer.
	/// \param [in] path The path to the file to print.  The path must be
	///             accessable on the test executive host.
	/// \param [in] title Optional title for print job. Default value is
	///             no title.
	/// \param [in] remove If set to \p true, remove the file after submitting
	///             it to the printer. Default value is \p false.
	/// \returns void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::getPrinters
	/////////////////////////////////////////////////////////////////////////
	std::string printFile(const std::string& dest, const std::string& path,
	  const std::string& title = "", bool remove = false);

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set TSEM control mode
	///
	/// Set the TSEM control mode.
	/// 
	/// If CSC::Remote::TSEMLocal, the test
	/// executive is under control of a local (native) controlling application.
	/// This mode does not require the application to be executing on the
	/// tester host.
	///
	/// If, CSC::Remote::TSEMRemote, the test executive is under control of
	/// TSEM controlling application. See the SEMI specification SEMI
	/// E122-0703 for details of local/remote control.
	///
	/// For Sapphire D, local and remote control is only enforced by the
	/// controlling applications.  The test executive maintains the current
	/// state and handles notification of state changes, but does not attempt
	/// to enforce control. The test executive will accept commands from any
	/// client regardless of the state.
	///
	/// Changing the mode generates a CSC::Remote::onTSEMControlMode event.
	///
	/// \param [in] mode New mode.
	/// \return void
	/// \exception CSC::Remote::NotConnectedException Not connected to the
	///    test executive.
	/// \exception CSC::Remote::SocketErrorException Error occurred on the
	///    socket while processing the request.
	/// \exception CSC::Remote::ConnectionLostException Socket connection
	///    closed by test executive.
	/// \exception CSC::Remote::TestExecutiveException A test executive error
	///    occured while processing the request.
	/// \see CSC::Remote::Interface::onTSEMControlMode
	/// \see CSC::Remote::Interface::getTSEMControlMode
	/////////////////////////////////////////////////////////////////////////
	void setTSEMControlMode(TSEMControlMode mode) const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get TSEM control mode
	///
	/// \retval CSC::Remote::TSEMLocal Test executive under control of a
	///    local application.
	/// \retval CSC::Remote::TSEMRemote Test executive under control of a
	///    TSEM application.
	/// \see CSC::Remote::Interface::onTSEMControlMode
	/// \see CSC::Remote::Interface::getTSEMControlMode
	/////////////////////////////////////////////////////////////////////////
	TSEMControlMode getTSEMControlMode() const;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Run Fixture Calibration
	/////////////////////////////////////////////////////////////////////////
	void fixtureCal() const;
	std::string getFixtureCalFlags(const std::string& jobFile) const;
	virtual void FixtureCalCompleted() {};

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void sendCommand(const std::string& command, bool wait = true,
	  bool display = false) const;
#endif //DOXYGEN_SHOULD_SKIP_THIS

	//@ }
	void SetSessionRI(int iSession, bool newSession) { m_iRemoteSession = iSession; m_newSession = newSession;};
	int getSessionNum();

protected:
	int m_iRemoteSession;
	bool m_newSession;
};

} // namespace Remote
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_REMOTE_INTERFACE_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_REMOTE_INTERFACE_H_
