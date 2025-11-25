#include "uipc/UipcClient.h"
#include "uipc/UipcException.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcTraits.h"
#include <string>
#include <vector>

#pragma once

#ifndef SUPPORTS_OVERRIDE_AND_CONSTEXPR
#if __linux__ && !defined(__clang__)
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR ((__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__) > 40600)
#else
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR 1
#endif
#endif
#ifndef CLASS_MEMBER_OVERRIDE
#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

#include "UxiDefs.h"
namespace LTXC
{
    /**
    @par Overview
    The Unison eXternal Interface (UXI) Library provides an Application
        Programmer Interface (API) through which LTX/Credence testers and
        Unison software can be accessed. The interface is provided for both
        LTX/Credence internal and external customers.
    */
    namespace Uxi
    {
        class TesterSession : public LTXC::Uipc::Client
        {
        public:
            TesterSession();
            TesterSession(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            TesterSession(const LTXC::Uipc::Object &obj);
            TesterSession &operator=(const LTXC::Uipc::Object &obj);
            virtual ~TesterSession();

            static const uint32_t uipcClassId = 3585874537U;

            /**
            @par Description
            Gets the tester's status of having loaded a test program, or not.
                        @return
                        True if a program is loaded, or false otherwise.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool b = IsLoaded();
                        @endcode
                        @par See Also
            			-  No related item.
            */
            bool IsLoaded(); 
            /**
            @par Description
            Gets the state of a tester (whether it is ready or not).
                        @return True if tester is ready, or false otherwise.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool isTesterReady = IsReady();
                        @endcode
                        @par See Also
                        -  No related item.
            */
            bool IsReady(); 
            /**
            @par Description
            Gets the username of the user that is running the currently running tester session.
                        If there is no tester session running, then it returns an empty string.
                        @return The user name of the tester session.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::string userName = GetUserName();
                        @endcode
                        @par See Also
                        - GetProgramName()
            */
            std::string GetUserName(); 
            /**
            @par Description
            Gets the name of the program loaded on the tester.
                        @return The name of the loaded program without its path.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::string progName = GetProgramName();
                        @endcode
                        @par See Also
                        - GetProgramPath()
            */
            std::string GetProgramName(); 
            /**
            This method obtains the name of the release that is running on
            the tester or simulator. If no tester session is running, then
                        an empty string is returned.
            
                        @return the release that the tester session is running
            */
            std::string GetReleaseName(); 
            /**
            This method obtains the buildnumber that is running on
            the tester or simulator. If no tester session is running or if the
                        current release has no build number, then
                        an empty string is returned.
            
                        @return the release that the tester session is running
            */
            std::string GetBuildNumber(); 
            /**
            Return true if the tester is an instance in a multi-instance config. Returns false
            for the MIU controller session or if the system is not in instancing mode.
            */
            bool IsInstance(); 
            /**
            In instancing mode, return the name of the base tester, e.g. return mytester_sim for the instance mytester_sim.0
            In non-instancing mode, return the name of the tester.
            
                        @return the base tester name
            */
            std::string GetBaseTesterName(); 
            /**
            @par Description
            Gets the test program file extension list for the provided file filter type.
            			@param Type The enum of the FileFilterType.
                        @return Return test program file extension list.
                        @par Examples
                        @code
                        std::string progPath = GetDefaultFileFilter(FF_LOAD);
                        @endcode
                        @par See Also
                        - GetProgramName()
            */
            std::string GetDefaultFileFilter(LTXC::Uxi::FileFilterType Type); 
            /**
            @par Description
            Gets the path of the program that is loaded on the tester.
                        @return The full path to the loaded program including its name.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::string progPath = GetProgramPath();
                        @endcode
                        @par See Also
                        - GetProgramName()
            */
            std::string GetProgramPath(); 
            /**
            @par Description
            Creates a program session and loads the specified program.
            			@param ProgramName The name of the program to load.
            			@param Args Additional commands to be added to the command line.
                        @return process id for loaded program.
            			@par Context
            			Not context dependent.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			string programName = "Mytest.una";
                        vector<string> args();
            			load(programName, args);
            			@endcode
            */
            int32_t LoadProgram(const std::string &ProgramName, const std::vector<std::string> &Args); 
            void NewProgram(const std::string &ProgramName, const std::vector<std::string> &Args); 
            /**
            Starts a tester tool on the current host system.
            @param Args the arguments to pass to the new process
            
                        @return the process id of the tester tool.
            
                        @note Args[0] is the name of the tester tool to execute.
            */
            int32_t StartTool(const std::vector<std::string> &Args); 
            /**
            @par Description
            Sets the engineering or production mode of operation.
                        @par Examples
                        @code
                        SetOperationMode(ProductionMode);
                        @endcode
            */
            void SetOperationMode(LTXC::Uxi::OperationMode Mode); 
            /**
            @par Description
            Get the Tester Inventory
            */
            std::string GetTesterInventory(); 
            /**
            @par Description
            Starts the SMC+ diagnostic program.
                        @param Args the arguments to pass to the process.
                        @par Examples
                        @code
                        vector<string> Args();
                        StartDiagnostics(Args, true);
                        @endcode
            */
            void StartDiagnostics(const std::vector<std::string> &Args); 
            /**
            @par Description
            Exit the process
            */
            void Exit(); 
        };

        class TesterSessionServant : virtual public LTXC::Uipc::Servant
        {
        public:
            TesterSessionServant();
            virtual ~TesterSessionServant();

            static const uint32_t uipcClassId = 3585874537U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Gets the tester's status of having loaded a test program, or not.
                        @return
                        True if a program is loaded, or false otherwise.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool b = IsLoaded();
                        @endcode
                        @par See Also
            			-  No related item.
            */
            virtual bool IsLoaded() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the state of a tester (whether it is ready or not).
                        @return True if tester is ready, or false otherwise.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool isTesterReady = IsReady();
                        @endcode
                        @par See Also
                        -  No related item.
            */
            virtual bool IsReady() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the username of the user that is running the currently running tester session.
                        If there is no tester session running, then it returns an empty string.
                        @return The user name of the tester session.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::string userName = GetUserName();
                        @endcode
                        @par See Also
                        - GetProgramName()
            */
            virtual std::string GetUserName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the name of the program loaded on the tester.
                        @return The name of the loaded program without its path.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::string progName = GetProgramName();
                        @endcode
                        @par See Also
                        - GetProgramPath()
            */
            virtual std::string GetProgramName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            This method obtains the name of the release that is running on
            the tester or simulator. If no tester session is running, then
                        an empty string is returned.
            
                        @return the release that the tester session is running
            */
            virtual std::string GetReleaseName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            This method obtains the buildnumber that is running on
            the tester or simulator. If no tester session is running or if the
                        current release has no build number, then
                        an empty string is returned.
            
                        @return the release that the tester session is running
            */
            virtual std::string GetBuildNumber() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Return true if the tester is an instance in a multi-instance config. Returns false
            for the MIU controller session or if the system is not in instancing mode.
            */
            virtual bool IsInstance() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            In instancing mode, return the name of the base tester, e.g. return mytester_sim for the instance mytester_sim.0
            In non-instancing mode, return the name of the tester.
            
                        @return the base tester name
            */
            virtual std::string GetBaseTesterName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the test program file extension list for the provided file filter type.
            			@param Type The enum of the FileFilterType.
                        @return Return test program file extension list.
                        @par Examples
                        @code
                        std::string progPath = GetDefaultFileFilter(FF_LOAD);
                        @endcode
                        @par See Also
                        - GetProgramName()
            */
            virtual std::string GetDefaultFileFilter(LTXC::Uxi::FileFilterType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the path of the program that is loaded on the tester.
                        @return The full path to the loaded program including its name.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::string progPath = GetProgramPath();
                        @endcode
                        @par See Also
                        - GetProgramName()
            */
            virtual std::string GetProgramPath() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Creates a program session and loads the specified program.
            			@param ProgramName The name of the program to load.
            			@param Args Additional commands to be added to the command line.
                        @return process id for loaded program.
            			@par Context
            			Not context dependent.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			string programName = "Mytest.una";
                        vector<string> args();
            			load(programName, args);
            			@endcode
            */
            virtual int32_t LoadProgram(std::string &&/* ProgramName*/ , std::vector<std::string> &&/* Args*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void NewProgram(std::string &&/* ProgramName*/ , std::vector<std::string> &&/* Args*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Starts a tester tool on the current host system.
            @param Args the arguments to pass to the new process
            
                        @return the process id of the tester tool.
            
                        @note Args[0] is the name of the tester tool to execute.
            */
            virtual int32_t StartTool(std::vector<std::string> &&/* Args*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the engineering or production mode of operation.
                        @par Examples
                        @code
                        SetOperationMode(ProductionMode);
                        @endcode
            */
            virtual void SetOperationMode(LTXC::Uxi::OperationMode /* Mode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Get the Tester Inventory
            */
            virtual std::string GetTesterInventory() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Starts the SMC+ diagnostic program.
                        @param Args the arguments to pass to the process.
                        @par Examples
                        @code
                        vector<string> Args();
                        StartDiagnostics(Args, true);
                        @endcode
            */
            virtual void StartDiagnostics(std::vector<std::string> &&/* Args*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Exit the process
            */
            virtual void Exit() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            TesterSessionServant(const TesterSessionServant &) = delete;
            TesterSessionServant &operator=(const TesterSessionServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ProgramSession : public LTXC::Uipc::Client
        {
        public:
            ProgramSession();
            ProgramSession(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ProgramSession(const LTXC::Uipc::Object &obj);
            ProgramSession &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ProgramSession();

            static const uint32_t uipcClassId = 1578878358U;

            /**
            @par Description
            Gets the time the current program session started (i.e program loaded).
                        @return
                        The string composed as gettimeofday()tv.sec + (tv.usec *10-6).
                        @par Context
                        This method should be called when a program is already loaded.
                        @par Examples
                        @code
                        std::string time  = GetLoadTime();
                        @endcode
                        @par See Also
                        -  IsLoaded()
            */
            std::string GetLoadTime(); 
            /**
            @par Description
            Aborts the current program load if applicable.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        program.AbortLoad();
                        @endcode
                        @par See Also
                        -  Unload()
            */
            void AbortLoad(); 
            /**
            @par Description
            Unloads the current test program.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        program.Unload();
                        @endcode
                        @par See Also
                        -  AbortLoad()
            */
            void Unload(); 
            /**
            @par Description
            Loads pre-defined objects residing in the specified program file and makes them part of the currently loaded program. \n
                        If any of the objects exist in the currently loaded program then they are replaced by the new loaded objects, losing the old data. \n
                        This is a very useful feature that allows the user to build test programs from pre-defined common objects.
                        @param ProgramName The name of the program to overlay.
                        @param AutoCompile Indicates whether or not to compile any USO found in the program.
                        @param AutoBins Indicates whether or not to create bins.
                        @param Extref Indicates whether or not to create ExternalRef for the program after overlay.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        string programName = "Mytest1.una";
                        program.Overlay(programName, false, false, true, true);
                        @endcode
                        @par See Also
                        -  Unload()
            */
            void Overlay(const std::string &ProgramName, bool AutoCompile, bool AutoBins, bool Extref, bool Wait); 
            /**
            @par Description
            Saves the specified program optionally not waiting for the action to complete.
                        @param ProgramName The name the program is to be saved as
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @param NoPrompt Do not issue an error message prompting for permission when overwriting
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        string newProgramName = "MyTest2.una";
                        program.Save(newProgramName, true);
                        @endcode
                        @par See Also
                        -  Unload()
            */
            void Save(const std::string &ProgramName, bool NoPrompt); 
            /**
            @par Description
            Resets the program that is loaded on the test head.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Reset();
                        @endcode
                        @par See Also
                        -  Start()
                        -  Restart()
            */
            void Reset(); 
            /**
            @par Description
            Gets the list of loaded sites.
                        @return The list of the loaded sites.
                                Index of each element in the array is the site number, e.g. v[1] is for site 1, v[2] is for site 2, and so on.
                                The element at index 0 is not used and its value is undetermined.
                                The "true" value means that the site is loaded.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        array<bool>  loadedSites = GetLoadedSites();
                        @endcode
                        @par See Also
                        -  GetSelectedSites()
            */
            std::vector<bool> GetLoadedSites(); 
            /**
            @par Description
            Sets the selected sites (i.e. the sites for the next execution) before the start.
                        @param Sites The array specifying which sites are to be set as selected sites.
                                         Index of each element in siteArray is the site number, e.g. v[1] is for site 1, v[2] is for site 2, etc.
                                         The element at index 0 is not used and its value is ignored.
                                         The "true" value means that the site should be set as selected site.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            			array<bool>  selectedSites = program.GetSelectedSites();
            			array<bool>  siteArray (selectedSites); // initialize the siteArray
            
            			if (siteArray[1] == true) siteArray[1] = false; // change a state of SITE_1 to unselected
            			program.SetSelectedSites(siteArray);     // set the changes
            			@endcode
            			@par See Also
            			-  GetSelectedSites()
            */
            void SetSelectedSites(const std::vector<bool> &Sites); 
            /**
            @par Description
            Gets the list of the selected sites.
            			@return The array specifying the sites which are set as selected.
            				    Index of each element in the array is the site number, e.g. v[1] is for site 1, v[2] is for site 2, and so on.
            				    The element at index 0 is not used and its value is undetermined.
            				    The "true" value means that the site is selected.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			array<bool>  selectedSites = program.GetSelectedSites();
            			@endcode
            			@par See Also
            			-  GetLoadedSites()
            			-  SetSelectedSites()
            */
            std::vector<bool> GetSelectedSites(); 
            /**
            @par Description
            Set the current display site. The display site is the site that will be used by some the Unison debug tools (e.g. WaveformCapture)
                        to select the site that is used.
            			@par Context
                        This API only works with uxi native releases, it is not implemented in the uxi2evxa bridge
            			A program should be loaded before calling this method.
            */
            void SetDisplaySite(int32_t displaySite); 
            /**
            @par Description
            Get the current display site. The display site is the site that will be used by some the Unison debug tools (e.g. WaveformCapture)
                        to select the site that is used.
            			@return the current display site
            			@par Context
                        This API only works with uxi native releases, it is not implemented in the uxi2evxa bridge
            			A program should be loaded before calling this method.
            */
            int32_t GetDisplaySite(); 
            /**
            @par Description
            Get the current shared memory segment for the Unsion tester session. This is for debug purposes only to access the shared
                        memory debug features of Unison
            			@par Context
                        This API only works with uxi native releases, it is not implemented in the uxi2evxa bridge
            			A program should be loaded before calling this method.
            */
            int32_t GetSharedMemorySegment(); 
            /**
            @par Description
            Recalibrates the tester.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			ExecuteFocusCal();
            			@endcode
            */
            void ExecuteFocusCal(); 
            /**
            @par Description
            Runs the test program.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			program.start();
            			@endcode
            			@par See Also
            			-  Restart()
            			-  Reset()
            */
            void Start(); 
            /**
            @par Description
            Restarts (starts over) the program execution and optionally waits for the run to complete.
            			@param Wait Flag to specify whether to wait for the run to complete or return immediately.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			program.Restart();
            			@endcode
            			@par See Also
            			-  Start()
            			-  Reset()
            */
            void Restart(bool Wait); 
            /**
            @par Description
            True if the program has been loaded to the point where we are ready to execute
                        the OnLoad flow. This will remain true after the OnLoad flow has been executed.
                        This is meant to be used with the -noOnLoad flag to utlrt which prevents the OnLoad
                        flow from executing automatically.
            */
            bool IsReadyForOnLoad(); 
            /**
            @par Description
            Gets the running state of the loaded program.
                        This is a safe way to poll to see if the program is running.
                        @return
                        True if the loaded program is currently running, or false otherwise.
                        @par Context
                        This method should be called when a program is already loaded.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool isRunning = IsRunning();
                        @endcode
                        @par See Also
                        -  IsLoaded()
            */
            bool IsRunning(); 
            /**
            @par Description
            Rename the test program. This changes the name of the TestProg object.
                        @param ObjName The new program name.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
            */
            void SetProgramName(const std::string &ObjName); 
            /**
            @par Description
            Executes the test flow object at the given entrypoint. It does not update execution counters and does not force a bin result.
                        @param Entry The entry point for executing the test flow.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            	        ExecuteFlow(FEP_ON_START);
                        @endcode
            */
            void ExecuteFlow(LTXC::Uxi::FlowEntryPoint Entry, bool Wait); 
            /**
            @par Description
            Executes a test flow object at the specified entry point. \n
                        Supports dlog and binning setup events.
                        @param Entry The entry point for executing the test flow.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            	        ExecuteTestFlow(FEP_ON_START);
                        @endcode
            */
            void ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint Entry, bool Wait); 
            /**
            @par Description
            Executes a test flow object at the specified entry point in instancing mode. \n
                        Supports dlog and binning setup events.
                        @param Entry The entry point for executing the test flow.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
            			This method should only be called from miuserver. This method is only implemented in utlrt in uxi native.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            	        ExecuteTestFlowInstance(FEP_ON_START);
                        @endcode
            */
            void ExecuteTestFlowInstance(LTXC::Uxi::FlowEntryPoint Entry, bool Wait); 
            /**
            @par Description
            Starts an instance of the specified Unison tool with the specified argument values.
                        @param ToolName The name of the tool.
                        @return Always returns 0.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        OpenTool("axisTool");
                        @endcode
                        @par See Also
                        - No related items.
            */
            int32_t OpenTool(const std::string &ToolName); 
            /**
            @par Description
            Starts an instance of the specified Unison tool with the specified argument value.
                        @param ObjectName The name of the object to display in the tool.
                        @return Always returns 0.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        OpenObject("axis2");
                        @endcode
                        @par See Also
                        - No related items.
            */
            int32_t OpenObject(const std::string &ObjectName); 
            /**
            @par Description
            Pauses the current lot or wafer, as well as the tester's further processing activities.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			Pause();
            			@endcode
            			@par See Also
            			-  IsPaused()
            			-  Resume()
            */
            void Pause(); 
            /**
            @par Description
            Resumes from pause current lot or wafer, as well as the tester's processing activities.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for  an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			Resume();
            			@endcode
            			@par See Also
            			-  IsPaused()
            			-  Pause()
            */
            void Resume(); 
            /**
            @par Description
            Gets the session's status of being paused or not paused.
            			@return true if the session is paused, or false otherwise.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			bool b = IsPaused();
            			@endcode
            			@par See Also
            			-  Pause()
            			-  Resume()
            */
            bool IsPaused(); 
            /**
            @par Description
            Sets the value of the specified expression to the specified value. \n
            			This changes the input string of the specified expression in the test program.
            			@param Name The expression name.
            			@param Value The expression value.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetExpression("par3", "1250*par1")
            			@endcode
            			@par See Also
                        - GetExpression()
            */
            void SetExpression(const std::string &Name, const std::string &Value); 
            /**
            @par Description
            Sets the value of the specified expression to the array of values specified, one value per site. \n
                        Site array is sized one more than the max number of sites in the program, site indexes start at 1. \n
            			This changes the input string of the specified expression in the test program.
            			@param Name The expression name.
            			@param Values The expression values.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetExpression("par3", std::vector<std::string>({"", "1250*par1", "1251*par1", "1250*par2", "1251*par3"}));
            			@endcode
            			@par See Also
                        - GetExpression()
            */
            void SetExpressionMultisite(const std::string &Name, const std::vector<std::string> &Values); 
            /**
            @par Description
            Gets the value of the specified expression and displays it with the specified display mode.
            			@param Name The name of the expression to be retreaved.
            			@param DisplayMode Specifies the mode of displaying the expression name.
                        @return The value of the specified expression in the test program.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			string expr = GetExpression("Par3", LTXC::Tsc::SHOW_EXPRESSION)
            			@endcode
            			@par See Also
                        - void SetExpression()
            */
            std::string GetExpression(const std::string &Name, LTXC::Uxi::ExpressionDisplayMode DisplayMode); 
            /**
            @par Description
            Parses the input string Name and found the names of expression enclosed in ${} .
                        @param Name The string of the list of expressions enclosed in ${}.
                        @return The values of found expressions.
                        @par Examples
                        @code
                        string expr = TranslateExprString("${TotalPassAllSites}");
                        //or get values for the list of expressions
                        expr = TranslateExprString("${TotalPassAllSites},${TotalPassAllSites}");
                        @endcode
                        @par See Also
                        - void GettExpression()
            */
            std::string TranslateExprString(const std::string &Name); 
            /**
            @par Description
            Changes all Operator Variables in the test program.
            			@param OpVars The operator variable list.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			array<Tsc::OpVarStruct> opVars = GetOpVars();
            			// change opvar name, expression, direction and mode
            			opVars[0].name             = "opVarName_1";
            			opVars[0].value_expression = "55";
            			opVars[0].direction        = LTXC::Tsc::Input;
            			opVars[0].mode             = LTXC::Tsc::Production;
            			//set the new changes;
            			SetOpVars(opVars);
            			@endcode
            			@par See Also
                        - GetOpVars()
            */
            void SetOpVars(const std::vector<LTXC::Uxi::OpVarStruct> &OpVars); 
            /**
            @par Description
            Gets all Operator Variables in the test program.
            			@return The array containing current values of all Operator Variables.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			array<Tsc::OpVarStruct> opVars = GetOpVars();
            			int count = opVars.size();
                        @endcode
            			@par See Also
                        - SetOpVars()
            */
            std::vector<LTXC::Uxi::OpVarStruct> GetOpVars(); 
            /**
            @par Description
            Sets the function fail count in the current test.
            			@param Failcount The value to be set as a string.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetFunctionFailcount("12");
            			@endcode
            			@par See Also
                        - GetFunctionFailcount()
            */
            void SetFunctionFailcount(const std::string &Failcount); 
            /**
            @par Description
            Gets the scan fail count in the current test program.
            			@return A string representing the scan fail count.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			std::string failcount = GetFunctionFailcount();
            			if (failcount != "12")
            			    do something
            			@endcode
            			@par See Also
                        - SetFunctionFailcount()
            */
            std::string GetFunctionFailcount(); 
            /**
            @par Description
            Sets the policy of the flow.
            			@param Policy The value to be set.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetFlowPolicy(FastBin);
            			@endcode
            */
            void SetFlowPolicy(LTXC::Uxi::FlowPolicy Policy); 
            LTXC::Uxi::FlowPolicy GetFlowPolicy(); 
            void SetBreak(LTXC::Uxi::DatalogFilter Filter); 
            LTXC::Uxi::DatalogFilter GetBreak(); 
            void SetTrace(LTXC::Uxi::DatalogFilter Filter); 
            LTXC::Uxi::DatalogFilter GetTrace(); 
            void SetOverride(LTXC::Uxi::DatalogFilter Filter); 
            LTXC::Uxi::DatalogFilter GetOverride(); 
            std::vector<std::string> GetBreakpointNames(); 
            void EnableBreakpoint(const std::string &Name, bool Enabled); 
            bool IsBreakpointEnabled(const std::string &Name); 
            /**
            get list of instances at breakpoint (empty if none, -1 for non-instanced)
            */
            std::vector<int32_t> GetInstancesAtBreakpoint(); 
            /**
            Get message associated with current breakpoint (empty if not at a breakpoint)
            */
            std::string GetCurrentBreakpointMessage(int32_t instance); 
            void ContinueFromBreakpoint(int32_t instance); 
            void SetComment(LTXC::Uxi::CommentType Type, const std::string &Comment); 
            std::string GetComment(LTXC::Uxi::CommentType Type); 
            void SetCounter(int32_t Counter, int32_t Value); 
            std::vector<int32_t> GetCounters(); 
            void EnablePerformanceState(LTXC::Uxi::PerformanceState State, bool Enable); 
            bool IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState State); 
            std::string GetSystemInformation(LTXC::Uxi::InformationType Type); 
            bool IsChanged(); 
            /**
            @par Description
            Exit the process
            */
            void Exit(); 
            /**
            Instancing APIs: These APIs are ONLY for miuserver, no other process should be
            calling them. They set the flag that enables instancing APIs in user code.
            */
            void StartInstance(); 
            void RestartInstance(bool Wait); 
            void ExecuteFlowInstance(LTXC::Uxi::FlowEntryPoint Entry, bool Wait); 
        };

        class ProgramSessionServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ProgramSessionServant();
            virtual ~ProgramSessionServant();

            static const uint32_t uipcClassId = 1578878358U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Gets the time the current program session started (i.e program loaded).
                        @return
                        The string composed as gettimeofday()tv.sec + (tv.usec *10-6).
                        @par Context
                        This method should be called when a program is already loaded.
                        @par Examples
                        @code
                        std::string time  = GetLoadTime();
                        @endcode
                        @par See Also
                        -  IsLoaded()
            */
            virtual std::string GetLoadTime() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Aborts the current program load if applicable.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        program.AbortLoad();
                        @endcode
                        @par See Also
                        -  Unload()
            */
            virtual void AbortLoad() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Unloads the current test program.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        program.Unload();
                        @endcode
                        @par See Also
                        -  AbortLoad()
            */
            virtual void Unload() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Loads pre-defined objects residing in the specified program file and makes them part of the currently loaded program. \n
                        If any of the objects exist in the currently loaded program then they are replaced by the new loaded objects, losing the old data. \n
                        This is a very useful feature that allows the user to build test programs from pre-defined common objects.
                        @param ProgramName The name of the program to overlay.
                        @param AutoCompile Indicates whether or not to compile any USO found in the program.
                        @param AutoBins Indicates whether or not to create bins.
                        @param Extref Indicates whether or not to create ExternalRef for the program after overlay.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        string programName = "Mytest1.una";
                        program.Overlay(programName, false, false, true, true);
                        @endcode
                        @par See Also
                        -  Unload()
            */
            virtual void Overlay(std::string &&/* ProgramName*/ , bool /* AutoCompile*/ , bool /* AutoBins*/ , bool /* Extref*/ , bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Saves the specified program optionally not waiting for the action to complete.
                        @param ProgramName The name the program is to be saved as
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @param NoPrompt Do not issue an error message prompting for permission when overwriting
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        string newProgramName = "MyTest2.una";
                        program.Save(newProgramName, true);
                        @endcode
                        @par See Also
                        -  Unload()
            */
            virtual void Save(std::string &&/* ProgramName*/ , bool /* NoPrompt*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Resets the program that is loaded on the test head.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Reset();
                        @endcode
                        @par See Also
                        -  Start()
                        -  Restart()
            */
            virtual void Reset() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of loaded sites.
                        @return The list of the loaded sites.
                                Index of each element in the array is the site number, e.g. v[1] is for site 1, v[2] is for site 2, and so on.
                                The element at index 0 is not used and its value is undetermined.
                                The "true" value means that the site is loaded.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        array<bool>  loadedSites = GetLoadedSites();
                        @endcode
                        @par See Also
                        -  GetSelectedSites()
            */
            virtual std::vector<bool> GetLoadedSites() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the selected sites (i.e. the sites for the next execution) before the start.
                        @param Sites The array specifying which sites are to be set as selected sites.
                                         Index of each element in siteArray is the site number, e.g. v[1] is for site 1, v[2] is for site 2, etc.
                                         The element at index 0 is not used and its value is ignored.
                                         The "true" value means that the site should be set as selected site.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            			array<bool>  selectedSites = program.GetSelectedSites();
            			array<bool>  siteArray (selectedSites); // initialize the siteArray
            
            			if (siteArray[1] == true) siteArray[1] = false; // change a state of SITE_1 to unselected
            			program.SetSelectedSites(siteArray);     // set the changes
            			@endcode
            			@par See Also
            			-  GetSelectedSites()
            */
            virtual void SetSelectedSites(std::vector<bool> &&/* Sites*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of the selected sites.
            			@return The array specifying the sites which are set as selected.
            				    Index of each element in the array is the site number, e.g. v[1] is for site 1, v[2] is for site 2, and so on.
            				    The element at index 0 is not used and its value is undetermined.
            				    The "true" value means that the site is selected.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			array<bool>  selectedSites = program.GetSelectedSites();
            			@endcode
            			@par See Also
            			-  GetLoadedSites()
            			-  SetSelectedSites()
            */
            virtual std::vector<bool> GetSelectedSites() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Set the current display site. The display site is the site that will be used by some the Unison debug tools (e.g. WaveformCapture)
                        to select the site that is used.
            			@par Context
                        This API only works with uxi native releases, it is not implemented in the uxi2evxa bridge
            			A program should be loaded before calling this method.
            */
            virtual void SetDisplaySite(int32_t /* displaySite*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Get the current display site. The display site is the site that will be used by some the Unison debug tools (e.g. WaveformCapture)
                        to select the site that is used.
            			@return the current display site
            			@par Context
                        This API only works with uxi native releases, it is not implemented in the uxi2evxa bridge
            			A program should be loaded before calling this method.
            */
            virtual int32_t GetDisplaySite() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Get the current shared memory segment for the Unsion tester session. This is for debug purposes only to access the shared
                        memory debug features of Unison
            			@par Context
                        This API only works with uxi native releases, it is not implemented in the uxi2evxa bridge
            			A program should be loaded before calling this method.
            */
            virtual int32_t GetSharedMemorySegment() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Recalibrates the tester.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			ExecuteFocusCal();
            			@endcode
            */
            virtual void ExecuteFocusCal() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Runs the test program.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			program.start();
            			@endcode
            			@par See Also
            			-  Restart()
            			-  Reset()
            */
            virtual void Start() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Restarts (starts over) the program execution and optionally waits for the run to complete.
            			@param Wait Flag to specify whether to wait for the run to complete or return immediately.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			program.Restart();
            			@endcode
            			@par See Also
            			-  Start()
            			-  Reset()
            */
            virtual void Restart(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            True if the program has been loaded to the point where we are ready to execute
                        the OnLoad flow. This will remain true after the OnLoad flow has been executed.
                        This is meant to be used with the -noOnLoad flag to utlrt which prevents the OnLoad
                        flow from executing automatically.
            */
            virtual bool IsReadyForOnLoad() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the running state of the loaded program.
                        This is a safe way to poll to see if the program is running.
                        @return
                        True if the loaded program is currently running, or false otherwise.
                        @par Context
                        This method should be called when a program is already loaded.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool isRunning = IsRunning();
                        @endcode
                        @par See Also
                        -  IsLoaded()
            */
            virtual bool IsRunning() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Rename the test program. This changes the name of the TestProg object.
                        @param ObjName The new program name.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
            */
            virtual void SetProgramName(std::string &&/* ObjName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Executes the test flow object at the given entrypoint. It does not update execution counters and does not force a bin result.
                        @param Entry The entry point for executing the test flow.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            	        ExecuteFlow(FEP_ON_START);
                        @endcode
            */
            virtual void ExecuteFlow(LTXC::Uxi::FlowEntryPoint /* Entry*/ , bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Executes a test flow object at the specified entry point. \n
                        Supports dlog and binning setup events.
                        @param Entry The entry point for executing the test flow.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            	        ExecuteTestFlow(FEP_ON_START);
                        @endcode
            */
            virtual void ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint /* Entry*/ , bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Executes a test flow object at the specified entry point in instancing mode. \n
                        Supports dlog and binning setup events.
                        @param Entry The entry point for executing the test flow.
                        @param Wait Indicates if the function will wait until the task is complete before returning to the caller.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
            			This method should only be called from miuserver. This method is only implemented in utlrt in uxi native.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
            	        ExecuteTestFlowInstance(FEP_ON_START);
                        @endcode
            */
            virtual void ExecuteTestFlowInstance(LTXC::Uxi::FlowEntryPoint /* Entry*/ , bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Starts an instance of the specified Unison tool with the specified argument values.
                        @param ToolName The name of the tool.
                        @return Always returns 0.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        OpenTool("axisTool");
                        @endcode
                        @par See Also
                        - No related items.
            */
            virtual int32_t OpenTool(std::string &&/* ToolName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Starts an instance of the specified Unison tool with the specified argument value.
                        @param ObjectName The name of the object to display in the tool.
                        @return Always returns 0.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        OpenObject("axis2");
                        @endcode
                        @par See Also
                        - No related items.
            */
            virtual int32_t OpenObject(std::string &&/* ObjectName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Pauses the current lot or wafer, as well as the tester's further processing activities.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			Pause();
            			@endcode
            			@par See Also
            			-  IsPaused()
            			-  Resume()
            */
            virtual void Pause() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Resumes from pause current lot or wafer, as well as the tester's processing activities.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for  an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			Resume();
            			@endcode
            			@par See Also
            			-  IsPaused()
            			-  Pause()
            */
            virtual void Resume() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the session's status of being paused or not paused.
            			@return true if the session is paused, or false otherwise.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			bool b = IsPaused();
            			@endcode
            			@par See Also
            			-  Pause()
            			-  Resume()
            */
            virtual bool IsPaused() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the value of the specified expression to the specified value. \n
            			This changes the input string of the specified expression in the test program.
            			@param Name The expression name.
            			@param Value The expression value.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetExpression("par3", "1250*par1")
            			@endcode
            			@par See Also
                        - GetExpression()
            */
            virtual void SetExpression(std::string &&/* Name*/ , std::string &&/* Value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the value of the specified expression to the array of values specified, one value per site. \n
                        Site array is sized one more than the max number of sites in the program, site indexes start at 1. \n
            			This changes the input string of the specified expression in the test program.
            			@param Name The expression name.
            			@param Values The expression values.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetExpression("par3", std::vector<std::string>({"", "1250*par1", "1251*par1", "1250*par2", "1251*par3"}));
            			@endcode
            			@par See Also
                        - GetExpression()
            */
            virtual void SetExpressionMultisite(std::string &&/* Name*/ , std::vector<std::string> &&/* Values*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the value of the specified expression and displays it with the specified display mode.
            			@param Name The name of the expression to be retreaved.
            			@param DisplayMode Specifies the mode of displaying the expression name.
                        @return The value of the specified expression in the test program.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			string expr = GetExpression("Par3", LTXC::Tsc::SHOW_EXPRESSION)
            			@endcode
            			@par See Also
                        - void SetExpression()
            */
            virtual std::string GetExpression(std::string &&/* Name*/ , LTXC::Uxi::ExpressionDisplayMode /* DisplayMode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Parses the input string Name and found the names of expression enclosed in ${} .
                        @param Name The string of the list of expressions enclosed in ${}.
                        @return The values of found expressions.
                        @par Examples
                        @code
                        string expr = TranslateExprString("${TotalPassAllSites}");
                        //or get values for the list of expressions
                        expr = TranslateExprString("${TotalPassAllSites},${TotalPassAllSites}");
                        @endcode
                        @par See Also
                        - void GettExpression()
            */
            virtual std::string TranslateExprString(std::string &&/* Name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Changes all Operator Variables in the test program.
            			@param OpVars The operator variable list.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			array<Tsc::OpVarStruct> opVars = GetOpVars();
            			// change opvar name, expression, direction and mode
            			opVars[0].name             = "opVarName_1";
            			opVars[0].value_expression = "55";
            			opVars[0].direction        = LTXC::Tsc::Input;
            			opVars[0].mode             = LTXC::Tsc::Production;
            			//set the new changes;
            			SetOpVars(opVars);
            			@endcode
            			@par See Also
                        - GetOpVars()
            */
            virtual void SetOpVars(std::vector<LTXC::Uxi::OpVarStruct> &&/* OpVars*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets all Operator Variables in the test program.
            			@return The array containing current values of all Operator Variables.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			array<Tsc::OpVarStruct> opVars = GetOpVars();
            			int count = opVars.size();
                        @endcode
            			@par See Also
                        - SetOpVars()
            */
            virtual std::vector<LTXC::Uxi::OpVarStruct> GetOpVars() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the function fail count in the current test.
            			@param Failcount The value to be set as a string.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetFunctionFailcount("12");
            			@endcode
            			@par See Also
                        - GetFunctionFailcount()
            */
            virtual void SetFunctionFailcount(std::string &&/* Failcount*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the scan fail count in the current test program.
            			@return A string representing the scan fail count.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			std::string failcount = GetFunctionFailcount();
            			if (failcount != "12")
            			    do something
            			@endcode
            			@par See Also
                        - SetFunctionFailcount()
            */
            virtual std::string GetFunctionFailcount() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the policy of the flow.
            			@param Policy The value to be set.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetFlowPolicy(FastBin);
            			@endcode
            */
            virtual void SetFlowPolicy(LTXC::Uxi::FlowPolicy /* Policy*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::Uxi::FlowPolicy GetFlowPolicy() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetBreak(LTXC::Uxi::DatalogFilter /* Filter*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::Uxi::DatalogFilter GetBreak() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetTrace(LTXC::Uxi::DatalogFilter /* Filter*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::Uxi::DatalogFilter GetTrace() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetOverride(LTXC::Uxi::DatalogFilter /* Filter*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::Uxi::DatalogFilter GetOverride() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::vector<std::string> GetBreakpointNames() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EnableBreakpoint(std::string &&/* Name*/ , bool /* Enabled*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsBreakpointEnabled(std::string &&/* Name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            get list of instances at breakpoint (empty if none, -1 for non-instanced)
            */
            virtual std::vector<int32_t> GetInstancesAtBreakpoint() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get message associated with current breakpoint (empty if not at a breakpoint)
            */
            virtual std::string GetCurrentBreakpointMessage(int32_t /* instance*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void ContinueFromBreakpoint(int32_t /* instance*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetComment(LTXC::Uxi::CommentType /* Type*/ , std::string &&/* Comment*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string GetComment(LTXC::Uxi::CommentType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetCounter(int32_t /* Counter*/ , int32_t /* Value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::vector<int32_t> GetCounters() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EnablePerformanceState(LTXC::Uxi::PerformanceState /* State*/ , bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState /* State*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string GetSystemInformation(LTXC::Uxi::InformationType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsChanged() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Exit the process
            */
            virtual void Exit() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Instancing APIs: These APIs are ONLY for miuserver, no other process should be
            calling them. They set the flag that enables instancing APIs in user code.
            */
            virtual void StartInstance() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void RestartInstance(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void ExecuteFlowInstance(LTXC::Uxi::FlowEntryPoint /* Entry*/ , bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ProgramSessionServant(const ProgramSessionServant &) = delete;
            ProgramSessionServant &operator=(const ProgramSessionServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class GemNotifyCallback : public LTXC::Uipc::Client
        {
        public:
            GemNotifyCallback();
            GemNotifyCallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            GemNotifyCallback(const LTXC::Uipc::Object &obj);
            GemNotifyCallback &operator=(const LTXC::Uipc::Object &obj);
            virtual ~GemNotifyCallback();

            static const uint32_t uipcClassId = 996908556U;

            void GemLinkStateChanged(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::GemLinkState LinkState, const std::string &Message); 
            void GemControlStateChanged(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::GemControlState ControlState, const std::string &Message); 
            void GemDefaultLinkStateChanged(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::GemLinkState LinkState, const std::string &Message); 
            void GemDefaultControlStateChanged(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::GemControlState ControlState, const std::string &Message); 
            void GemSpoolStateChanged(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::GemSpoolState SpoolState, const std::string &Message); 
            void GemTerminalMessage(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message, uint32_t MessageID); 
            void RecipeStatus(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::RecipeParseStatus ParseStatus); 
        };

        class GemNotifyCallbackServant : virtual public LTXC::Uipc::Servant
        {
        public:
            GemNotifyCallbackServant();
            virtual ~GemNotifyCallbackServant();

            static const uint32_t uipcClassId = 996908556U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void GemLinkStateChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::GemLinkState /* LinkState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void GemControlStateChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::GemControlState /* ControlState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void GemDefaultLinkStateChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::GemLinkState /* LinkState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void GemDefaultControlStateChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::GemControlState /* ControlState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void GemSpoolStateChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::GemSpoolState /* SpoolState*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void GemTerminalMessage(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ , uint32_t /* MessageID*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void RecipeStatus(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::RecipeParseStatus /* ParseStatus*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            GemNotifyCallbackServant(const GemNotifyCallbackServant &) = delete;
            GemNotifyCallbackServant &operator=(const GemNotifyCallbackServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class GemNotifyPublisher : public LTXC::Uipc::Client
        {
        public:
            GemNotifyPublisher();
            GemNotifyPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            GemNotifyPublisher(const LTXC::Uipc::Object &obj);
            GemNotifyPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~GemNotifyPublisher();

            static const uint32_t uipcClassId = 1192332922U;

            void Subscribe(const LTXC::Uxi::GemNotifyCallback &Subscriber); 
            void Unsubscribe(const LTXC::Uxi::GemNotifyCallback &Subscriber); 
        };

        class GemNotifyPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            GemNotifyPublisherServant();
            virtual ~GemNotifyPublisherServant();

            static const uint32_t uipcClassId = 1192332922U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Subscribe(const LTXC::Uxi::GemNotifyCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Unsubscribe(const LTXC::Uxi::GemNotifyCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            GemNotifyPublisherServant(const GemNotifyPublisherServant &) = delete;
            GemNotifyPublisherServant &operator=(const GemNotifyPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ProgramNotifyCallback : public LTXC::Uipc::Client
        {
        public:
            ProgramNotifyCallback();
            ProgramNotifyCallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ProgramNotifyCallback(const LTXC::Uipc::Object &obj);
            ProgramNotifyCallback &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ProgramNotifyCallback();

            static const uint32_t uipcClassId = 2977466698U;

            /**
            Breakpoint reached
            */
            void AtBreakpoint(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message, int32_t Module); 
            /**
            Breakpoint left
            */
            void LeaveBreakpoint(const LTXC::Uxi::TimestampData &Timestamp, int32_t Module); 
        };

        class ProgramNotifyCallbackServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ProgramNotifyCallbackServant();
            virtual ~ProgramNotifyCallbackServant();

            static const uint32_t uipcClassId = 2977466698U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            Breakpoint reached
            */
            virtual void AtBreakpoint(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Breakpoint left
            */
            virtual void LeaveBreakpoint(LTXC::Uxi::TimestampData &&/* Timestamp*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ProgramNotifyCallbackServant(const ProgramNotifyCallbackServant &) = delete;
            ProgramNotifyCallbackServant &operator=(const ProgramNotifyCallbackServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ProgramNotifyPublisher : public LTXC::Uipc::Client
        {
        public:
            ProgramNotifyPublisher();
            ProgramNotifyPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ProgramNotifyPublisher(const LTXC::Uipc::Object &obj);
            ProgramNotifyPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ProgramNotifyPublisher();

            static const uint32_t uipcClassId = 3626269128U;

            void Subscribe(const LTXC::Uxi::ProgramNotifyCallback &Subscriber); 
            void Unsubscribe(const LTXC::Uxi::ProgramNotifyCallback &Subscriber); 
        };

        class ProgramNotifyPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ProgramNotifyPublisherServant();
            virtual ~ProgramNotifyPublisherServant();

            static const uint32_t uipcClassId = 3626269128U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Subscribe(const LTXC::Uxi::ProgramNotifyCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Unsubscribe(const LTXC::Uxi::ProgramNotifyCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ProgramNotifyPublisherServant(const ProgramNotifyPublisherServant &) = delete;
            ProgramNotifyPublisherServant &operator=(const ProgramNotifyPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class DatalogManager : public LTXC::Uipc::Client
        {
        public:
            DatalogManager();
            DatalogManager(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            DatalogManager(const LTXC::Uipc::Object &obj);
            DatalogManager &operator=(const LTXC::Uipc::Object &obj);
            virtual ~DatalogManager();

            static const uint32_t uipcClassId = 4159879464U;

            /**
            @par Description
            Gets a list of available Datalog methods (e.g. "LTXC_Datalog:STDFV4")
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
            */
            std::vector<std::string> GetDatalogMethods(); 
            /**
            @par Description
            Sets the datalog filter.
                        @param Filter The datalog filter to be set (in tester access format).
                    	@par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                    	// See Overview for brief example code.
                        SetDatalogFilter(LTXC::Tsc::DF_Off);
                        @endcode
                        @par See Also
                        -  GetDatalogFilter()
            */
            void SetDatalogFilter(LTXC::Uxi::DatalogFilter Filter); 
            /**
            @par Description
            Gets the datalog filter.
                        @return The current datalog filter value.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                    	// See Overview for brief example code.
                        GetDatalogFilter();
                        @endcode
                        @par See Also
                        -  SetDatalogFilter()
            */
            LTXC::Uxi::DatalogFilter GetDatalogFilter(); 
            /**
            @par Description
            Sets the scan fail count in the current test.
            			@param Failcount The value to be set as a string.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetScanFailcount(12);
            			@endcode
            			@par See Also
                        - GetScanFailcount()
            */
            void SetScanFailcount(int32_t Failcount); 
            /**
            @par Description
            Gets the function fail count in the current test program.
            			@return A string representing the function fail count.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the  Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			int failcount = GetScanFailcount();
            			if (failcount != 12)
            			    do something
            			@endcode
            			@par See Also
                        - SetScanFailcount()
            */
            int32_t GetScanFailcount(); 
            /**
            @par Description
            Sets the after failcount value in the current test program.
            			@param Failcount The value to be set as a string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			setAfterFailcount(12);
            			@endcode
            */
            void SetAfterFailcount(int32_t Failcount); 
            void SetFunctionFailcount(int32_t Failcount); 
            int32_t GetFunctionFailcount(); 
            /**
            @par Description
            Gets the state of the Test Summary collection in the current test program.
                              @return A boolean representing the state of the Test Summary collection.
                              @par Context
                              A program should be loaded before calling this method.
                              @par Restrictions
                              No restrictions apply.
                              @par Errors
                              In case of an error this method throws an exception.
                              See the  Overview section for an example on how to catch the exception and get the error description string.
                              @par Examples
                              @code
                              // See Overview for brief example code.
                              bool collectSummary = GetCollectTestSummaryInfo();
                              if (collectSummary)
                                  do something
                              @endcode
            */
            bool GetCollectTestSummaryInfo(); 
            /**
            @par Description
            Sets the state of the Test Summary collection.
                              @param CollectSummaryInfo True to enable collecting Test Summary info.
                              @par Context
                              A program should be loaded before calling this method.
                              @par Restrictions
                              No restrictions apply.
                              @par Errors
                              In case of an error this method throws an exception.
                              @par Examples
                              @code
                              // See Overview for brief example code.
                              SetCollectTestSummaryInfo(true);
                              @endcode
                              @par See Also
                        - GetCollectTestSummaryInfo()
            */
            void SetCollectTestSummaryInfo(bool CollectSummaryInfo); 
            /**
            @par Description
            Gets the Datalog setup
                            @param index to specify which DatalogSetup to return.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
            */
            LTXC::Uxi::DatalogSetup GetSetup(int32_t index); 
            /**
            @par Description
            Sets a test ID for the specified stream.
                            @param index to specify which DatalogSetup to access.
                            @param Expression Specifies the datalog slot defining the stream for which test ID is to be set.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
            
                            SetTestIdFilter(1, "11");
                            @endcode
                            @par See Also
                            -  GetTestIdFilter(1)
            */
            void SetTestIdFilter(int32_t index, const std::string &Expression); 
            /**
            This API does not exist in UxiConcept.docx
            */
            std::string GetTestIdFilter(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode); 
            /**
            @par Description
            @param index to specify which DatalogSetup to access.
                            @param Expression File destination to be set inside DatalogObject.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            SetFileDestination(1, "SomeDestinationString");
                            @endcode
            
                            @par See Also
                            -  GetFileDestination(1)
            */
            void SetFileDestination(int32_t index, const std::string &Expression); 
            /**
            @par Description
            Gets the datalog file and path for the specified datalog slot.
                            @param index to specify which DatalogSetup to access.
                            @param DisplayMode Specifies the mode of displaying the datalog file and path to be returned (expression/value).
                            @return The datalog file close frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            GetFileDestination(1, LTXC::Tsc::SHOW_VALUE);
                            @endcode
                            @par See Also
                            -  SetFileDestination(1)
            */
            std::string GetFileDestination(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode); 
            /**
            @par Description
            Sets the datalog file close frequency for the specified datalog slot.
                            @param index to specify which DatalogSetup to access.
                            @param Expression The datalog file close frequency to be set.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            SetFileFrequency(1, "DlogFreq:Wafer");
                            @endcode
                            @par See Also
                            -  GetFileFrequency(1)
            */
            void SetFileFrequency(int32_t index, const std::string &Expression); 
            /**
            @par Description
            Gets the datalog file close frequency for the specified datalog slot.
                            @param index to specify which DatalogSetup to access.
                            @param DisplayMode Specifies the mode of displaying the datalog file close frequency to be returned (expression/value).
                            @return The datalog file close frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            GetFileFrequency(1, LTXC::Uxi::SHOW_VALUE);
                            @endcode
                            @par See Also
                            - SetFileFrequency(1)
            */
            std::string GetFileFrequency(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode); 
            /**
            \brief Sets the datalog method
            \sa
                        - GetSetup()
            */
            void SetMethod(int32_t index, const std::string &MethodName); 
            /**
            \brief Gets the datalog method
            \sa
                        - GetSetup()
            */
            std::string GetMethod(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode); 
            /**
            \brief Sets the datalog mode
            \sa
                        - GetSetup()
            */
            void SetMode(int32_t index, LTXC::Uxi::DatalogMode Mode); 
            /**
            \brief Gets the datalog mode
            \sa
                        - GetSetup()
            */
            LTXC::Uxi::DatalogMode GetMode(int32_t index); 
            /**
            \brief Sets the enable expression
            \sa
                        - GetSetup()
            */
            void SetEnable(int32_t index, const std::string &Expression); 
            /**
            \brief Gets the enable expression
            \sa
                        - GetSetup()
            */
            std::string GetEnable(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode); 
            /**
            @par Description
            Sets the datalog sample frequency for the stream.
                            @param index to specify which DatalogSetup to access.
                            @param Frequency The datalog sample frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            SetSampleFrequency(1, "2");
                            @endcode
                            @par See Also
                            -  GetSampleFrequency(1)
            */
            void SetSampleFrequency(int32_t index, const std::string &Frequency); 
            /**
            @par Description
            Gets the datalog sample frequency for the specified stream.
                            @param index to specify which DatalogSetup to access.
                            @return A string representing the datalog sample frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            GetSampleFrequency(0);
                            @endcode
                            @par See Also
            
                            -  SetSampleFrequency(0)
            */
            std::string GetSampleFrequency(int32_t index); 
            void SetType(int32_t index, LTXC::Uxi::DatalogType Type); 
            LTXC::Uxi::DatalogType GetType(int32_t index); 
            /**
            @par Description
            Set the Unison datalog method attribute value for the specified attribute index.
                            @param index to specify which DatalogSetup to access.
                            @param Attributes Which attribute.
                            @par Examples
                            @code
                            tester.DatalogManager().SetAttribute(0, "name", false);
                            @endcode
                            @par See Also
                            - GetAttributes()
            */
            void SetAttribute(int32_t index, const std::string &Name, bool Value); 
            /**
            @par Description
            Gets the information(name and value) for all datalog method attributes.
                            @return The array of the attributes structure.
                            @par Examples
                            @code
                            LTXC::Uxi::Datalog dlog0 = tester.DatalogManager().GetAttributes(0);
                            @endcode
                            @par See Also
                            - SetAttributes()
            */
            std::vector<LTXC::Uxi::NamedBool> GetAttributes(int32_t index); 
        };

        class DatalogManagerServant : virtual public LTXC::Uipc::Servant
        {
        public:
            DatalogManagerServant();
            virtual ~DatalogManagerServant();

            static const uint32_t uipcClassId = 4159879464U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Gets a list of available Datalog methods (e.g. "LTXC_Datalog:STDFV4")
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
            */
            virtual std::vector<std::string> GetDatalogMethods() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the datalog filter.
                        @param Filter The datalog filter to be set (in tester access format).
                    	@par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                    	// See Overview for brief example code.
                        SetDatalogFilter(LTXC::Tsc::DF_Off);
                        @endcode
                        @par See Also
                        -  GetDatalogFilter()
            */
            virtual void SetDatalogFilter(LTXC::Uxi::DatalogFilter /* Filter*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the datalog filter.
                        @return The current datalog filter value.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                    	// See Overview for brief example code.
                        GetDatalogFilter();
                        @endcode
                        @par See Also
                        -  SetDatalogFilter()
            */
            virtual LTXC::Uxi::DatalogFilter GetDatalogFilter() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the scan fail count in the current test.
            			@param Failcount The value to be set as a string.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SetScanFailcount(12);
            			@endcode
            			@par See Also
                        - GetScanFailcount()
            */
            virtual void SetScanFailcount(int32_t /* Failcount*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the function fail count in the current test program.
            			@return A string representing the function fail count.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the  Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			int failcount = GetScanFailcount();
            			if (failcount != 12)
            			    do something
            			@endcode
            			@par See Also
                        - SetScanFailcount()
            */
            virtual int32_t GetScanFailcount() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the after failcount value in the current test program.
            			@param Failcount The value to be set as a string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			setAfterFailcount(12);
            			@endcode
            */
            virtual void SetAfterFailcount(int32_t /* Failcount*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFunctionFailcount(int32_t /* Failcount*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual int32_t GetFunctionFailcount() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the state of the Test Summary collection in the current test program.
                              @return A boolean representing the state of the Test Summary collection.
                              @par Context
                              A program should be loaded before calling this method.
                              @par Restrictions
                              No restrictions apply.
                              @par Errors
                              In case of an error this method throws an exception.
                              See the  Overview section for an example on how to catch the exception and get the error description string.
                              @par Examples
                              @code
                              // See Overview for brief example code.
                              bool collectSummary = GetCollectTestSummaryInfo();
                              if (collectSummary)
                                  do something
                              @endcode
            */
            virtual bool GetCollectTestSummaryInfo() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the state of the Test Summary collection.
                              @param CollectSummaryInfo True to enable collecting Test Summary info.
                              @par Context
                              A program should be loaded before calling this method.
                              @par Restrictions
                              No restrictions apply.
                              @par Errors
                              In case of an error this method throws an exception.
                              @par Examples
                              @code
                              // See Overview for brief example code.
                              SetCollectTestSummaryInfo(true);
                              @endcode
                              @par See Also
                        - GetCollectTestSummaryInfo()
            */
            virtual void SetCollectTestSummaryInfo(bool /* CollectSummaryInfo*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the Datalog setup
                            @param index to specify which DatalogSetup to return.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
            */
            virtual LTXC::Uxi::DatalogSetup GetSetup(int32_t /* index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets a test ID for the specified stream.
                            @param index to specify which DatalogSetup to access.
                            @param Expression Specifies the datalog slot defining the stream for which test ID is to be set.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
            
                            SetTestIdFilter(1, "11");
                            @endcode
                            @par See Also
                            -  GetTestIdFilter(1)
            */
            virtual void SetTestIdFilter(int32_t /* index*/ , std::string &&/* Expression*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            This API does not exist in UxiConcept.docx
            */
            virtual std::string GetTestIdFilter(int32_t /* index*/ , LTXC::Uxi::DatalogDisplayMode /* DisplayMode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            @param index to specify which DatalogSetup to access.
                            @param Expression File destination to be set inside DatalogObject.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            SetFileDestination(1, "SomeDestinationString");
                            @endcode
            
                            @par See Also
                            -  GetFileDestination(1)
            */
            virtual void SetFileDestination(int32_t /* index*/ , std::string &&/* Expression*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the datalog file and path for the specified datalog slot.
                            @param index to specify which DatalogSetup to access.
                            @param DisplayMode Specifies the mode of displaying the datalog file and path to be returned (expression/value).
                            @return The datalog file close frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            GetFileDestination(1, LTXC::Tsc::SHOW_VALUE);
                            @endcode
                            @par See Also
                            -  SetFileDestination(1)
            */
            virtual std::string GetFileDestination(int32_t /* index*/ , LTXC::Uxi::DatalogDisplayMode /* DisplayMode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the datalog file close frequency for the specified datalog slot.
                            @param index to specify which DatalogSetup to access.
                            @param Expression The datalog file close frequency to be set.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            SetFileFrequency(1, "DlogFreq:Wafer");
                            @endcode
                            @par See Also
                            -  GetFileFrequency(1)
            */
            virtual void SetFileFrequency(int32_t /* index*/ , std::string &&/* Expression*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the datalog file close frequency for the specified datalog slot.
                            @param index to specify which DatalogSetup to access.
                            @param DisplayMode Specifies the mode of displaying the datalog file close frequency to be returned (expression/value).
                            @return The datalog file close frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            GetFileFrequency(1, LTXC::Uxi::SHOW_VALUE);
                            @endcode
                            @par See Also
                            - SetFileFrequency(1)
            */
            virtual std::string GetFileFrequency(int32_t /* index*/ , LTXC::Uxi::DatalogDisplayMode /* DisplayMode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \brief Sets the datalog method
            \sa
                        - GetSetup()
            */
            virtual void SetMethod(int32_t /* index*/ , std::string &&/* MethodName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \brief Gets the datalog method
            \sa
                        - GetSetup()
            */
            virtual std::string GetMethod(int32_t /* index*/ , LTXC::Uxi::DatalogDisplayMode /* DisplayMode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \brief Sets the datalog mode
            \sa
                        - GetSetup()
            */
            virtual void SetMode(int32_t /* index*/ , LTXC::Uxi::DatalogMode /* Mode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \brief Gets the datalog mode
            \sa
                        - GetSetup()
            */
            virtual LTXC::Uxi::DatalogMode GetMode(int32_t /* index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \brief Sets the enable expression
            \sa
                        - GetSetup()
            */
            virtual void SetEnable(int32_t /* index*/ , std::string &&/* Expression*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \brief Gets the enable expression
            \sa
                        - GetSetup()
            */
            virtual std::string GetEnable(int32_t /* index*/ , LTXC::Uxi::DatalogDisplayMode /* DisplayMode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the datalog sample frequency for the stream.
                            @param index to specify which DatalogSetup to access.
                            @param Frequency The datalog sample frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            SetSampleFrequency(1, "2");
                            @endcode
                            @par See Also
                            -  GetSampleFrequency(1)
            */
            virtual void SetSampleFrequency(int32_t /* index*/ , std::string &&/* Frequency*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the datalog sample frequency for the specified stream.
                            @param index to specify which DatalogSetup to access.
                            @return A string representing the datalog sample frequency.
                            @par Context
                            Not context dependent.
                            @par Restrictions
                            No restrictions apply.
                            @par Errors
                            In case of an error this method throws an exception.
                            @par Examples
                            @code
                            // See Overview for brief example code.
                            GetSampleFrequency(0);
                            @endcode
                            @par See Also
            
                            -  SetSampleFrequency(0)
            */
            virtual std::string GetSampleFrequency(int32_t /* index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetType(int32_t /* index*/ , LTXC::Uxi::DatalogType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::Uxi::DatalogType GetType(int32_t /* index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Set the Unison datalog method attribute value for the specified attribute index.
                            @param index to specify which DatalogSetup to access.
                            @param Attributes Which attribute.
                            @par Examples
                            @code
                            tester.DatalogManager().SetAttribute(0, "name", false);
                            @endcode
                            @par See Also
                            - GetAttributes()
            */
            virtual void SetAttribute(int32_t /* index*/ , std::string &&/* Name*/ , bool /* Value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the information(name and value) for all datalog method attributes.
                            @return The array of the attributes structure.
                            @par Examples
                            @code
                            LTXC::Uxi::Datalog dlog0 = tester.DatalogManager().GetAttributes(0);
                            @endcode
                            @par See Also
                            - SetAttributes()
            */
            virtual std::vector<LTXC::Uxi::NamedBool> GetAttributes(int32_t /* index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            DatalogManagerServant(const DatalogManagerServant &) = delete;
            DatalogManagerServant &operator=(const DatalogManagerServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class Production : public LTXC::Uipc::Client
        {
        public:
            Production();
            Production(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            Production(const LTXC::Uipc::Object &obj);
            Production &operator=(const LTXC::Uipc::Object &obj);
            virtual ~Production();

            static const uint32_t uipcClassId = 3053959598U;

            /**
            @par Description
            Gets information on all Bins in the test program. \n
            			The returned value is an std::vector of LTXC::Tsc::BinInfo structures.
            			@return The array of structures containing bin information for all bins.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
                        array<LTXC::Tsc::BinInfo>  binInfo = GetBinInfo();
            			@endcode
            			@par See Also
            			-  getLotInformation()
            */
            std::vector<LTXC::Uxi::BinInfo> GetBinInfo(); 
            /**
            @par Description
            Gets the lot information of the specified type.
            			@param Type The type of the requested information.
            			@return A string containing lot information of the specified type.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			std::string lotInfo = GetLotInformation(LTXC::Tsc::LotDevice);
            			@endcode
            			@par See Also
            			-  SetLotInformation()
            */
            std::string GetLotInformation(LTXC::Uxi::LotInfoType Type); 
            /**
            @par Description
            Sets new value for the specified Lot variable.
                        @param Type Indicates the Lot variable to be changed.
                        @param Information The new value for the variable.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        LotInfoType Type = LotLotID;
                        std::string  Information = "Lot 2";
                        SetLotInformation(Type, Information);
                        @endcode
                        @par See Also
                        -  StartOfLot()
            */
            void SetLotInformation(LTXC::Uxi::LotInfoType Type, const std::string &Information); 
            /**
            @par Description
            Sets the Lot Type for summary, either LOT or SUBLOT.
            			@param Type Determines which field to operate on.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			LTXC::Tsc::LotSummaryType Type = SUBLOT_SUMMARY;
            			SetLotTypeSummary(Type);
            			@endcode
            			@par See Also
            			-  GetLotTypeSummary()
            */
            void SetLotSummaryType(LTXC::Uxi::LotSummaryType Type); 
            /**
            @par Description
            Gets the current setting of Lot Type for summary; either LOT or SUBLOT.
            			@return The current setting of Lot Type for summary.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			LTXC::Tsc::LotSummaryType LotType = GetLotSummaryType();
            			@endcode
            			@par See Also
            			-  SetLotSummaryType()
            */
            LTXC::Uxi::LotSummaryType GetLotSummaryType(); 
            /**
            @par Description
            Issues the Start of Lot event which means that a new lot started.
                        @param LotId Indicates the lot id.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::string  lotId = "Lot_1";
                        StartOfLot(lotId);
                        @endcode
                        @par See Also
                        -  EndOfLot()
            */
            void StartOfLot(const std::string &LotId); 
            /**
            @par Description
            Issues the End of Lot event which means that the current lot has been completed.
                        @param DoFinalSummary Indicates whether a final lot summary should be taken.
                        @param Wait Indicates whether to wait LotEnd event.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        EndOfLot(true, true);
                        @endcode
                        @par See Also
                        -  StartOfLot()
            */
            void EndOfLot(bool DoFinalSummary, bool Wait); 
            /**
            @par Description
            Issues the Start of Wafer event which means that a new Wafer started.
                        @param WaferId Indicates the wafer id.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::string  waferId = "Wafer_1";
                        StartOfWafer(waferId);
                        @endcode
                        @par See Also
                        -  EndOfWafer()
            */
            void StartOfWafer(const std::string &WaferId); 
            /**
            @par Description
            Issues the End of Wafer event which means that the current wafer has been completed.
                        @param Wait Indicates whether to wait Wafer event.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        EndOfWafer(true);
                        @endcode
                        @par See Also
                        -  StartOfWafer()
            */
            void EndOfWafer(bool Wait); 
            /**
            @par Description
            Sets the current summary configuration to the specified type.
            			@param Type The summary type to be set.
            			@param Enabled Indicates whether or not to configure the current summary per site.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SummaryType summaryType = UpdateFinal;
            			enableSummary(summaryType, true);
            			@endcode
            			@par See Also
            			-  IsSummaryEnabled()
            */
            void EnableSummary(LTXC::Uxi::SummaryType Type, bool Enabled); 
            /**
            @par Description
            Checks whether the current summary configuration type matches with the specified one.
            			@param Type Specifies the summary type.
            			@return True if the current summary configuration type is equal to the specified value, or false otherwise.
                        @par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the  Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SummaryType summaryType = UpdateFinal;
            			bool summary = IsSummaryEnabled(summaryType);
            			@endcode
            			@par See Also
            			-  EnableSummary()
            */
            bool IsSummaryEnabled(LTXC::Uxi::SummaryType Type); 
            /**
            @par Description
            Requests a partial summary report.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			outputPartialSummary();
            			@endcode
            			@par See Also
            			-  OutputFinalSummary()
            */
            void OutputPartialSummary(bool Wait); 
            /**
            @par Description
            Requests a final summary report.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			outputFinalSummary();
            			@endcode
            			@par See Also
            			-  OutputPartialSummary()
            */
            void OutputFinalSummary(bool Wait); 
            /**
            @par Description
            Clears the partial summary Bin counters.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			ClearPartialSummary();
            			@endcode
            			@par See Also
            			-  ClearFinalSummary()
            */
            void ClearPartialSummary(bool Wait); 
            /**
            @par Description
            Clears the final summary Bin counters.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			ClearFinalSummary();
            			@endcode
            			@par See Also
            			-  ClearPartialSummary()
            */
            void ClearFinalSummary(bool Wait); 
            /**
            @par Description
            Get the currently active wafer descriptor. Returns a default structure if no wafer descriptor is active.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            LTXC::Uxi::WaferDescriptor GetWaferDescriptor(); 
            /**
            @par Description
            Sets the wafer coordinates.
                        @param Coordinates the wafer coordinates to set
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void SetWaferCoordinates(const std::vector<LTXC::Uxi::WaferCoordinate> &Coordinates); 
            /**
            @par Description
            Gets the wafer coordinates.
                        @param Coordinates the wafer coordinates to get
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            std::vector<LTXC::Uxi::WaferCoordinate> GetWaferCoordinates(); 
            /**
            @par Description
            Sets the wafer descriptor size information,the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param Unit Units for the WaferSize, DieHeight, DieWidth.
            			@param WaferSize Diameter of wafer.
            			@param DieHeight Die height.
            			@param DieWidth Die width.
            			@param Orientation Wafer orientation, in degrees, typically 0, 90, 180, or 270.
            			@param NumberOfDies Number of dice on the wafer
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void SetWaferInformation(LTXC::Uxi::LengthUnit Unit, double WaferSize, double DieHeight, double DieWidth, double Orientation, uint32_t NumberOfDies); 
            /**
            @par Description
            Sets the wafer descriptor size information,the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
                        @param SubstrateType Type of the substrate ("Wafer", "Strip", "Tray")
            			@param Unit Units for the WaferSize, DieHeight, DieWidth. (Inches, Centimeters, Millimeters, MilInches)
            			@param WaferSize Diameter of wafer.
            			@param DieHeight Die height.
            			@param DieWidth Die width.
                        @param NumberOfXDies
                        @param NumberOfYDies
            			@param Orientation Wafer orientation, in degrees, typically 0, 90, 180, or 270.
            			@param NumberOfDies Number of dice on the wafer
                        @param origin Substrate origin direction (LowerLeft, UpperRight, LowerRight, UpperLeft, Center)
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void SetSubstrateInformation(const std::string &SubstrateType, LTXC::Uxi::LengthUnit Unit, double WaferSize, double DieHeight, double DieWidth, uint32_t NumberOfXDies, uint32_t NumberOfYDies, double Orientation, uint32_t NumberOfDies, LTXC::Uxi::SubstrateOrigin Origin); 
            /**
            @par Description
            Sets the wafer descriptor center die information, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param X X coordinate of center die.
            			@param Y Y coordinate of center die.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferFirstDie()
            */
            void SetWaferCenterDie(int32_t X, int32_t Y); 
            /**
            @par Description
            Sets the wafer descriptor coordinate direction, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param Left If true, increment X per the cartesian system, left to right.
            			@param Up If true, increment Y per the cartesian system, bottom to top.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void SetWaferCoordDirection(bool Left, bool Up); 
            /**
            @par Description
            Sets the wafer descriptor first die, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param X X coordinate of first die.
            			@param Y Y coordinate of first die.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferCenterDie()
            */
            void SetWaferFirstDie(int32_t X, int32_t Y); 
            /**
            @par Description
            Sets the wafer descriptor reference die, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param X X coordinate of reference die.
            			@param Y Y coordinate of reference die.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferCenterDie()
            */
            void SetWaferReferenceDie(int32_t X, int32_t Y); 
            /**
            @par Description
            Gets the wafer descriptor reference die
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferCenterDie()
            */
            LTXC::Uxi::WaferCoordinate GetWaferReferenceDie(int32_t X, int32_t Y); 
            /**
            @par Description
            Sets the type of information included when the user subsequently uses the CEX "evx_summary <options>" command.
            			@param Type The summary QA production type.
            			@par Examples
            			@code
            			SetSummaryType(InlineQA);
            			@endcode
            */
            void SetSummaryType(LTXC::Uxi::SummaryQAProd Type); 
            /**
            @par Description
            Sets the state of the "Inline QA" setting, one of QA_OFF, QA_INLINE (the default), or QA_100PCT
                        @param Mode Determines which QA mode to set.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        tester.SetQAMode(QA_INLINE);
                        @endcode
                        @par See Also
                        - GetQAMode()
            */
            void SetQAMode(LTXC::Uxi::QAMode Mode); 
            /**
            @par Description
            Gets the state of the "Inline QA" setting
                        @return The current setting of QA mode.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        QAMode qaMode = tester.GetQAMode();
                        @endcode
                        @par See Also
                        - SetQAMode()
            */
            LTXC::Uxi::QAMode GetQAMode(); 
            /**
            @par Description
            Sets the "Inline QA" retest count setting.
                        @param RetestCount Determines the retest count to set.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        tester.SetQARetestCount(2);
                        @endcode
                        @par See Also
                        - GetQARetestCount()
            */
            void SetQARetestCount(uint32_t RetestCount); 
            /**
            @par Description
            Gets the "Inline QA" retest count setting.
                        @return The "Inline QA" retest count setting.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        int retestCount = tester.GetQARetestCount();
                        @endcode
                        @par See Also
                        - SetQARetestCount()
            */
            uint32_t GetQARetestCount(); 
            /**
            @par Description
            Sets the state of the "Test Sampling" of global enable setting.
                        API performs the same action as the OperatorTool Setup/Flow Control menu.
                        @param Enable State of the "Test Sampling" to set.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        EnableSampling(true);
                        @endcode
                        @par See Also
                        - IsSamplingEnabled()
            */
            void EnableSampling(bool Enable); 
            /**
            @par Description
            Gets the global enable state of the "Test Sampling".
                        @return Returns the state of the "Test Sampling" global enable.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool samplingEna = IsSamplingEnabled();
                        @endcode
                        @par See Also
                        - EnableSampling()
            */
            bool IsSamplingEnabled(); 
            /**
            @par Description
            Sets the state of the "Test Sampling" enable setting for the specified test number.
                        API is equivalent to editing the sampling columns in the active LimitTable for the specified test.
                        @param TestNumber Specified the test number for which the enable state is set.
                        @param Enable Turns on sampling for the test.
                        @par Examples
                        @code
                        EnableSampling(5,true);
                        @endcode
                        @par See Also
                        - IsSamplingEnabled()
            */
            void EnableTestSampling(int32_t TestNumber, bool Enable); 
            /**
            @par Description
            Gets the state of the "Test Sampling" Enable setting, for the specified test number.
                        @param TestNumber Specified the test number for which the Enable setting is returned.
                        @return Returns the "Test Sampling" Enable setting for the test specified test number.
                        @par Examples
                        @code
                        bool samplingEna = IsSamplingEnabled(5);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - GetSamplingInterval()
                        - GetSamplingStartAfter()
            */
            bool IsTestSamplingEnabled(int32_t TestNumber); 
            /**
            @par Description
            Gets the "Test Sampling" StartAfter setting, for the specified test number.
                        @param TestNumber Specified the test number for which the StartAfter setting is returned.
                        @return Returns the "Test Sampling" StartAfter setting, for the specified test number..
                        @par Examples
                        @code
                        int startAfter = GetSamplingStartAfter(5);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - SetSamplingStartAfter()
            */
            int32_t GetSamplingStartAfter(int32_t TestNumber); 
            /**
            @par Description
            Sets the minimum number of program runs before sampling for specified test number.
                        API is equivalent to editing the sampling columns in the active LimitTable for the specified test.
                        @param TestNumber Specified the test number.
                        @param StartAfter Sets the minimum number of program runs before enabling the test number for sampling.
                        Before this number of program runs have occurred, the tests to be sampled are run every time.
                        @par Examples
                        @code
                        SetSamplingStartAfter(5,2);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - GetSamplingStartAfter()
            */
            void SetSamplingStartAfter(int32_t TestNumber, int32_t StartAfter); 
            /**
            @par Description
            Gets the "Test Sampling" Interval setting, for the specified test number.
                        @param TestNumber Specified the test number for which the Interval setting is returned.
                        @return Returns the "Test Sampling" Interval setting, for the specified test number.
                        @par Examples
                        @code
                        int interval = GetSamplingInterval(5);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - SetSamplingInterval()
            */
            int32_t GetSamplingInterval(int32_t TestNumber); 
            /**
            @par Description
            Sets sampling period of program runs for specified test number.
                        API is equivalent to editing the sampling columns in the active LimitTable for the specified test.
                        @param TestNumber Specified the test number.
                        @param Interval Sets sampling period. The associated test is run once per this number of tested device.
                        @par Examples
                        @code
                        SetSamplingInterval(5,1);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - GetSamplingStartAfter()
            */
            void SetSamplingInterval(int32_t TestNumber, int32_t Interval); 
            /**
            @par Description
            Sets the state of the "Test Skipping" enable setting.This is used to disable skipping globally.
                        @param Enable Turns on/off the skipping globally.
                        @par Examples
                        @code
                        EnableSkipping(true);
                        @endcode
                        @par See Also
                        - IsSkippingEnabled()
            */
            void EnableSkipping(bool Enable); 
            /**
            @par Description
            Gets the globally skipping setting.
                        @return Returns the globally skipping setting.
                        @par Examples
                        @code
                        bool skipEnable = IsSkippingEnabled();
                        @endcode
                        @par See Also
                        - EnableSkipping()
            */
            bool IsSkippingEnabled(); 
            /**
            @par Description
            Sets to enable skipping for the specified test number.
                        If the Flow Control or LimitTable header enable flag are set to disable skipping this will have no effect.
                        @param TestNumber Specified the test number for which the enable skipping is set.
                        @param Enable Turns on/off the skipping of the test.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        tester.EnableSkipping(5,true);
                        @endcode
                        @par See Also
                        - IsSkippingEnabled()
            */
            void EnableTestSkipping(int32_t TestNumber, bool Enable); 
            /**
            @par Description
            Gets the skipping setting for the specified test number.
                        @param TestNumber Specified the test number for which the Enable setting is returned.
                        @return Returns the skipping setting for the specified test number.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool skipEnable = IsSkippingEnabled(5);
                        @endcode
                        @par See Also
                        - SetSkipping()
            */
            bool IsTestSkippingEnabled(int32_t TestNumber); 
            /**
            @par Description
            Gets the list of test program test numbers.
                        @return Returns the test program list of test numbers, for use with Test Sampling and Test Skipping.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        array<int> tes_numbers = GetTestNumbers();
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - EnableSkipping()
            */
            std::vector<int32_t> GetTestNumbers(); 
            /**
            @par Description
            Sets the lot retest flag.
            */
            void SetLotRetest(bool lotRetest); 
            /**
            @par Description
            Gets the lot retest flag.
            */
            bool GetLotRetest(); 
            /**
            @par Description
            Sets the list of lot retest bins by hardware bin number.
            */
            void SetLotRetestBins(const std::vector<int32_t> &bins); 
            /**
            @par Description
            Sets the list of lot retest bins by bin name.
            */
            void SetLotRetestBinNames(const std::vector<std::string> &bins); 
            /**
            @par Description
            Gets the list of lot retest bins by hardware bin number.
            */
            std::vector<int32_t> GetLotRetestBinNumbers(); 
            /**
            @par Description
            Gets the list of lot retest bins by bin name.
            */
            std::vector<std::string> GetLotRetestBinNames(); 
            /**
            Instancing APIs: These APIs are ONLY for miuserver, no other process should be
            calling them. They set the flag that enables instancing APIs in user code.
            */
            void StartOfLotInstance(const std::string &LotId); 
            void EndOfLotInstance(bool DoFinalSummary, bool Wait); 
            void StartOfWaferInstance(const std::string &WaferId); 
            void EndOfWaferInstance(bool Wait); 
            void OutputFinalSummaryInstance(bool Wait); 
        };

        class ProductionServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ProductionServant();
            virtual ~ProductionServant();

            static const uint32_t uipcClassId = 3053959598U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Gets information on all Bins in the test program. \n
            			The returned value is an std::vector of LTXC::Tsc::BinInfo structures.
            			@return The array of structures containing bin information for all bins.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
                        array<LTXC::Tsc::BinInfo>  binInfo = GetBinInfo();
            			@endcode
            			@par See Also
            			-  getLotInformation()
            */
            virtual std::vector<LTXC::Uxi::BinInfo> GetBinInfo() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the lot information of the specified type.
            			@param Type The type of the requested information.
            			@return A string containing lot information of the specified type.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			std::string lotInfo = GetLotInformation(LTXC::Tsc::LotDevice);
            			@endcode
            			@par See Also
            			-  SetLotInformation()
            */
            virtual std::string GetLotInformation(LTXC::Uxi::LotInfoType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets new value for the specified Lot variable.
                        @param Type Indicates the Lot variable to be changed.
                        @param Information The new value for the variable.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        LotInfoType Type = LotLotID;
                        std::string  Information = "Lot 2";
                        SetLotInformation(Type, Information);
                        @endcode
                        @par See Also
                        -  StartOfLot()
            */
            virtual void SetLotInformation(LTXC::Uxi::LotInfoType /* Type*/ , std::string &&/* Information*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the Lot Type for summary, either LOT or SUBLOT.
            			@param Type Determines which field to operate on.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			LTXC::Tsc::LotSummaryType Type = SUBLOT_SUMMARY;
            			SetLotTypeSummary(Type);
            			@endcode
            			@par See Also
            			-  GetLotTypeSummary()
            */
            virtual void SetLotSummaryType(LTXC::Uxi::LotSummaryType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the current setting of Lot Type for summary; either LOT or SUBLOT.
            			@return The current setting of Lot Type for summary.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			LTXC::Tsc::LotSummaryType LotType = GetLotSummaryType();
            			@endcode
            			@par See Also
            			-  SetLotSummaryType()
            */
            virtual LTXC::Uxi::LotSummaryType GetLotSummaryType() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Issues the Start of Lot event which means that a new lot started.
                        @param LotId Indicates the lot id.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::string  lotId = "Lot_1";
                        StartOfLot(lotId);
                        @endcode
                        @par See Also
                        -  EndOfLot()
            */
            virtual void StartOfLot(std::string &&/* LotId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Issues the End of Lot event which means that the current lot has been completed.
                        @param DoFinalSummary Indicates whether a final lot summary should be taken.
                        @param Wait Indicates whether to wait LotEnd event.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        EndOfLot(true, true);
                        @endcode
                        @par See Also
                        -  StartOfLot()
            */
            virtual void EndOfLot(bool /* DoFinalSummary*/ , bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Issues the Start of Wafer event which means that a new Wafer started.
                        @param WaferId Indicates the wafer id.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::string  waferId = "Wafer_1";
                        StartOfWafer(waferId);
                        @endcode
                        @par See Also
                        -  EndOfWafer()
            */
            virtual void StartOfWafer(std::string &&/* WaferId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Issues the End of Wafer event which means that the current wafer has been completed.
                        @param Wait Indicates whether to wait Wafer event.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        EndOfWafer(true);
                        @endcode
                        @par See Also
                        -  StartOfWafer()
            */
            virtual void EndOfWafer(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the current summary configuration to the specified type.
            			@param Type The summary type to be set.
            			@param Enabled Indicates whether or not to configure the current summary per site.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SummaryType summaryType = UpdateFinal;
            			enableSummary(summaryType, true);
            			@endcode
            			@par See Also
            			-  IsSummaryEnabled()
            */
            virtual void EnableSummary(LTXC::Uxi::SummaryType /* Type*/ , bool /* Enabled*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Checks whether the current summary configuration type matches with the specified one.
            			@param Type Specifies the summary type.
            			@return True if the current summary configuration type is equal to the specified value, or false otherwise.
                        @par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the  Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			SummaryType summaryType = UpdateFinal;
            			bool summary = IsSummaryEnabled(summaryType);
            			@endcode
            			@par See Also
            			-  EnableSummary()
            */
            virtual bool IsSummaryEnabled(LTXC::Uxi::SummaryType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Requests a partial summary report.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			outputPartialSummary();
            			@endcode
            			@par See Also
            			-  OutputFinalSummary()
            */
            virtual void OutputPartialSummary(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Requests a final summary report.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			outputFinalSummary();
            			@endcode
            			@par See Also
            			-  OutputPartialSummary()
            */
            virtual void OutputFinalSummary(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Clears the partial summary Bin counters.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			ClearPartialSummary();
            			@endcode
            			@par See Also
            			-  ClearFinalSummary()
            */
            virtual void ClearPartialSummary(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Clears the final summary Bin counters.
            			@param Wait Indicates if the function will wait until the task is complete before returning to the caller.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
            			ClearFinalSummary();
            			@endcode
            			@par See Also
            			-  ClearPartialSummary()
            */
            virtual void ClearFinalSummary(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Get the currently active wafer descriptor. Returns a default structure if no wafer descriptor is active.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual LTXC::Uxi::WaferDescriptor GetWaferDescriptor() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the wafer coordinates.
                        @param Coordinates the wafer coordinates to set
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetWaferCoordinates(std::vector<LTXC::Uxi::WaferCoordinate> &&/* Coordinates*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the wafer coordinates.
                        @param Coordinates the wafer coordinates to get
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::vector<LTXC::Uxi::WaferCoordinate> GetWaferCoordinates() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the wafer descriptor size information,the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param Unit Units for the WaferSize, DieHeight, DieWidth.
            			@param WaferSize Diameter of wafer.
            			@param DieHeight Die height.
            			@param DieWidth Die width.
            			@param Orientation Wafer orientation, in degrees, typically 0, 90, 180, or 270.
            			@param NumberOfDies Number of dice on the wafer
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetWaferInformation(LTXC::Uxi::LengthUnit /* Unit*/ , double /* WaferSize*/ , double /* DieHeight*/ , double /* DieWidth*/ , double /* Orientation*/ , uint32_t /* NumberOfDies*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the wafer descriptor size information,the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
                        @param SubstrateType Type of the substrate ("Wafer", "Strip", "Tray")
            			@param Unit Units for the WaferSize, DieHeight, DieWidth. (Inches, Centimeters, Millimeters, MilInches)
            			@param WaferSize Diameter of wafer.
            			@param DieHeight Die height.
            			@param DieWidth Die width.
                        @param NumberOfXDies
                        @param NumberOfYDies
            			@param Orientation Wafer orientation, in degrees, typically 0, 90, 180, or 270.
            			@param NumberOfDies Number of dice on the wafer
                        @param origin Substrate origin direction (LowerLeft, UpperRight, LowerRight, UpperLeft, Center)
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetSubstrateInformation(std::string &&/* SubstrateType*/ , LTXC::Uxi::LengthUnit /* Unit*/ , double /* WaferSize*/ , double /* DieHeight*/ , double /* DieWidth*/ , uint32_t /* NumberOfXDies*/ , uint32_t /* NumberOfYDies*/ , double /* Orientation*/ , uint32_t /* NumberOfDies*/ , LTXC::Uxi::SubstrateOrigin /* Origin*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the wafer descriptor center die information, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param X X coordinate of center die.
            			@param Y Y coordinate of center die.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferFirstDie()
            */
            virtual void SetWaferCenterDie(int32_t /* X*/ , int32_t /* Y*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the wafer descriptor coordinate direction, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param Left If true, increment X per the cartesian system, left to right.
            			@param Up If true, increment Y per the cartesian system, bottom to top.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetWaferCoordDirection(bool /* Left*/ , bool /* Up*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the wafer descriptor first die, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param X X coordinate of first die.
            			@param Y Y coordinate of first die.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferCenterDie()
            */
            virtual void SetWaferFirstDie(int32_t /* X*/ , int32_t /* Y*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the wafer descriptor reference die, the same as filling it in to the WaferMap Tool.
            			If the program does not have a wafer descriptor, one will be created named "AutoGenWaferDesc".
            			@param X X coordinate of reference die.
            			@param Y Y coordinate of reference die.
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferCenterDie()
            */
            virtual void SetWaferReferenceDie(int32_t /* X*/ , int32_t /* Y*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the wafer descriptor reference die
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			@par See Also
            			-  SetWaferCenterDie()
            */
            virtual LTXC::Uxi::WaferCoordinate GetWaferReferenceDie(int32_t /* X*/ , int32_t /* Y*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the type of information included when the user subsequently uses the CEX "evx_summary <options>" command.
            			@param Type The summary QA production type.
            			@par Examples
            			@code
            			SetSummaryType(InlineQA);
            			@endcode
            */
            virtual void SetSummaryType(LTXC::Uxi::SummaryQAProd /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the state of the "Inline QA" setting, one of QA_OFF, QA_INLINE (the default), or QA_100PCT
                        @param Mode Determines which QA mode to set.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        tester.SetQAMode(QA_INLINE);
                        @endcode
                        @par See Also
                        - GetQAMode()
            */
            virtual void SetQAMode(LTXC::Uxi::QAMode /* Mode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the state of the "Inline QA" setting
                        @return The current setting of QA mode.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        QAMode qaMode = tester.GetQAMode();
                        @endcode
                        @par See Also
                        - SetQAMode()
            */
            virtual LTXC::Uxi::QAMode GetQAMode() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the "Inline QA" retest count setting.
                        @param RetestCount Determines the retest count to set.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        tester.SetQARetestCount(2);
                        @endcode
                        @par See Also
                        - GetQARetestCount()
            */
            virtual void SetQARetestCount(uint32_t /* RetestCount*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the "Inline QA" retest count setting.
                        @return The "Inline QA" retest count setting.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        int retestCount = tester.GetQARetestCount();
                        @endcode
                        @par See Also
                        - SetQARetestCount()
            */
            virtual uint32_t GetQARetestCount() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the state of the "Test Sampling" of global enable setting.
                        API performs the same action as the OperatorTool Setup/Flow Control menu.
                        @param Enable State of the "Test Sampling" to set.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        EnableSampling(true);
                        @endcode
                        @par See Also
                        - IsSamplingEnabled()
            */
            virtual void EnableSampling(bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the global enable state of the "Test Sampling".
                        @return Returns the state of the "Test Sampling" global enable.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool samplingEna = IsSamplingEnabled();
                        @endcode
                        @par See Also
                        - EnableSampling()
            */
            virtual bool IsSamplingEnabled() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the state of the "Test Sampling" enable setting for the specified test number.
                        API is equivalent to editing the sampling columns in the active LimitTable for the specified test.
                        @param TestNumber Specified the test number for which the enable state is set.
                        @param Enable Turns on sampling for the test.
                        @par Examples
                        @code
                        EnableSampling(5,true);
                        @endcode
                        @par See Also
                        - IsSamplingEnabled()
            */
            virtual void EnableTestSampling(int32_t /* TestNumber*/ , bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the state of the "Test Sampling" Enable setting, for the specified test number.
                        @param TestNumber Specified the test number for which the Enable setting is returned.
                        @return Returns the "Test Sampling" Enable setting for the test specified test number.
                        @par Examples
                        @code
                        bool samplingEna = IsSamplingEnabled(5);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - GetSamplingInterval()
                        - GetSamplingStartAfter()
            */
            virtual bool IsTestSamplingEnabled(int32_t /* TestNumber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the "Test Sampling" StartAfter setting, for the specified test number.
                        @param TestNumber Specified the test number for which the StartAfter setting is returned.
                        @return Returns the "Test Sampling" StartAfter setting, for the specified test number..
                        @par Examples
                        @code
                        int startAfter = GetSamplingStartAfter(5);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - SetSamplingStartAfter()
            */
            virtual int32_t GetSamplingStartAfter(int32_t /* TestNumber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the minimum number of program runs before sampling for specified test number.
                        API is equivalent to editing the sampling columns in the active LimitTable for the specified test.
                        @param TestNumber Specified the test number.
                        @param StartAfter Sets the minimum number of program runs before enabling the test number for sampling.
                        Before this number of program runs have occurred, the tests to be sampled are run every time.
                        @par Examples
                        @code
                        SetSamplingStartAfter(5,2);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - GetSamplingStartAfter()
            */
            virtual void SetSamplingStartAfter(int32_t /* TestNumber*/ , int32_t /* StartAfter*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the "Test Sampling" Interval setting, for the specified test number.
                        @param TestNumber Specified the test number for which the Interval setting is returned.
                        @return Returns the "Test Sampling" Interval setting, for the specified test number.
                        @par Examples
                        @code
                        int interval = GetSamplingInterval(5);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - SetSamplingInterval()
            */
            virtual int32_t GetSamplingInterval(int32_t /* TestNumber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets sampling period of program runs for specified test number.
                        API is equivalent to editing the sampling columns in the active LimitTable for the specified test.
                        @param TestNumber Specified the test number.
                        @param Interval Sets sampling period. The associated test is run once per this number of tested device.
                        @par Examples
                        @code
                        SetSamplingInterval(5,1);
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - GetSamplingStartAfter()
            */
            virtual void SetSamplingInterval(int32_t /* TestNumber*/ , int32_t /* Interval*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the state of the "Test Skipping" enable setting.This is used to disable skipping globally.
                        @param Enable Turns on/off the skipping globally.
                        @par Examples
                        @code
                        EnableSkipping(true);
                        @endcode
                        @par See Also
                        - IsSkippingEnabled()
            */
            virtual void EnableSkipping(bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the globally skipping setting.
                        @return Returns the globally skipping setting.
                        @par Examples
                        @code
                        bool skipEnable = IsSkippingEnabled();
                        @endcode
                        @par See Also
                        - EnableSkipping()
            */
            virtual bool IsSkippingEnabled() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets to enable skipping for the specified test number.
                        If the Flow Control or LimitTable header enable flag are set to disable skipping this will have no effect.
                        @param TestNumber Specified the test number for which the enable skipping is set.
                        @param Enable Turns on/off the skipping of the test.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        tester.EnableSkipping(5,true);
                        @endcode
                        @par See Also
                        - IsSkippingEnabled()
            */
            virtual void EnableTestSkipping(int32_t /* TestNumber*/ , bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the skipping setting for the specified test number.
                        @param TestNumber Specified the test number for which the Enable setting is returned.
                        @return Returns the skipping setting for the specified test number.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        bool skipEnable = IsSkippingEnabled(5);
                        @endcode
                        @par See Also
                        - SetSkipping()
            */
            virtual bool IsTestSkippingEnabled(int32_t /* TestNumber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of test program test numbers.
                        @return Returns the test program list of test numbers, for use with Test Sampling and Test Skipping.
                        @par Context
                        A program should be loaded before calling this method.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        array<int> tes_numbers = GetTestNumbers();
                        @endcode
                        @par See Also
                        - EnableSampling()
                        - EnableSkipping()
            */
            virtual std::vector<int32_t> GetTestNumbers() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the lot retest flag.
            */
            virtual void SetLotRetest(bool /* lotRetest*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the lot retest flag.
            */
            virtual bool GetLotRetest() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the list of lot retest bins by hardware bin number.
            */
            virtual void SetLotRetestBins(std::vector<int32_t> &&/* bins*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the list of lot retest bins by bin name.
            */
            virtual void SetLotRetestBinNames(std::vector<std::string> &&/* bins*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of lot retest bins by hardware bin number.
            */
            virtual std::vector<int32_t> GetLotRetestBinNumbers() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of lot retest bins by bin name.
            */
            virtual std::vector<std::string> GetLotRetestBinNames() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Instancing APIs: These APIs are ONLY for miuserver, no other process should be
            calling them. They set the flag that enables instancing APIs in user code.
            */
            virtual void StartOfLotInstance(std::string &&/* LotId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EndOfLotInstance(bool /* DoFinalSummary*/ , bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void StartOfWaferInstance(std::string &&/* WaferId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EndOfWaferInstance(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void OutputFinalSummaryInstance(bool /* Wait*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ProductionServant(const ProductionServant &) = delete;
            ProductionServant &operator=(const ProductionServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class Profiler : public LTXC::Uipc::Client
        {
        public:
            Profiler();
            Profiler(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            Profiler(const LTXC::Uipc::Object &obj);
            Profiler &operator=(const LTXC::Uipc::Object &obj);
            virtual ~Profiler();

            static const uint32_t uipcClassId = 677443160U;

            void Start(); 
            void Stop(); 
            void Transfer(const std::string &ProfileName); 
            void Reset(); 
            void SetMode(LTXC::Uxi::ProfilerMode Mode); 
            LTXC::Uxi::ProfilerMode GetMode(); 
            void SetName(const std::string &Name); 
            std::string GetName(); 
            void SetPath(const std::string &Path); 
            std::string GetPath(); 
            void EnableAsciiWaveform(bool Enable); 
            bool IsAsciWaveformEnabled(); 
            void EnableCsv(bool Enable); 
            bool IsCsvEnabled(); 
            void EnableWaveformObjectGeneration(bool Enable); 
            bool IsWaveformObjectGenerationEnabled(); 
            void EnableHtmlSummary(bool Enable); 
            bool IsHtmlSummaryEnabled(); 
            void EnableStats(bool Enable); 
            bool IsStatsEnabled(); 
            void SetSampleSize(int32_t Size); 
            int32_t GetSampleSize(); 
            /**
            NoOut       = 0x00000000,
            DO_TIMES    = 0x00000001, // Summary sorting by times
                            DO_CALLS    = 0x00000002, // Summary sorting by calls
                            DO_NAMES    = 0x00000004, // Summary sorting by names
                            DO_WFC      = 0x00000100,
                            DO_LEVEL    = 0x00000200,
                            DO_LIST     = 0x00000400,
                            DO_NESTED   = 0x00000800,
                            DO_FUNC     = 0x00001000,
                            DO_COLLECT  = 0x00002000, // Collect data for PUT validation
                            DO_VALIDATE = 0x00004000, // validate PUT measurements
                            DO_XML      = 0x00008000, // Output PUT measurements to XML
                            DO_SUMMARY  = 0x00010000, // Output AutoProfilerSummary
                            DO_INFO     = 0x00020000, // Output info file
                            GENERATE_CSV = 0x20000000,
                            DO_HTML   = 0x80000000,   // So need summary, must be last
                            DO_ALL    = 0xFFFFFFFF
            */
            void SetPresentation(uint32_t presentation); 
            uint32_t GetPresentation(); 
        };

        class ProfilerServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ProfilerServant();
            virtual ~ProfilerServant();

            static const uint32_t uipcClassId = 677443160U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Start() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Stop() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Transfer(std::string &&/* ProfileName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Reset() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetMode(LTXC::Uxi::ProfilerMode /* Mode*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::Uxi::ProfilerMode GetMode() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetName(std::string &&/* Name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string GetName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetPath(std::string &&/* Path*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string GetPath() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EnableAsciiWaveform(bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsAsciWaveformEnabled() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EnableCsv(bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsCsvEnabled() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EnableWaveformObjectGeneration(bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsWaveformObjectGenerationEnabled() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EnableHtmlSummary(bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsHtmlSummaryEnabled() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void EnableStats(bool /* Enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual bool IsStatsEnabled() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetSampleSize(int32_t /* Size*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual int32_t GetSampleSize() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            NoOut       = 0x00000000,
            DO_TIMES    = 0x00000001, // Summary sorting by times
                            DO_CALLS    = 0x00000002, // Summary sorting by calls
                            DO_NAMES    = 0x00000004, // Summary sorting by names
                            DO_WFC      = 0x00000100,
                            DO_LEVEL    = 0x00000200,
                            DO_LIST     = 0x00000400,
                            DO_NESTED   = 0x00000800,
                            DO_FUNC     = 0x00001000,
                            DO_COLLECT  = 0x00002000, // Collect data for PUT validation
                            DO_VALIDATE = 0x00004000, // validate PUT measurements
                            DO_XML      = 0x00008000, // Output PUT measurements to XML
                            DO_SUMMARY  = 0x00010000, // Output AutoProfilerSummary
                            DO_INFO     = 0x00020000, // Output info file
                            GENERATE_CSV = 0x20000000,
                            DO_HTML   = 0x80000000,   // So need summary, must be last
                            DO_ALL    = 0xFFFFFFFF
            */
            virtual void SetPresentation(uint32_t /* presentation*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual uint32_t GetPresentation() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ProfilerServant(const ProfilerServant &) = delete;
            ProfilerServant &operator=(const ProfilerServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class Objects : public LTXC::Uipc::Client
        {
        public:
            Objects();
            Objects(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            Objects(const LTXC::Uipc::Object &obj);
            Objects &operator=(const LTXC::Uipc::Object &obj);
            virtual ~Objects();

            static const uint32_t uipcClassId = 1583992976U;

            /**
            @par Description
            Gets the name of the specified active object type.
            			@param Type The active object type.
            			@return The currently active object of the specified type.
            			@par Examples
            			@code
            			string name = GetActive(LTXC::UXI::ActiveAdapter);
            			@endcode
            			@par See Also
            			- SetActive()
            			- GetNames()
            */
            std::string GetActive(LTXC::Uxi::ObjectType Type); 
            /**
            @par Description
            Set the currently active object of the specified type.
            			@param Type  The active object type.
            			@param ObjectName The name of the active object.
            			@par Examples
            			@code
            			bool enable = SetActive(LTXC::UXI::ActiveAdapter, "ViAdapter");
            			@endcode
            			@par See Also
            			- GetActive()
            			- GetNames()
            */
            void SetActive(LTXC::Uxi::ObjectType Type, const std::string &ObjectName); 
            /**
            @par Description
            Gets the names of the specified object type.
            			@param Type Specified the type of the object.
            			@return Returns the names of the specified object type.
            			@par Examples
            			@code
            			vector<string> names = GetNames(LTXC::UXI::ActiveAdapter);
            			@endcode
            			@par See Also
            			- GetActive()
            			- SetActive
            */
            std::vector<std::string> GetNames(LTXC::Uxi::ObjectType Type); 
        };

        class ObjectsServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ObjectsServant();
            virtual ~ObjectsServant();

            static const uint32_t uipcClassId = 1583992976U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Gets the name of the specified active object type.
            			@param Type The active object type.
            			@return The currently active object of the specified type.
            			@par Examples
            			@code
            			string name = GetActive(LTXC::UXI::ActiveAdapter);
            			@endcode
            			@par See Also
            			- SetActive()
            			- GetNames()
            */
            virtual std::string GetActive(LTXC::Uxi::ObjectType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Set the currently active object of the specified type.
            			@param Type  The active object type.
            			@param ObjectName The name of the active object.
            			@par Examples
            			@code
            			bool enable = SetActive(LTXC::UXI::ActiveAdapter, "ViAdapter");
            			@endcode
            			@par See Also
            			- GetActive()
            			- GetNames()
            */
            virtual void SetActive(LTXC::Uxi::ObjectType /* Type*/ , std::string &&/* ObjectName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the names of the specified object type.
            			@param Type Specified the type of the object.
            			@return Returns the names of the specified object type.
            			@par Examples
            			@code
            			vector<string> names = GetNames(LTXC::UXI::ActiveAdapter);
            			@endcode
            			@par See Also
            			- GetActive()
            			- SetActive
            */
            virtual std::vector<std::string> GetNames(LTXC::Uxi::ObjectType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ObjectsServant(const ObjectsServant &) = delete;
            ObjectsServant &operator=(const ObjectsServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ExternalEquipmentManager : public LTXC::Uipc::Client
        {
        public:
            ExternalEquipmentManager();
            ExternalEquipmentManager(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ExternalEquipmentManager(const LTXC::Uipc::Object &obj);
            ExternalEquipmentManager &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ExternalEquipmentManager();

            static const uint32_t uipcClassId = 465082061U;

            /**
            @par Description
            Adds the named equipment object
                        @param Name the name of the new equipment module
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void AddEquipment(const std::string &Name); 
            /**
            @par Description
            Deletes the named equipment object
                        @param Name the name of the equipment to be deleted
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void DeleteEquipment(const std::string &Name); 
            /**
            @par Description
            Gets the names of all equipment objects.
                        @return the list of all the names
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            std::vector<std::string> GetEquipmentNames(); 
            /**
            @par Description
            Gets the currently active equipment object.
                        @return the name of the currently active equipment object
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            std::string GetActiveEquipment(); 
            /**
            @par Description
            Sets the currently active equipment object.
                        @param Name the name of the equipment object to use
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void SetActiveEquipment(const std::string &Name); 
            /**
            @par Description
            Sets the list of robot names.
                        @param Names the list of robot names
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void SetRobotNames(const std::vector<std::string> &Names); 
            /**
            @par Description
            Gets the list of robot names from CURI Equipment list as seen after the program is loaded.
            			@return The array of all Robot Names.
            			@par Context
            			Typically this method is used after program load while making a container.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
                        vector<string> robotNames = GetRobotNames();
            			@endcode
            			@par See Also
            			-  SetRobotNames()
            */
            std::vector<std::string> GetRobotNames(); 
            /**
            @par Description
            Sets the robot to use.
                        @param Name the name of the equipment object to access
                        @param Name the name of the robot to use
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            void SetRobot(const std::string &EquipmentName, const std::string &Name); 
            /**
            @par Description
            Gets the name of the robot being used by the equipment.
                        @param Name the name of the equipment object to access
                        @return the name of the robot being used
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            std::string GetRobot(const std::string &EquipmentName); 
            /**
            @par Description
            @param Name the name of the equipment object to access
                        Removes the robot from the equipment.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            void DeleteRobot(const std::string &EquipmentName); 
            /**
            @par Description
            Gets the options of the equipment.
                        @param Name the name of the equipment object to access
                        @return an array of option names and values
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            std::vector<LTXC::Uxi::NamedString> GetOptions(const std::string &EquipmentName); 
            /**
            @par Description
            Sets the options of the equipment.
                        @param Name the name of the equipment object to access
                        @param Options an array of option names and values
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            void SetOptions(const std::string &EquipmentName, const std::vector<LTXC::Uxi::NamedString> &Options); 
        };

        class ExternalEquipmentManagerServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ExternalEquipmentManagerServant();
            virtual ~ExternalEquipmentManagerServant();

            static const uint32_t uipcClassId = 465082061U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Adds the named equipment object
                        @param Name the name of the new equipment module
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void AddEquipment(std::string &&/* Name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Deletes the named equipment object
                        @param Name the name of the equipment to be deleted
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void DeleteEquipment(std::string &&/* Name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the names of all equipment objects.
                        @return the list of all the names
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::vector<std::string> GetEquipmentNames() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the currently active equipment object.
                        @return the name of the currently active equipment object
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::string GetActiveEquipment() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the currently active equipment object.
                        @param Name the name of the equipment object to use
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetActiveEquipment(std::string &&/* Name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the list of robot names.
                        @param Names the list of robot names
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetRobotNames(std::vector<std::string> &&/* Names*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of robot names from CURI Equipment list as seen after the program is loaded.
            			@return The array of all Robot Names.
            			@par Context
            			Typically this method is used after program load while making a container.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            			See the Overview section for an example on how to catch the exception and get the error description string.
            			@par Examples
            			@code
            			// See Overview for brief example code.
                        vector<string> robotNames = GetRobotNames();
            			@endcode
            			@par See Also
            			-  SetRobotNames()
            */
            virtual std::vector<std::string> GetRobotNames() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the robot to use.
                        @param Name the name of the equipment object to access
                        @param Name the name of the robot to use
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetRobot(std::string &&/* EquipmentName*/ , std::string &&/* Name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the name of the robot being used by the equipment.
                        @param Name the name of the equipment object to access
                        @return the name of the robot being used
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::string GetRobot(std::string &&/* EquipmentName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            @param Name the name of the equipment object to access
                        Removes the robot from the equipment.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            virtual void DeleteRobot(std::string &&/* EquipmentName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the options of the equipment.
                        @param Name the name of the equipment object to access
                        @return an array of option names and values
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::vector<LTXC::Uxi::NamedString> GetOptions(std::string &&/* EquipmentName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the options of the equipment.
                        @param Name the name of the equipment object to access
                        @param Options an array of option names and values
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SetOptions(std::string &&/* EquipmentName*/ , std::vector<LTXC::Uxi::NamedString> &&/* Options*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ExternalEquipmentManagerServant(const ExternalEquipmentManagerServant &) = delete;
            ExternalEquipmentManagerServant &operator=(const ExternalEquipmentManagerServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class Famodule : public LTXC::Uipc::Client
        {
        public:
            Famodule();
            Famodule(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            Famodule(const LTXC::Uipc::Object &obj);
            Famodule &operator=(const LTXC::Uipc::Object &obj);
            virtual ~Famodule();

            static const uint32_t uipcClassId = 936834417U;

            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @return True if Command executes successfully, false otherwise.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Invoke("suspend");
                        @endcode
            */
            bool Invoke(const std::string &Command); 
            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @param Param The string parameter.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Invoke("start", "");
                        @endcode
            */
            bool InvokeParam(const std::string &Command, const std::string &Param); 
            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @param Site The site number.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Invoke("start", 4);
                        @endcode
            */
            bool InvokeSite(const std::string &Command, uint32_t Site); 
            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @param Param The string parameter.
                        @param Site The site number.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        tester.Invoke("start", "", 4);
                        @endcode
            */
            bool InvokeParamSite(const std::string &Command, const std::string &Param, uint32_t Site); 
            /**
            @par Description
            Sets the named Token to the specified integer value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            bool SetInt(const std::string &Token, int32_t Value); 
            /**
            @par Description
            Sets the named Token to the specified integer value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @param Site the site to set
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            bool SetSiteInt(const std::string &Token, int32_t Value, uint32_t Site); 
            /**
            @par Description
            Sets the named Token to the specified text value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            bool SetString(const std::string &Token, const std::string &Value); 
            /**
            @par Description
            Sets the named Token to the specified text value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @param Site the site to set
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            bool SetSiteString(const std::string &Token, const std::string &Value, uint32_t Site); 
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            int32_t GetInt(const std::string &Token); 
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @param Site the site to access
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            int32_t GetSiteInt(const std::string &Token, uint32_t Site); 
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            std::string GetString(const std::string &Token); 
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @param Site the site to access
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            std::string GetSiteString(const std::string &Token, uint32_t Site); 
            /**
            @par Description
            Gets the list of valid robot names.
                        @return list of valid robot names
            			@par Errors
            			In case of an error this method throws an exception.
            */
            std::vector<std::string> GetEquipmentList(); 
            /**
            @par Description
            Send a command to a custom famodule.
                        @param Token the name of the token to get
                        @param Command the command string
                        @param StringParam user defined parameter of type string
                        @param LongParam user defined parameter of type int
                        @param BoolParam user defined parameter of type bool
            			@par Errors
            			In case of an error this method throws an exception.
            */
            void SendCommand(const std::string &Command, const std::string &StringParam, int32_t LongParam, bool BoolParam); 
        };

        class FamoduleServant : virtual public LTXC::Uipc::Servant
        {
        public:
            FamoduleServant();
            virtual ~FamoduleServant();

            static const uint32_t uipcClassId = 936834417U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @return True if Command executes successfully, false otherwise.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Invoke("suspend");
                        @endcode
            */
            virtual bool Invoke(std::string &&/* Command*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @param Param The string parameter.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Invoke("start", "");
                        @endcode
            */
            virtual bool InvokeParam(std::string &&/* Command*/ , std::string &&/* Param*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @param Site The site number.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        Invoke("start", 4);
                        @endcode
            */
            virtual bool InvokeSite(std::string &&/* Command*/ , uint32_t /* Site*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Invokes the specified command with the specified parameter applied to the specified site. \n
                        If the site is not specified, the method applies the command to all sites.
                        @param Command The command to Invoke.
                        @param Param The string parameter.
                        @param Site The site number.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        See the Overview section for an example on how to catch the exception and get the error description string.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        tester.Invoke("start", "", 4);
                        @endcode
            */
            virtual bool InvokeParamSite(std::string &&/* Command*/ , std::string &&/* Param*/ , uint32_t /* Site*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the named Token to the specified integer value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual bool SetInt(std::string &&/* Token*/ , int32_t /* Value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the named Token to the specified integer value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @param Site the site to set
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual bool SetSiteInt(std::string &&/* Token*/ , int32_t /* Value*/ , uint32_t /* Site*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the named Token to the specified text value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual bool SetString(std::string &&/* Token*/ , std::string &&/* Value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the named Token to the specified text value.
                        @param Token the name of the token to set
                        @param Value the value to set it to
                        @param Site the site to set
                        @return true if sucessful
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual bool SetSiteString(std::string &&/* Token*/ , std::string &&/* Value*/ , uint32_t /* Site*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual int32_t GetInt(std::string &&/* Token*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @param Site the site to access
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual int32_t GetSiteInt(std::string &&/* Token*/ , uint32_t /* Site*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::string GetString(std::string &&/* Token*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the value of the named token.
                        @param Token the name of the token to get
                        @param Site the site to access
                        @return the Token's value
            			@par Context
            			A program should be loaded before calling this method.
            			@par Restrictions
            			No restrictions apply.
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::string GetSiteString(std::string &&/* Token*/ , uint32_t /* Site*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of valid robot names.
                        @return list of valid robot names
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual std::vector<std::string> GetEquipmentList() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Send a command to a custom famodule.
                        @param Token the name of the token to get
                        @param Command the command string
                        @param StringParam user defined parameter of type string
                        @param LongParam user defined parameter of type int
                        @param BoolParam user defined parameter of type bool
            			@par Errors
            			In case of an error this method throws an exception.
            */
            virtual void SendCommand(std::string &&/* Command*/ , std::string &&/* StringParam*/ , int32_t /* LongParam*/ , bool /* BoolParam*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            FamoduleServant(const FamoduleServant &) = delete;
            FamoduleServant &operator=(const FamoduleServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ImaServerCtrl : public LTXC::Uipc::Client
        {
        public:
            ImaServerCtrl();
            ImaServerCtrl(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ImaServerCtrl(const LTXC::Uipc::Object &obj);
            ImaServerCtrl &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ImaServerCtrl();

            static const uint32_t uipcClassId = 785528233U;

            /**
            @par Description
            Reconnects to the same tester whose name was used to create the Tester object.
                    	@param Timeout The number of seconds to wait for connection.
                    	@par Context
                    	Calling this method makes sense when the tester sessions has been started already.
                    	@par Restrictions
                    	No restrictions apply.
                    	@par Errors
                    	In case of an error this method throws an exception.
                    	@par Examples
                    	@code
                    	// For the context see example in Overview.
                    	Reconnect();
                    	@endcode
            */
            void Reconnect(int32_t Timeout); 
            /**
            @par Description
            Writes the specified formatted string to the standard I/O (stdout) of the test program.
                        @param Streams The stream list to write to.
                        @param Text A format string.
                        @param Module IMA module number.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        This method can be used only in IMA version.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        int num = 1;
                        vector<StreamType> streams();
                        streams.push_back(IO_STREAM_STDOUT);
                        WritelnWithModule(streams, "This is formatted string number %d\n", num);
                        @endcode
            */
            void WriteLineWithModule(const std::vector<LTXC::Uxi::StreamType> &Streams, const std::string &Text, int32_t Module); 
        };

        class ImaServerCtrlServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ImaServerCtrlServant();
            virtual ~ImaServerCtrlServant();

            static const uint32_t uipcClassId = 785528233U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Reconnects to the same tester whose name was used to create the Tester object.
                    	@param Timeout The number of seconds to wait for connection.
                    	@par Context
                    	Calling this method makes sense when the tester sessions has been started already.
                    	@par Restrictions
                    	No restrictions apply.
                    	@par Errors
                    	In case of an error this method throws an exception.
                    	@par Examples
                    	@code
                    	// For the context see example in Overview.
                    	Reconnect();
                    	@endcode
            */
            virtual void Reconnect(int32_t /* Timeout*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Writes the specified formatted string to the standard I/O (stdout) of the test program.
                        @param Streams The stream list to write to.
                        @param Text A format string.
                        @param Module IMA module number.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        This method can be used only in IMA version.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        int num = 1;
                        vector<StreamType> streams();
                        streams.push_back(IO_STREAM_STDOUT);
                        WritelnWithModule(streams, "This is formatted string number %d\n", num);
                        @endcode
            */
            virtual void WriteLineWithModule(std::vector<LTXC::Uxi::StreamType> &&/* Streams*/ , std::string &&/* Text*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ImaServerCtrlServant(const ImaServerCtrlServant &) = delete;
            ImaServerCtrlServant &operator=(const ImaServerCtrlServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class StateCallback : public LTXC::Uipc::Client
        {
        public:
            StateCallback();
            StateCallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            StateCallback(const LTXC::Uipc::Object &obj);
            StateCallback &operator=(const LTXC::Uipc::Object &obj);
            virtual ~StateCallback();

            static const uint32_t uipcClassId = 1084599402U;

            /**
            @par Description
            This method is called when a program has begun loading.
                        @param ProgramPath the loading program name
                        @par Examples
            */
            void ProgramLoading(const LTXC::Uxi::TimestampData &Timestamp, const std::string &ProgramPath); 
            /**
            @par Description
            This method is called when a program has completed loading.
                        @param ProgramName the loaded program name.
                        @par Examples
            */
            void ProgramLoaded(const LTXC::Uxi::TimestampData &Timestamp, const std::string &ProgramName); 
            /**
            @par Description
            This method is called when a program has aborted to load.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void ProgramLoadAborted(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when a program has completed unloading.
                        @par Examples
            */
            void ProgramUnloaded(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a program has begun saving.
                        @par Examples
            */
            void ProgramSaving(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a program has completed saving.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void ProgramSaved(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when a program has begun unloading.
                        @par Examples
            */
            void ProgramUnloading(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a program fails to load.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void ProgramLoadFailed(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when a program has begun executing.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void ProgramStarting(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when a program has begun resetting.
                        @par Examples
            */
            void ProgramResetting(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a program has completed resetting.
                        @par Examples
            */
            void ProgramResetDone(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a program has begun focus calibration.
                        @par Examples
            */
            void FocusCalibrating(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a pattern has begun loading.
                        @par Examples
            */
            void PatternLoading(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when timing resolution has begun.
                        @par Examples
            */
            void ResolvingTiming(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when an datalog has been changed.
                        @par Examples
            */
            void DatalogFileClosed(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Type, const std::string &Filename, const std::string &TempFilename); 
            /**
            @par Description
            This method is called when an datalog has been changed.
                        @par Examples
            */
            void DatalogFileOpened(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Type, const std::string &Filename, const std::string &TempFilename); 
            /**
            @par Description
            This method is called when an expression has been changed.
                        @par Examples
            */
            void ExpressionChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::string &ObjectName, const std::string &ExpressionName, const std::string &ExpressionValue, int32_t Site); 
            /**
            @par Description
            This method is called when an object has been changed.
                        @par Examples
            */
            void ObjectChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::string &ObjectName); 
            /**
            @par Description
            This method is called when the datalog filter has been changed.
                        Note: DatalogFilter is only correct with U2023 and later. Older builds
                        will receive DatalogFilter::Clear
                        @par Examples
            */
            void DatalogFilterChanged(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::DatalogFilter Filter); 
            /**
            @par Description
            This method is called when the datalog fail override filter has been changed.
                        @par Examples
            */
            void DatalogFailOverrideFilterChanged(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a breakpoint has been changed.
                        @par Examples
            */
            void BreakpointChanged(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when focus calibration has been completed.
                        @par Examples
            */
            void FocusCalibrationDone(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @todo
            */
            void TransferProfile(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the program is ready to be executed.
                        @par Examples
            */
            void ProgramReady(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the program has begin running.
                        @par Examples
            */
            void ProgramRunning(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called during program loading.
                        This legacy notification only provides utlrt load progress.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void ProgramLoadContinuing(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method provides a progress indication for overall startup and load
                        @param Index from 1 to 100, the overall load progress
                        @param Message the message may contain further status information
            */
            void ProgramLoadProgress(const LTXC::Uxi::TimestampData &Timestamp, int32_t Index, const std::string &Message); 
            /**
            @par Description
            This method is called when the program has begun validating.
                        @par Examples
            */
            void ProgramValidating(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @todo
            */
            void PatternLoadingOnDemand(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called during pattern loading.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void PatternLoadContinuing(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called during program saving.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void ProgramSaveContinuing(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called during program overlaying.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void ProgramOverlayContinuing(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when a breakpoint is reached.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void AtBreakpoint(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message, int32_t Module); 
            /**
            @par Description
            This method is called when the datalog summary has been completed.
                        @par Examples
            */
            void SummaryCompleted(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the operator name has changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void OperatorChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when the lot ID has changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void LotIdChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when a lot has started.
                        @param LotId the lot ID.
                        @par Examples
            */
            void LotStart(const LTXC::Uxi::TimestampData &Timestamp, const std::string &LotId); 
            /**
            @par Description
            This method is called when a lot has ended.
                        @param LotId the lot ID.
                        @par Examples
            */
            void LotEnd(const LTXC::Uxi::TimestampData &Timestamp, const std::string &LotId); 
            /**
            @par Description
            This method is called when the sub-lot ID has changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void SublotIdChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @todo
            */
            void WaitData(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when focus calibration is starting.
                        @par Examples
            */
            void FocusCalibrationBeginning(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a power fault is detected.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void PowerFault(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when beginning to compile a testprogram library.
                        @par Examples
            */
            void LibraryCompiling(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when testprogram library compilation has been completed.
                        @par Examples
            */
            void LibraryCompiled(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the robot has been changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            void RobotChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
            /**
            @par Description
            This method is called when an operator variable has been set.
                        @par Examples
            */
            void OpVarSet(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when a pattern has begun compiling.
                        @par Examples
            */
            void PatternCompiling(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when pattern compilation has completed.
                        @par Examples
            */
            void PatternCompiled(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the SN_PROGRAM_RUN_DONE notification is generated indicating that the test has ended and that test results are available.
                        @param Results Array of site results.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void ProgramRunDone(const std::vector<LTXC::Uxi::SiteResult> Results)
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            program_run_done = true;
                        }
                        @endcode
                        @par See Also
                        -  ProgramChange()
            */
            void ProgramRunDone(const LTXC::Uxi::TimestampData &Timestamp, const std::vector<LTXC::Uxi::SiteResult> &Results); 
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_RESTART_TESTER notification is generated indicating the execution of the tester restart.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void TesterRestarted()
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            tester_restarted = true;
                        }
                        @endcode
                        @par See Also
                        -  TesterReady()
            */
            void TesterRestarted(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the SN_STREAM_CHANGE notification is generated indicating a stream change.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void StreamChanged()
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            stream_changed = true;
                        }
                        @endcode
                        @par See Also
                        -  No related item.
            */
            void StreamChanged(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the SN_TESTER_READY notification is generated indicating that the tester is ready for input.
                        See the state_notifications_overview "Overview" section for brief example code.
                        @par Examples
                        @code
                        void TesterReady()
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            tester_ready = true;
                        }
                        @endcode
                        @par See Also
                        -  RestartTester()
            */
            void TesterReady(const LTXC::Uxi::TimestampData &Timestamp); 
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_ALARM_CHANGE notification is generated indicating that an alarm was cleared.
                        @param Time The time when the alarm was cleared.
                        @param Description An optional string describing the alarm.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::AlarmCleared(in unsigned int Time, in string Description)
                        {
                            cout << "~~~ " << __FUNCTION__  << " : " << Time << " : " << Description << endl;
                        }
                        @endcode
                        @par See Also
                        - AlarmSet()
            */
            void AlarmCleared(const LTXC::Uxi::TimestampData &Timestamp, uint32_t Time, const std::string &Description); 
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_ALARM_CHANGE notification is generated indicating that an alarm was set.
                        @param Time The time when the alarm occurred in the system.
                        @param Description An optional string describing the alarm.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::AlarmSet(in unsigned int Time, in string Description)
                        {
                            cout << "~~~ " << __FUNCTION__  << " : " << Time << " : " << Description << endl;
                        }
                        @endcode
                        @par See Also
                        - AlarmCleared()
            */
            void AlarmSet(const LTXC::Uxi::TimestampData &Timestamp, uint32_t Time, const std::string &Description); 
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_TESTER_STATE_CHANGE notification is generated indicating a change in the tester state.
                        @param State The exact state change of the tester.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::TesterStateChanged(TesterState State)
                        {
                            cout << "~~~ " << __FUNCTION__ << " (" << State << ")" << endl;
                            switch (State)
                            {
                                case TESTER_PAUSED:
                                    tester_paused = true;
                                    break;
                                case TESTER_RESUMED:
                                    tester_paused = false;
                                    break;
                            }
                        }
                        @endcode
                        @par See Also
                        -  RestartTester()
                        -  TesterReady()
            */
            void TesterStateChanged(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::TesterState State); 
            /**
            @par Description
            This method is called when the SN_WAFER_CHANGE notification is generated indicating a wafer start.
                        @param WaferId The wafer ID.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::WaferStart(const std::string &WaferId)
                        {
                            cout << "~~~ " << __FUNCTION__ << "Wafer ID: " << WaferId << endl;
                        }
                        @endcode
                        @par See Also
                        -  WaferEnd()
            */
            void WaferStart(const LTXC::Uxi::TimestampData &Timestamp, const std::string &WaferId); 
            /**
            @par Description
            This method is called when the SN_WAFER_CHANGE notification is generated indicating a wafer end.
                        @param WaferId The wafer ID.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::WaferEnd(const std::string &WaferId)
                        {
                            cout << "~~~ " << __FUNCTION__ << "Wafer ID: " << WaferId << endl;
                        }
                        @endcode
                        @par See Also
                        -  WaferStart()
            */
            void WaferEnd(const LTXC::Uxi::TimestampData &Timestamp, const std::string &WaferId); 
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_SELECTED_SITES_CHANGE notification is generated indicating a change in the selection statuses of the test program's sites.
                        @param Sites The array containing the selected statuses of the sites (true - SELECTED, false - UNSELECTED).
                        @param Module The IMA module ID or = 0 if not in IMA mode.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::SelectedSitesChanged(in array<bool> Sites, in int Module)
                        {
                            cout << "~~~ " << __FUNCTION__ << " module " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  LoadedSitesChanged()
            */
            void SelectedSitesChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::vector<bool> &Sites, int32_t Module); 
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_LOADED_SITES_CHANGE notification is generated indicating a change in the load statuses of the test program's sites.
                        @param Sites The array containing the load statuses of the sites (true - LOADED, false - UNLOADED).
                        @param Module The IMA module ID or = 0 if not in IMA mode.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::LoadedSitesChanged(in array<bool> Sites, in int Module)
                        {
                            cout << "~~~ " << __FUNCTION__ << " module " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  SelectedSitesChanged()
            */
            void LoadedSitesChanged(const LTXC::Uxi::TimestampData &Timestamp, const std::vector<bool> &Sites, int32_t Module); 
            /**
            @par Description
            This method is called when FPGA configuration process is complete
                        @param Message The message text.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::TesterRestarting(std::string &TextMessage)
                        {
                            cout << "~~~ " << __FUNCTION__ << " : " << TextMessage << endl;
                        }
                        @endcode
                        @par See Also
                        -  No related item.
            */
            void TesterRestarting(const LTXC::Uxi::TimestampData &Timestamp, const std::string &Message); 
        };

        class StateCallbackServant : virtual public LTXC::Uipc::Servant
        {
        public:
            StateCallbackServant();
            virtual ~StateCallbackServant();

            static const uint32_t uipcClassId = 1084599402U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            This method is called when a program has begun loading.
                        @param ProgramPath the loading program name
                        @par Examples
            */
            virtual void ProgramLoading(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ProgramPath*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has completed loading.
                        @param ProgramName the loaded program name.
                        @par Examples
            */
            virtual void ProgramLoaded(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ProgramName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has aborted to load.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void ProgramLoadAborted(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has completed unloading.
                        @par Examples
            */
            virtual void ProgramUnloaded(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has begun saving.
                        @par Examples
            */
            virtual void ProgramSaving(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has completed saving.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void ProgramSaved(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has begun unloading.
                        @par Examples
            */
            virtual void ProgramUnloading(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program fails to load.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void ProgramLoadFailed(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has begun executing.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void ProgramStarting(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has begun resetting.
                        @par Examples
            */
            virtual void ProgramResetting(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has completed resetting.
                        @par Examples
            */
            virtual void ProgramResetDone(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a program has begun focus calibration.
                        @par Examples
            */
            virtual void FocusCalibrating(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a pattern has begun loading.
                        @par Examples
            */
            virtual void PatternLoading(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when timing resolution has begun.
                        @par Examples
            */
            virtual void ResolvingTiming(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when an datalog has been changed.
                        @par Examples
            */
            virtual void DatalogFileClosed(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Type*/ , std::string &&/* Filename*/ , std::string &&/* TempFilename*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when an datalog has been changed.
                        @par Examples
            */
            virtual void DatalogFileOpened(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Type*/ , std::string &&/* Filename*/ , std::string &&/* TempFilename*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when an expression has been changed.
                        @par Examples
            */
            virtual void ExpressionChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ObjectName*/ , std::string &&/* ExpressionName*/ , std::string &&/* ExpressionValue*/ , int32_t /* Site*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when an object has been changed.
                        @par Examples
            */
            virtual void ObjectChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ObjectName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the datalog filter has been changed.
                        Note: DatalogFilter is only correct with U2023 and later. Older builds
                        will receive DatalogFilter::Clear
                        @par Examples
            */
            virtual void DatalogFilterChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::DatalogFilter /* Filter*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the datalog fail override filter has been changed.
                        @par Examples
            */
            virtual void DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a breakpoint has been changed.
                        @par Examples
            */
            virtual void BreakpointChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when focus calibration has been completed.
                        @par Examples
            */
            virtual void FocusCalibrationDone(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @todo
            */
            virtual void TransferProfile(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the program is ready to be executed.
                        @par Examples
            */
            virtual void ProgramReady(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the program has begin running.
                        @par Examples
            */
            virtual void ProgramRunning(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called during program loading.
                        This legacy notification only provides utlrt load progress.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void ProgramLoadContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method provides a progress indication for overall startup and load
                        @param Index from 1 to 100, the overall load progress
                        @param Message the message may contain further status information
            */
            virtual void ProgramLoadProgress(LTXC::Uxi::TimestampData &&/* Timestamp*/ , int32_t /* Index*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the program has begun validating.
                        @par Examples
            */
            virtual void ProgramValidating(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @todo
            */
            virtual void PatternLoadingOnDemand(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called during pattern loading.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void PatternLoadContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called during program saving.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void ProgramSaveContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called during program overlaying.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void ProgramOverlayContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a breakpoint is reached.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void AtBreakpoint(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the datalog summary has been completed.
                        @par Examples
            */
            virtual void SummaryCompleted(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the operator name has changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void OperatorChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the lot ID has changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void LotIdChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a lot has started.
                        @param LotId the lot ID.
                        @par Examples
            */
            virtual void LotStart(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* LotId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a lot has ended.
                        @param LotId the lot ID.
                        @par Examples
            */
            virtual void LotEnd(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* LotId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the sub-lot ID has changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void SublotIdChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @todo
            */
            virtual void WaitData(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when focus calibration is starting.
                        @par Examples
            */
            virtual void FocusCalibrationBeginning(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a power fault is detected.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void PowerFault(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when beginning to compile a testprogram library.
                        @par Examples
            */
            virtual void LibraryCompiling(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when testprogram library compilation has been completed.
                        @par Examples
            */
            virtual void LibraryCompiled(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the robot has been changed.
                        @param Message the message may contain further status information
                        @par Examples
            */
            virtual void RobotChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when an operator variable has been set.
                        @par Examples
            */
            virtual void OpVarSet(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when a pattern has begun compiling.
                        @par Examples
            */
            virtual void PatternCompiling(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when pattern compilation has completed.
                        @par Examples
            */
            virtual void PatternCompiled(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the SN_PROGRAM_RUN_DONE notification is generated indicating that the test has ended and that test results are available.
                        @param Results Array of site results.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void ProgramRunDone(const std::vector<LTXC::Uxi::SiteResult> Results)
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            program_run_done = true;
                        }
                        @endcode
                        @par See Also
                        -  ProgramChange()
            */
            virtual void ProgramRunDone(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::vector<LTXC::Uxi::SiteResult> &&/* Results*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_RESTART_TESTER notification is generated indicating the execution of the tester restart.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void TesterRestarted()
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            tester_restarted = true;
                        }
                        @endcode
                        @par See Also
                        -  TesterReady()
            */
            virtual void TesterRestarted(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the SN_STREAM_CHANGE notification is generated indicating a stream change.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void StreamChanged()
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            stream_changed = true;
                        }
                        @endcode
                        @par See Also
                        -  No related item.
            */
            virtual void StreamChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the SN_TESTER_READY notification is generated indicating that the tester is ready for input.
                        See the state_notifications_overview "Overview" section for brief example code.
                        @par Examples
                        @code
                        void TesterReady()
                        {
                            cout << "~~~ " << __FUNCTION__ << endl;
                            tester_ready = true;
                        }
                        @endcode
                        @par See Also
                        -  RestartTester()
            */
            virtual void TesterReady(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_ALARM_CHANGE notification is generated indicating that an alarm was cleared.
                        @param Time The time when the alarm was cleared.
                        @param Description An optional string describing the alarm.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::AlarmCleared(in unsigned int Time, in string Description)
                        {
                            cout << "~~~ " << __FUNCTION__  << " : " << Time << " : " << Description << endl;
                        }
                        @endcode
                        @par See Also
                        - AlarmSet()
            */
            virtual void AlarmCleared(LTXC::Uxi::TimestampData &&/* Timestamp*/ , uint32_t /* Time*/ , std::string &&/* Description*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_ALARM_CHANGE notification is generated indicating that an alarm was set.
                        @param Time The time when the alarm occurred in the system.
                        @param Description An optional string describing the alarm.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::AlarmSet(in unsigned int Time, in string Description)
                        {
                            cout << "~~~ " << __FUNCTION__  << " : " << Time << " : " << Description << endl;
                        }
                        @endcode
                        @par See Also
                        - AlarmCleared()
            */
            virtual void AlarmSet(LTXC::Uxi::TimestampData &&/* Timestamp*/ , uint32_t /* Time*/ , std::string &&/* Description*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_TESTER_STATE_CHANGE notification is generated indicating a change in the tester state.
                        @param State The exact state change of the tester.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::TesterStateChanged(TesterState State)
                        {
                            cout << "~~~ " << __FUNCTION__ << " (" << State << ")" << endl;
                            switch (State)
                            {
                                case TESTER_PAUSED:
                                    tester_paused = true;
                                    break;
                                case TESTER_RESUMED:
                                    tester_paused = false;
                                    break;
                            }
                        }
                        @endcode
                        @par See Also
                        -  RestartTester()
                        -  TesterReady()
            */
            virtual void TesterStateChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::TesterState /* State*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the SN_WAFER_CHANGE notification is generated indicating a wafer start.
                        @param WaferId The wafer ID.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::WaferStart(const std::string &WaferId)
                        {
                            cout << "~~~ " << __FUNCTION__ << "Wafer ID: " << WaferId << endl;
                        }
                        @endcode
                        @par See Also
                        -  WaferEnd()
            */
            virtual void WaferStart(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* WaferId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the SN_WAFER_CHANGE notification is generated indicating a wafer end.
                        @param WaferId The wafer ID.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::WaferEnd(const std::string &WaferId)
                        {
                            cout << "~~~ " << __FUNCTION__ << "Wafer ID: " << WaferId << endl;
                        }
                        @endcode
                        @par See Also
                        -  WaferStart()
            */
            virtual void WaferEnd(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* WaferId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_SELECTED_SITES_CHANGE notification is generated indicating a change in the selection statuses of the test program's sites.
                        @param Sites The array containing the selected statuses of the sites (true - SELECTED, false - UNSELECTED).
                        @param Module The IMA module ID or = 0 if not in IMA mode.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::SelectedSitesChanged(in array<bool> Sites, in int Module)
                        {
                            cout << "~~~ " << __FUNCTION__ << " module " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  LoadedSitesChanged()
            */
            virtual void SelectedSitesChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::vector<bool> &&/* Sites*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when the LTXC::Tsc::SN_LOADED_SITES_CHANGE notification is generated indicating a change in the load statuses of the test program's sites.
                        @param Sites The array containing the load statuses of the sites (true - LOADED, false - UNLOADED).
                        @param Module The IMA module ID or = 0 if not in IMA mode.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::LoadedSitesChanged(in array<bool> Sites, in int Module)
                        {
                            cout << "~~~ " << __FUNCTION__ << " module " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  SelectedSitesChanged()
            */
            virtual void LoadedSitesChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::vector<bool> &&/* Sites*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when FPGA configuration process is complete
                        @param Message The message text.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        void Notifications::TesterRestarting(std::string &TextMessage)
                        {
                            cout << "~~~ " << __FUNCTION__ << " : " << TextMessage << endl;
                        }
                        @endcode
                        @par See Also
                        -  No related item.
            */
            virtual void TesterRestarting(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            StateCallbackServant(const StateCallbackServant &) = delete;
            StateCallbackServant &operator=(const StateCallbackServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class StatePublisher : public LTXC::Uipc::Client
        {
        public:
            StatePublisher();
            StatePublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            StatePublisher(const LTXC::Uipc::Object &obj);
            StatePublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~StatePublisher();

            static const uint32_t uipcClassId = 3820717093U;

            /**
            @par Description
            This method registers UIPC client application as the subscriber for the tester state notification specified by the state argument.
                        @param Subscriber The class of defined callback functions.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        notifications.subscribeTesterState(StateCallbackClass);
                        @endcode
                        @par See Also
                        -  UnsubscribeTesterState()
            */
            void Subscribe(const LTXC::Uxi::StateCallback &Subscriber); 
            /**
            @par Description
            This method registers UIPC client application as the subscriber for the object change notification specified by the ObjectName argument.
                        @param Subscriber The class of defined callback functions.
                        @param ObjectName The object name.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        notifications.SubscribeObjectExpressionChanges(StateCallbackClass, "ObjectName");
                        @endcode
                        @par See Also
                        -  UnsubscribeTesterState()
            */
            void SubscribeObjectExpressionChanges(const LTXC::Uxi::StateCallback &Subscriber, const std::string &ObjectName); 
            /**
            @par Description
            @param Subscriber The class of defined callback functions.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        UnsubscribeTesterState(StateCallbackClass);
                        @endcode
                        @par See Also
                        -  SubscribeTesterState()
            */
            void Unsubscribe(const LTXC::Uxi::StateCallback &Subscriber); 
            /**
            @par Description Sends the recipe status to subscribers.
            @param ParseStatus The recipe status.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        SendRecipeStatus(Complete);
                        @endcode
            */
            void SendRecipeStatus(LTXC::Uxi::RecipeParseStatus ParseStatus); 
            /**
            @par Description
            Send a TesterStateChanged message to subscribers.
                        @param State The exact state change of the tester.
            */
            void SendTesterStateChanged(LTXC::Uxi::TesterState State); 
            /**
            @par Description
            This method retrieves end of test results history
            */
            std::vector<LTXC::Uxi::SiteResultDetails> GetTestResultHistory(); 
            /**
            @par Description
            This method retrieves job loading history
            */
            LTXC::Uxi::JobLoadingDetail GetJobLoadingHistory(); 
            /**
            @par Description
            This method retrieves tester state history
            */
            LTXC::Uxi::TesterStateDetail GetTesterStateHistory(); 
        };

        class StatePublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            StatePublisherServant();
            virtual ~StatePublisherServant();

            static const uint32_t uipcClassId = 3820717093U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            This method registers UIPC client application as the subscriber for the tester state notification specified by the state argument.
                        @param Subscriber The class of defined callback functions.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        notifications.subscribeTesterState(StateCallbackClass);
                        @endcode
                        @par See Also
                        -  UnsubscribeTesterState()
            */
            virtual void Subscribe(const LTXC::Uxi::StateCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method registers UIPC client application as the subscriber for the object change notification specified by the ObjectName argument.
                        @param Subscriber The class of defined callback functions.
                        @param ObjectName The object name.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        notifications.SubscribeObjectExpressionChanges(StateCallbackClass, "ObjectName");
                        @endcode
                        @par See Also
                        -  UnsubscribeTesterState()
            */
            virtual void SubscribeObjectExpressionChanges(const LTXC::Uxi::StateCallback &/* Subscriber*/ , std::string &&/* ObjectName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            @param Subscriber The class of defined callback functions.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        UnsubscribeTesterState(StateCallbackClass);
                        @endcode
                        @par See Also
                        -  SubscribeTesterState()
            */
            virtual void Unsubscribe(const LTXC::Uxi::StateCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description Sends the recipe status to subscribers.
            @param ParseStatus The recipe status.
                        @par Examples
                        See the state_notifications_overview "Overview" section for brief example code.
                        @code
                        SendRecipeStatus(Complete);
                        @endcode
            */
            virtual void SendRecipeStatus(LTXC::Uxi::RecipeParseStatus /* ParseStatus*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Send a TesterStateChanged message to subscribers.
                        @param State The exact state change of the tester.
            */
            virtual void SendTesterStateChanged(LTXC::Uxi::TesterState /* State*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method retrieves end of test results history
            */
            virtual std::vector<LTXC::Uxi::SiteResultDetails> GetTestResultHistory() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method retrieves job loading history
            */
            virtual LTXC::Uxi::JobLoadingDetail GetJobLoadingHistory() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method retrieves tester state history
            */
            virtual LTXC::Uxi::TesterStateDetail GetTesterStateHistory() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            StatePublisherServant(const StatePublisherServant &) = delete;
            StatePublisherServant &operator=(const StatePublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class Gem : public LTXC::Uipc::Client
        {
        public:
            Gem();
            Gem(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            Gem(const LTXC::Uipc::Object &obj);
            Gem &operator=(const LTXC::Uipc::Object &obj);
            virtual ~Gem();

            static const uint32_t uipcClassId = 87479681U;

            /**
            @par Description
            Loads a GEM Recipe.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          Load("MyRecipe");
                        @endcode
                        @par See Also
                        -  Upload()
                        -  Download()
            */
            void Load(const std::string &PpId); 
            /**
            @par Description
            Adds a GEM recipe.
                        @param PpId A string representing the PP ID of the created recipe.
                        @par Return
                        A GemRecipe object.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string PpId = "Example Recipe PP ID";
                          GemRecipe recipe = gem.AddRecipe(PpId);
                        @endcode
                        @par See Also
                        -  
                        -  GetRecipe()
            */
            void AddRecipe(const std::string &PpId, const std::string &Body); 
            /**
            @par Description
            Gets a GEM recipe.
                        @param PpId A string representing the PP ID of the requested recipe.
                        @par Return
                        A GemRecipe object.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string PpId = "Example Recipe PP ID";
                          GemRecipe recipe = gem.GetRecipe(PpId);
                        @endcode
                        @par See Also
                        -  AddRecipe()
                        -  DeleteRecipe()
            */
            std::string GetRecipe(const std::string &PpId); 
            /**
            @par Description
            Deletes a GEM recipe.
                        @param PpId A string representing the PP ID of the recipe to be deleted.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string PpId = "Example Recipe PP ID";
                          gem.DeleteRecipe(PpId);
                        @endcode
                        @par See Also
                        -  AddRecipe()
                        -  GetRecipe()
            */
            void DeleteRecipe(const std::string &PpId); 
            /**
            @par Description
            Gets the recipe list.
                        @par Return
                        The recipe list.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        array<string> recipe_list = gem.GetRecipeList();
                        @endcode
                        @par See Also
                        -  AddRecipe()
                        -  GetRecipe()
                        -  DeleteRecipe()
            */
            std::vector<std::string> GetRecipeList(); 
            /**
            @par Description
            Acknowledge that the message was received.
                        @param MessageId The received message ID.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          gem.AckMessageReceived(0);
                        @endcode
                        @par See Also
                        -  SendMessageToHost()
            */
            void AckMessageReceived(uint32_t MessageId); 
            /**
            @par Description
            Sends a text message to the Factory Automation Host.
                        @param Message A text message to be sent.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string Message = "Example message to host";
                          gem.SendMessageToHost(Message);
                        @endcode
                        @par See Also
                        -  GemAckMsgReceived()
            */
            void SendMessageToHost(const std::string &Message); 
            /**
            @par Description
            Gets GEM current control state.
                        @par Return
                        A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemControlState ret = gem.GetControlState();
                        @endcode
                        @par See Also
                        -  GetDefaultControlState()
                        -  SetControlState()
            */
            LTXC::Uxi::GemControlState GetControlState(); 
            /**
            @par Description
            Sets GEM control state.
                        @param State A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemStatus ret = gem.SetControlState(LTXC::Uxi::OnlineLocal);
                        @endcode
                        @par See Also
                        -  SetDefaultControlState()
                        -  GetControlState()
            */
            void SetControlState(LTXC::Uxi::GemControlState State); 
            /**
            @par Description
            Gets GEM default control state.
                        @par Return
                        A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemControlState ret = gem.GetDefaultControlState();
                        @endcode
                        @par See Also
                        -  SetDefaultControlState()
            */
            LTXC::Uxi::GemControlState GetDefaultControlState(); 
            /**
            @par Description
            Sets GEM default control state.
                        @param State A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemStatus ret = gem.SetDefaultControlState(LTXC::Uxi::OnlineLocal);
                        @endcode
                        @par See Also
                        -  GetDefaultControlState()
            */
            void SetDefaultControlState(LTXC::Uxi::GemControlState State); 
            /**
            @par Description
            Gets current GEM link state.
                        @par Return
                        A LTXC::Uxi::GemLinkState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemLinkState ret = gem.GetLinkState();
                        @endcode
                        @par See Also
                        -  GetDefaultLinkState()
                        -  EnableLinkState()
            */
            LTXC::Uxi::GemLinkState GetLinkState(); 
            /**
            @par Description
            Sets GEM link state.
                        @param Enabled true = Enabled, false = Disabled.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          gem.EnableLinkState(true);
                        @endcode
                        @par See Also
                        -  GetLinkState()
            */
            void EnableLinkState(bool Enabled); 
            /**
            @par Description
            Gets GEM default link state.
                        @par Return
                        A LTXC::Uxi::GemLinkState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemLinkState ret = gem.GetDefaultLinkState();
                        @endcode
                        @par See Also
                        -  GetLinkState()
                        -  EnableDefaultLinkState()
            */
            LTXC::Uxi::GemLinkState GetDefaultLinkState(); 
            /**
            @par Description
            Sets GEM default link state.
                        @param Enabled true = Enabled, false = Disabled.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          gem.EnableDefaultLinkState(true);
                        @endcode
                        @par See Also
                        -  GetLinkState()
                        -  GetDefaultLinkState()
                        -  SetLinkState()
            */
            void EnableDefaultLinkState(bool Enabled); 
            /**
            @par Description
            Gets GEM current spool state.
                        @par Return
                        A LTXC::Uxi::GemSpoolState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemSpoolState ret = gem.GetSpoolState();
                        @endcode
                        @par See Also
                        -  GetLinkState()
            */
            LTXC::Uxi::GemSpoolState GetSpoolState(); 
            /**
            @par Description
            Gets current GEM control mode.
                        @par Return true = Local Mode, false = Remote Mode.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          bool is_local_mode = gem.IsLocal();
                        @endcode
                        @par See Also
                        -  GetGemControlState()
            */
            bool IsLocal(); 
        };

        class GemServant : virtual public LTXC::Uipc::Servant
        {
        public:
            GemServant();
            virtual ~GemServant();

            static const uint32_t uipcClassId = 87479681U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Loads a GEM Recipe.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          Load("MyRecipe");
                        @endcode
                        @par See Also
                        -  Upload()
                        -  Download()
            */
            virtual void Load(std::string &&/* PpId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Adds a GEM recipe.
                        @param PpId A string representing the PP ID of the created recipe.
                        @par Return
                        A GemRecipe object.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string PpId = "Example Recipe PP ID";
                          GemRecipe recipe = gem.AddRecipe(PpId);
                        @endcode
                        @par See Also
                        -  
                        -  GetRecipe()
            */
            virtual void AddRecipe(std::string &&/* PpId*/ , std::string &&/* Body*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets a GEM recipe.
                        @param PpId A string representing the PP ID of the requested recipe.
                        @par Return
                        A GemRecipe object.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string PpId = "Example Recipe PP ID";
                          GemRecipe recipe = gem.GetRecipe(PpId);
                        @endcode
                        @par See Also
                        -  AddRecipe()
                        -  DeleteRecipe()
            */
            virtual std::string GetRecipe(std::string &&/* PpId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Deletes a GEM recipe.
                        @param PpId A string representing the PP ID of the recipe to be deleted.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string PpId = "Example Recipe PP ID";
                          gem.DeleteRecipe(PpId);
                        @endcode
                        @par See Also
                        -  AddRecipe()
                        -  GetRecipe()
            */
            virtual void DeleteRecipe(std::string &&/* PpId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the recipe list.
                        @par Return
                        The recipe list.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        array<string> recipe_list = gem.GetRecipeList();
                        @endcode
                        @par See Also
                        -  AddRecipe()
                        -  GetRecipe()
                        -  DeleteRecipe()
            */
            virtual std::vector<std::string> GetRecipeList() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Acknowledge that the message was received.
                        @param MessageId The received message ID.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          gem.AckMessageReceived(0);
                        @endcode
                        @par See Also
                        -  SendMessageToHost()
            */
            virtual void AckMessageReceived(uint32_t /* MessageId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sends a text message to the Factory Automation Host.
                        @param Message A text message to be sent.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          std::string Message = "Example message to host";
                          gem.SendMessageToHost(Message);
                        @endcode
                        @par See Also
                        -  GemAckMsgReceived()
            */
            virtual void SendMessageToHost(std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets GEM current control state.
                        @par Return
                        A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemControlState ret = gem.GetControlState();
                        @endcode
                        @par See Also
                        -  GetDefaultControlState()
                        -  SetControlState()
            */
            virtual LTXC::Uxi::GemControlState GetControlState() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets GEM control state.
                        @param State A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemStatus ret = gem.SetControlState(LTXC::Uxi::OnlineLocal);
                        @endcode
                        @par See Also
                        -  SetDefaultControlState()
                        -  GetControlState()
            */
            virtual void SetControlState(LTXC::Uxi::GemControlState /* State*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets GEM default control state.
                        @par Return
                        A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemControlState ret = gem.GetDefaultControlState();
                        @endcode
                        @par See Also
                        -  SetDefaultControlState()
            */
            virtual LTXC::Uxi::GemControlState GetDefaultControlState() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets GEM default control state.
                        @param State A LTXC::Uxi::GemControlState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemStatus ret = gem.SetDefaultControlState(LTXC::Uxi::OnlineLocal);
                        @endcode
                        @par See Also
                        -  GetDefaultControlState()
            */
            virtual void SetDefaultControlState(LTXC::Uxi::GemControlState /* State*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets current GEM link state.
                        @par Return
                        A LTXC::Uxi::GemLinkState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemLinkState ret = gem.GetLinkState();
                        @endcode
                        @par See Also
                        -  GetDefaultLinkState()
                        -  EnableLinkState()
            */
            virtual LTXC::Uxi::GemLinkState GetLinkState() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets GEM link state.
                        @param Enabled true = Enabled, false = Disabled.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          gem.EnableLinkState(true);
                        @endcode
                        @par See Also
                        -  GetLinkState()
            */
            virtual void EnableLinkState(bool /* Enabled*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets GEM default link state.
                        @par Return
                        A LTXC::Uxi::GemLinkState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemLinkState ret = gem.GetDefaultLinkState();
                        @endcode
                        @par See Also
                        -  GetLinkState()
                        -  EnableDefaultLinkState()
            */
            virtual LTXC::Uxi::GemLinkState GetDefaultLinkState() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets GEM default link state.
                        @param Enabled true = Enabled, false = Disabled.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          gem.EnableDefaultLinkState(true);
                        @endcode
                        @par See Also
                        -  GetLinkState()
                        -  GetDefaultLinkState()
                        -  SetLinkState()
            */
            virtual void EnableDefaultLinkState(bool /* Enabled*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets GEM current spool state.
                        @par Return
                        A LTXC::Uxi::GemSpoolState value.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          LTXC::Uxi::GemSpoolState ret = gem.GetSpoolState();
                        @endcode
                        @par See Also
                        -  GetLinkState()
            */
            virtual LTXC::Uxi::GemSpoolState GetSpoolState() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets current GEM control mode.
                        @par Return true = Local Mode, false = Remote Mode.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                          bool is_local_mode = gem.IsLocal();
                        @endcode
                        @par See Also
                        -  GetGemControlState()
            */
            virtual bool IsLocal() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            GemServant(const GemServant &) = delete;
            GemServant &operator=(const GemServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class StreamCallback : public LTXC::Uipc::Client
        {
        public:
            StreamCallback();
            StreamCallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            StreamCallback(const LTXC::Uipc::Object &obj);
            StreamCallback &operator=(const LTXC::Uipc::Object &obj);
            virtual ~StreamCallback();

            static const uint32_t uipcClassId = 1312812281U;

            void Message(const LTXC::Uxi::TimestampData &Timestamp, const std::string &MessageStr, int32_t SequenceNumber, bool ResponseNeeded, int32_t Module, LTXC::Uxi::StreamType Source); 
            /**
            @par Description
            This method is called when there is a response to an input request in the Unison IO stream.
                        @param Message The contents of the response message
                        @param SequenceNumber The error serial number.
                        @param Module The IMA module number.
                        @par See Also
                        -  Message()
            */
            void Response(const LTXC::Uxi::TimestampData &Timestamp, const std::string &MessageStr, int32_t SequenceNumber, int32_t Module); 
        };

        class StreamCallbackServant : virtual public LTXC::Uipc::Servant
        {
        public:
            StreamCallbackServant();
            virtual ~StreamCallbackServant();

            static const uint32_t uipcClassId = 1312812281U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Message(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* MessageStr*/ , int32_t /* SequenceNumber*/ , bool /* ResponseNeeded*/ , int32_t /* Module*/ , LTXC::Uxi::StreamType /* Source*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when there is a response to an input request in the Unison IO stream.
                        @param Message The contents of the response message
                        @param SequenceNumber The error serial number.
                        @param Module The IMA module number.
                        @par See Also
                        -  Message()
            */
            virtual void Response(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* MessageStr*/ , int32_t /* SequenceNumber*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            StreamCallbackServant(const StreamCallbackServant &) = delete;
            StreamCallbackServant &operator=(const StreamCallbackServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        /**
        @par Description
        Publisher class which allows Uxi clients to receive messages from Unison I/O streams
        */
        class StreamPublisher : public LTXC::Uipc::Client
        {
        public:
            StreamPublisher();
            StreamPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            StreamPublisher(const LTXC::Uipc::Object &obj);
            StreamPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~StreamPublisher();

            static const uint32_t uipcClassId = 2327043227U;

            /**
            @par Description
            Establishes a socket connection to the Unison IO stream and sets the default stream list for the specified client.
                        @param Subscriber The callback class.
                        @param ClientName The name of the client in the Unison IO stream as it is displayed in the GUI of IO Stream. It appears in the "Operator Tool Setup I/O Streams" dialog box.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        Subscribe(Subscriber, "SubscriberName");
                        @endcode
                        @par See Also
                        -  No related item.
            */
            void Subscribe(const LTXC::Uxi::StreamCallback &Subscriber, const std::string &ClientName); 
            /**
            @par Description
            Unsubscribes a previously subscribed callback.
                        @param Subscriber the callback to unsubscribe.
            */
            void Unsubscribe(const LTXC::Uxi::StreamCallback &Subscriber); 
            /**
            @par Description
            Sends the specified response back to the Unison IO stream.
                        @param ResponseMsg The string to be sent back to the Unison IO stream.
                        @param MessageSerialNumber The message serial number.
                        @param Module The IMA module number.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        string inputValue = "12";
                        ioUxi.Response("ResponseMsg", 1234, 1);
                        @endcode
                        @par See Also
                        -  No related item.
            */
            void Response(const std::string &ResponseMsg, int32_t MessageSerialNumber, int32_t Module); 
            /**
            @par Description
            Read from the test program standard I/O (stdin)..
                        @param Prompt Message to printout to stdout and ocs out streams.
                        @return The response from dataviewer/qterm etc.
                        @par Examples
                        @code
                        string reply = ReadInput("Run test");
                        @endcode
                        @par See Also
                        -  WriteOutput()
            */
            std::string ReadInput(const std::string &Prompt); 
            /**
            @par Description
            Writes text to the specified streams.
                        @param Types the list of streams to write to
                        @param Message the text to be written
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
                        @par See Also
                        -  ReadInput()
            */
            void WriteOutput(const std::vector<LTXC::Uxi::StreamType> &Types, const std::string &Message); 
            /**
            @par Description
            This method retrieves previously accumulated error messages.
            */
            std::vector<LTXC::Uxi::ConsoleDetails> GetHistory(); 
        };

        /**
        @par Description
        Publisher class which allows Uxi clients to receive messages from Unison I/O streams
        */
        class StreamPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            StreamPublisherServant();
            virtual ~StreamPublisherServant();

            static const uint32_t uipcClassId = 2327043227U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Establishes a socket connection to the Unison IO stream and sets the default stream list for the specified client.
                        @param Subscriber The callback class.
                        @param ClientName The name of the client in the Unison IO stream as it is displayed in the GUI of IO Stream. It appears in the "Operator Tool Setup I/O Streams" dialog box.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        Subscribe(Subscriber, "SubscriberName");
                        @endcode
                        @par See Also
                        -  No related item.
            */
            virtual void Subscribe(const LTXC::Uxi::StreamCallback &/* Subscriber*/ , std::string &&/* ClientName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Unsubscribes a previously subscribed callback.
                        @param Subscriber the callback to unsubscribe.
            */
            virtual void Unsubscribe(const LTXC::Uxi::StreamCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sends the specified response back to the Unison IO stream.
                        @param ResponseMsg The string to be sent back to the Unison IO stream.
                        @param MessageSerialNumber The message serial number.
                        @param Module The IMA module number.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        string inputValue = "12";
                        ioUxi.Response("ResponseMsg", 1234, 1);
                        @endcode
                        @par See Also
                        -  No related item.
            */
            virtual void Response(std::string &&/* ResponseMsg*/ , int32_t /* MessageSerialNumber*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Read from the test program standard I/O (stdin)..
                        @param Prompt Message to printout to stdout and ocs out streams.
                        @return The response from dataviewer/qterm etc.
                        @par Examples
                        @code
                        string reply = ReadInput("Run test");
                        @endcode
                        @par See Also
                        -  WriteOutput()
            */
            virtual std::string ReadInput(std::string &&/* Prompt*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Writes text to the specified streams.
                        @param Types the list of streams to write to
                        @param Message the text to be written
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
                        @par See Also
                        -  ReadInput()
            */
            virtual void WriteOutput(std::vector<LTXC::Uxi::StreamType> &&/* Types*/ , std::string &&/* Message*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method retrieves previously accumulated error messages.
            */
            virtual std::vector<LTXC::Uxi::ConsoleDetails> GetHistory() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            StreamPublisherServant(const StreamPublisherServant &) = delete;
            StreamPublisherServant &operator=(const StreamPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        /**
        @par Description
        Manages the list of Unison I/O streams to Dataviewer, File and Socket destinations
        */
        class IOStreamManager : public LTXC::Uipc::Client
        {
        public:
            IOStreamManager();
            IOStreamManager(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            IOStreamManager(const LTXC::Uipc::Object &obj);
            IOStreamManager &operator=(const LTXC::Uipc::Object &obj);
            virtual ~IOStreamManager();

            static const uint32_t uipcClassId = 3233099995U;

            /**
            @par Description
            Establishes a socket connection to the Unison IO stream and sets the default stream list for the specified client. \n
                        @param Type The type of the client (defualts to LTXC::Uxi::IO_TYPE_SOCKET).
                        @param ClientName The name of the client in the Unison IO stream as it is displayed in the GUI of IO Stream. \n
                                    It appears in the "Operator Tool Setup I/O Streams" dialog box.
                        @param Path The path for some type of clents.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        AddClient("ClientName", LTXC::Uxi::File, "/tmp/abc.txt");
                        @endcode
                        @par See Also
                        -  No related item.
            */
            void AddClient(const std::string &ClientName, LTXC::Uxi::IOType Type, const std::string &Path); 
            /**
            @par Description
            Deletes the specified stream.
                        @param ClientName The name of the stream.
                        @param Type The type of the client.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
                        @par Examples
                        @code
                        DeleteStream("ClientName", LTXC::Uxi::File);
                        @endcode
                        @par See Also
                        - AddClient()
            */
            void DeleteClient(const std::string &ClientName, LTXC::Uxi::IOType Type); 
            /**
            @par Description
            Gets the list of client setup information.
                        @return List of client setups.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::vector<IOStreamSetup> clients = GetClients();
                        @endcode
            */
            std::vector<LTXC::Uxi::IOStreamSetup> GetClients(); 
            /**
            @par Description
            Gets the current stream list of the specified client.
                        @return The current list of enabled streams for the specified client.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::vector<StreamType> streams = GetStreams("ClientName", LTXC::Uxi::File);
                        @endcode
                        @par See Also
                        - void AddStreams()
                        - void DeleteStreams()
                        - void SetStreams()
            */
            std::vector<LTXC::Uxi::StreamType> GetStreams(const std::string &ClientName, LTXC::Uxi::IOType Type); 
            /**
            @par Description
            Sets the specified stream list for the specified client.
                        @param ClientName The name of the client.
                        @param Type The type of the client.
                        @param Types The list of streams for the client.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::vector<StreamType> streams();
                        streams.push_back(DEFAULT);
                        tester.SetStreams("ClientName", LTXC::Uxi::File, streams);
                        @endcode
                        @par See Also
                        - AddStreams()
                        - DeleteStreams()
                        - GetStreams()
                        - AddStreams()
                        - DeleteStreams()
            */
            void SetStreams(const std::string &ClientName, LTXC::Uxi::IOType Type, const std::vector<LTXC::Uxi::StreamType> &Types); 
            /**
            @par Description
            Set a dataviewer destination for this datalog stream. If the named
                            dataviewer exists, add this datalog's output stream to it's output streams.
                            If the named dataviewer does not exist, create a new dataviewer client and
                            set this datalog stream to its stream list.
                            @param Index to specify which DatalogSetup to access.
                            @param DataviewerName named dataviewer for datalog output
            */
            void SetDatalogDataviewerDestination(int32_t DatalogIndex, const std::string &DataviewerName); 
            /**
            @par Description
            Get dataviewer destination for this datalog stream. If multiple Dataviewers
                            include this datalog's stream, choose the last one.
                            @param Index to specify which DatalogSetup to access.
            */
            std::string GetDatalogDataviewerDestination(int32_t DatalogIndex); 
        };

        /**
        @par Description
        Manages the list of Unison I/O streams to Dataviewer, File and Socket destinations
        */
        class IOStreamManagerServant : virtual public LTXC::Uipc::Servant
        {
        public:
            IOStreamManagerServant();
            virtual ~IOStreamManagerServant();

            static const uint32_t uipcClassId = 3233099995U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Establishes a socket connection to the Unison IO stream and sets the default stream list for the specified client. \n
                        @param Type The type of the client (defualts to LTXC::Uxi::IO_TYPE_SOCKET).
                        @param ClientName The name of the client in the Unison IO stream as it is displayed in the GUI of IO Stream. \n
                                    It appears in the "Operator Tool Setup I/O Streams" dialog box.
                        @param Path The path for some type of clents.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        AddClient("ClientName", LTXC::Uxi::File, "/tmp/abc.txt");
                        @endcode
                        @par See Also
                        -  No related item.
            */
            virtual void AddClient(std::string &&/* ClientName*/ , LTXC::Uxi::IOType /* Type*/ , std::string &&/* Path*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Deletes the specified stream.
                        @param ClientName The name of the stream.
                        @param Type The type of the client.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
                        @par Examples
                        @code
                        DeleteStream("ClientName", LTXC::Uxi::File);
                        @endcode
                        @par See Also
                        - AddClient()
            */
            virtual void DeleteClient(std::string &&/* ClientName*/ , LTXC::Uxi::IOType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the list of client setup information.
                        @return List of client setups.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
            			In case of an error this method throws an exception.
                        @par Examples
                        @code
                        std::vector<IOStreamSetup> clients = GetClients();
                        @endcode
            */
            virtual std::vector<LTXC::Uxi::IOStreamSetup> GetClients() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Gets the current stream list of the specified client.
                        @return The current list of enabled streams for the specified client.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::vector<StreamType> streams = GetStreams("ClientName", LTXC::Uxi::File);
                        @endcode
                        @par See Also
                        - void AddStreams()
                        - void DeleteStreams()
                        - void SetStreams()
            */
            virtual std::vector<LTXC::Uxi::StreamType> GetStreams(std::string &&/* ClientName*/ , LTXC::Uxi::IOType /* Type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Sets the specified stream list for the specified client.
                        @param ClientName The name of the client.
                        @param Type The type of the client.
                        @param Types The list of streams for the client.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        @code
                        // See Overview for brief example code.
                        std::vector<StreamType> streams();
                        streams.push_back(DEFAULT);
                        tester.SetStreams("ClientName", LTXC::Uxi::File, streams);
                        @endcode
                        @par See Also
                        - AddStreams()
                        - DeleteStreams()
                        - GetStreams()
                        - AddStreams()
                        - DeleteStreams()
            */
            virtual void SetStreams(std::string &&/* ClientName*/ , LTXC::Uxi::IOType /* Type*/ , std::vector<LTXC::Uxi::StreamType> &&/* Types*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Set a dataviewer destination for this datalog stream. If the named
                            dataviewer exists, add this datalog's output stream to it's output streams.
                            If the named dataviewer does not exist, create a new dataviewer client and
                            set this datalog stream to its stream list.
                            @param Index to specify which DatalogSetup to access.
                            @param DataviewerName named dataviewer for datalog output
            */
            virtual void SetDatalogDataviewerDestination(int32_t /* DatalogIndex*/ , std::string &&/* DataviewerName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Get dataviewer destination for this datalog stream. If multiple Dataviewers
                            include this datalog's stream, choose the last one.
                            @param Index to specify which DatalogSetup to access.
            */
            virtual std::string GetDatalogDataviewerDestination(int32_t /* DatalogIndex*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            IOStreamManagerServant(const IOStreamManagerServant &) = delete;
            IOStreamManagerServant &operator=(const IOStreamManagerServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ErrorCallback : public LTXC::Uipc::Client
        {
        public:
            ErrorCallback();
            ErrorCallback(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ErrorCallback(const LTXC::Uipc::Object &obj);
            ErrorCallback &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ErrorCallback();

            static const uint32_t uipcClassId = 2608957408U;

            /**
            @par Description
            This method is called when there is an error in the Unison IO stream.
                        @param Severity The severity of the error
                        @param Text The error message
                        @param Buttons The buttons to display to the user
                        @param SequenceNumber The error serial number
                        @param Module The IMA module number
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        void Message(TimestampData Timestamp, Uxi::ErrorSeverity severity, string message, int module)
                        {
                        	cout << "@@@ Message()"
                        		 << ", severity: " << Severity
                        		 << ", message: " << MessageStr
                        		 << ", SN: " << ErrorSerialNumber
                        		 << ", module: " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  Response()
            */
            void Message(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::ErrorSeverity Severity, const std::string &Text, const std::vector<LTXC::Uxi::ErrorButton> &Buttons, int32_t SequenceNumber, int32_t Module); 
            /**
            @par Description
            This method is called when there is a response to an error in the Unison IO stream.
                        @param Button The button that the user pressed
                        @param SequenceNumber The error serial number.
                        @param Module The IMA module number.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        void Response(TimestampData Timestamp, string Button, int ErrorSerialNumber, int module)
                        {
                        	cout << "@@@ Response()"
                        		 << ", reply: " << rResponseMsg
                        		 << ", SN: " << ErrorSerialNumber
                                 << ", module: " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  Message()
            */
            void Response(const LTXC::Uxi::TimestampData &Timestamp, LTXC::Uxi::ErrorButton Button, int32_t SequenceNumber, int32_t Module); 
        };

        class ErrorCallbackServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ErrorCallbackServant();
            virtual ~ErrorCallbackServant();

            static const uint32_t uipcClassId = 2608957408U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            This method is called when there is an error in the Unison IO stream.
                        @param Severity The severity of the error
                        @param Text The error message
                        @param Buttons The buttons to display to the user
                        @param SequenceNumber The error serial number
                        @param Module The IMA module number
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        void Message(TimestampData Timestamp, Uxi::ErrorSeverity severity, string message, int module)
                        {
                        	cout << "@@@ Message()"
                        		 << ", severity: " << Severity
                        		 << ", message: " << MessageStr
                        		 << ", SN: " << ErrorSerialNumber
                        		 << ", module: " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  Response()
            */
            virtual void Message(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::ErrorSeverity /* Severity*/ , std::string &&/* Text*/ , std::vector<LTXC::Uxi::ErrorButton> &&/* Buttons*/ , int32_t /* SequenceNumber*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is called when there is a response to an error in the Unison IO stream.
                        @param Button The button that the user pressed
                        @param SequenceNumber The error serial number.
                        @param Module The IMA module number.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        void Response(TimestampData Timestamp, string Button, int ErrorSerialNumber, int module)
                        {
                        	cout << "@@@ Response()"
                        		 << ", reply: " << rResponseMsg
                        		 << ", SN: " << ErrorSerialNumber
                                 << ", module: " << Module << endl;
                        }
                        @endcode
                        @par See Also
                        -  Message()
            */
            virtual void Response(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::ErrorButton /* Button*/ , int32_t /* SequenceNumber*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ErrorCallbackServant(const ErrorCallbackServant &) = delete;
            ErrorCallbackServant &operator=(const ErrorCallbackServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        class ErrorPublisher : public LTXC::Uipc::Client
        {
        public:
            ErrorPublisher();
            ErrorPublisher(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            ErrorPublisher(const LTXC::Uipc::Object &obj);
            ErrorPublisher &operator=(const LTXC::Uipc::Object &obj);
            virtual ~ErrorPublisher();

            static const uint32_t uipcClassId = 3993881136U;

            /**
            @par Description
            Sends a command to initiate connection to the Unison IO error output.
                        @param Subscriber the callback class.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        Subscribe();
                        @endcode
                        @par See Also
                        -  No related item.
            */
            void Subscribe(const LTXC::Uxi::ErrorCallback &Subscriber); 
            /**
            @par Description
            Unsubscribes a previously subscribed callback.
                        @param Subscriber the callback to unsubscribe.
            */
            void Unsubscribe(const LTXC::Uxi::ErrorCallback &Subscriber); 
            /**
            @par Description
            This method is used to package the response according to the specified error response type and send it back to the Unison IO stream .
                        @param Button The button the user pressed
                        @param SequenceNumber The error serial number
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        ioUxi.Response(ERR_YES_BUTTON, 123, 1);
                        @endcode
                        @par See Also
                        -  ErrorCallback::Message().
            */
            void Respond(LTXC::Uxi::ErrorButton Button, int32_t SequenceNumber, int32_t Module); 
            /**
            @par Description
            Call this method to send an error in the Unison IO stream.
                        @param Severity The severity of the error
                        @param Text The error message
                        @param Buttons The buttons to display to the user
                        @return If the buttons list was not empty, this will return a sequence number 
                                that can be used to identify responses to the message.
            */
            int32_t SendMessage(LTXC::Uxi::ErrorSeverity Severity, const std::string &Text, const std::vector<LTXC::Uxi::ErrorButton> &Buttons); 
            /**
            @par Description
            This method retrieves previously accumulated error messages.
            */
            std::vector<LTXC::Uxi::ErrorDetails> GetHistory(); 
        };

        class ErrorPublisherServant : virtual public LTXC::Uipc::Servant
        {
        public:
            ErrorPublisherServant();
            virtual ~ErrorPublisherServant();

            static const uint32_t uipcClassId = 3993881136U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            @par Description
            Sends a command to initiate connection to the Unison IO error output.
                        @param Subscriber the callback class.
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        Subscribe();
                        @endcode
                        @par See Also
                        -  No related item.
            */
            virtual void Subscribe(const LTXC::Uxi::ErrorCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Unsubscribes a previously subscribed callback.
                        @param Subscriber the callback to unsubscribe.
            */
            virtual void Unsubscribe(const LTXC::Uxi::ErrorCallback &/* Subscriber*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method is used to package the response according to the specified error response type and send it back to the Unison IO stream .
                        @param Button The button the user pressed
                        @param SequenceNumber The error serial number
                        @par Context
                        Not context dependent.
                        @par Restrictions
                        No restrictions apply.
                        @par Errors
                        In case of an error this method throws an exception.
                        @par Examples
                        See the OverviewIO "Overview" section for brief example code.
                        @code
                        ioUxi.Response(ERR_YES_BUTTON, 123, 1);
                        @endcode
                        @par See Also
                        -  ErrorCallback::Message().
            */
            virtual void Respond(LTXC::Uxi::ErrorButton /* Button*/ , int32_t /* SequenceNumber*/ , int32_t /* Module*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            Call this method to send an error in the Unison IO stream.
                        @param Severity The severity of the error
                        @param Text The error message
                        @param Buttons The buttons to display to the user
                        @return If the buttons list was not empty, this will return a sequence number 
                                that can be used to identify responses to the message.
            */
            virtual int32_t SendMessage(LTXC::Uxi::ErrorSeverity /* Severity*/ , std::string &&/* Text*/ , std::vector<LTXC::Uxi::ErrorButton> &&/* Buttons*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            @par Description
            This method retrieves previously accumulated error messages.
            */
            virtual std::vector<LTXC::Uxi::ErrorDetails> GetHistory() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            ErrorPublisherServant(const ErrorPublisherServant &) = delete;
            ErrorPublisherServant &operator=(const ErrorPublisherServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

        /**
        API for the MIU server
        */
        class MIU : public LTXC::Uipc::Client
        {
        public:
            MIU();
            MIU(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            MIU(const LTXC::Uipc::Object &obj);
            MIU &operator=(const LTXC::Uipc::Object &obj);
            virtual ~MIU();

            static const uint32_t uipcClassId = 429032295U;

            int32_t getInstanceCount(); 
            std::string getInstanceTesterName(int32_t index); 
            LTXC::Uxi::InstanceState getInstanceState(int32_t index); 
            /**
            Get the list of loaded sites per instance
            */
            std::vector<std::vector<bool>> getInstanceSites(); 
            /**
            Starts the tester session. This is equivalent to calling the restart_tester script.
            @param TpraFileName the name of the Tpra file to use when restarting the tester session
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @note returns new process id for Unison session
            */
            void Restart(const std::string &TpraFileName, const std::string &Options, const std::string &LogFile); 
            /**
            Stops MIUServer
            This does not clean up the instances. It is expected that this would be called as part of
                        TesterHost::Kill which will clean up all the processes from the main session and the instances.
            */
            void Kill(); 
            /**
            Get the running release name for a tester. Returns false if no session is active on the tester
            */
            std::string GetRunningReleaseName(); 
            /**
            Get the running build number for a tester. Returns false if no session is active on the tester
            */
            std::string GetRunningBuildNumber(); 
        };

        /**
        API for the MIU server
        */
        class MIUServant : virtual public LTXC::Uipc::Servant
        {
        public:
            MIUServant();
            virtual ~MIUServant();

            static const uint32_t uipcClassId = 429032295U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual int32_t getInstanceCount() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string getInstanceTesterName(int32_t /* index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::Uxi::InstanceState getInstanceState(int32_t /* index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get the list of loaded sites per instance
            */
            virtual std::vector<std::vector<bool>> getInstanceSites() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Starts the tester session. This is equivalent to calling the restart_tester script.
            @param TpraFileName the name of the Tpra file to use when restarting the tester session
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @note returns new process id for Unison session
            */
            virtual void Restart(std::string &&/* TpraFileName*/ , std::string &&/* Options*/ , std::string &&/* LogFile*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Stops MIUServer
            This does not clean up the instances. It is expected that this would be called as part of
                        TesterHost::Kill which will clean up all the processes from the main session and the instances.
            */
            virtual void Kill() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get the running release name for a tester. Returns false if no session is active on the tester
            */
            virtual std::string GetRunningReleaseName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get the running build number for a tester. Returns false if no session is active on the tester
            */
            virtual std::string GetRunningBuildNumber() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            MIUServant(const MIUServant &) = delete;
            MIUServant &operator=(const MIUServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TesterSession> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TesterSession";
            static const size_t numElements = 17;
            static constexpr const char * names[17] = { "IsLoaded", "IsReady", "GetUserName", "GetProgramName", "GetReleaseName", "GetBuildNumber", "IsInstance", "GetBaseTesterName", "GetDefaultFileFilter", "GetProgramPath", "LoadProgram", "NewProgram", "StartTool", "SetOperationMode", "GetTesterInventory", "StartDiagnostics", "Exit", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ProgramSession> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ProgramSession";
            static const size_t numElements = 60;
            static constexpr const char * names[60] = { "GetLoadTime", "AbortLoad", "Unload", "Overlay", "Save", "Reset", "GetLoadedSites", "SetSelectedSites", "GetSelectedSites", "SetDisplaySite", "GetDisplaySite", "GetSharedMemorySegment", "ExecuteFocusCal", "Start", "Restart", "IsReadyForOnLoad", "IsRunning", "SetProgramName", "ExecuteFlow", "ExecuteTestFlow", "ExecuteTestFlowInstance", "OpenTool", "OpenObject", "Pause", "Resume", "IsPaused", "SetExpression", "SetExpressionMultisite", "GetExpression", "TranslateExprString", "SetOpVars", "GetOpVars", "SetFunctionFailcount", "GetFunctionFailcount", "SetFlowPolicy", "GetFlowPolicy", "SetBreak", "GetBreak", "SetTrace", "GetTrace", "SetOverride", "GetOverride", "GetBreakpointNames", "EnableBreakpoint", "IsBreakpointEnabled", "GetInstancesAtBreakpoint", "GetCurrentBreakpointMessage", "ContinueFromBreakpoint", "SetComment", "GetComment", "SetCounter", "GetCounters", "EnablePerformanceState", "IsPerformanceStateEnabled", "GetSystemInformation", "IsChanged", "Exit", "StartInstance", "RestartInstance", "ExecuteFlowInstance", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::GemNotifyCallback> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::GemNotifyCallback";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "GemLinkStateChanged", "GemControlStateChanged", "GemDefaultLinkStateChanged", "GemDefaultControlStateChanged", "GemSpoolStateChanged", "GemTerminalMessage", "RecipeStatus", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::GemNotifyPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::GemNotifyPublisher";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Subscribe", "Unsubscribe", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ProgramNotifyCallback> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ProgramNotifyCallback";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "AtBreakpoint", "LeaveBreakpoint", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ProgramNotifyPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ProgramNotifyPublisher";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Subscribe", "Unsubscribe", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::DatalogManager> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::DatalogManager";
            static const size_t numElements = 29;
            static constexpr const char * names[29] = { "GetDatalogMethods", "SetDatalogFilter", "GetDatalogFilter", "SetScanFailcount", "GetScanFailcount", "SetAfterFailcount", "SetFunctionFailcount", "GetFunctionFailcount", "GetCollectTestSummaryInfo", "SetCollectTestSummaryInfo", "GetSetup", "SetTestIdFilter", "GetTestIdFilter", "SetFileDestination", "GetFileDestination", "SetFileFrequency", "GetFileFrequency", "SetMethod", "GetMethod", "SetMode", "GetMode", "SetEnable", "GetEnable", "SetSampleFrequency", "GetSampleFrequency", "SetType", "GetType", "SetAttribute", "GetAttributes", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Production> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Production";
            static const size_t numElements = 54;
            static constexpr const char * names[54] = { "GetBinInfo", "GetLotInformation", "SetLotInformation", "SetLotSummaryType", "GetLotSummaryType", "StartOfLot", "EndOfLot", "StartOfWafer", "EndOfWafer", "EnableSummary", "IsSummaryEnabled", "OutputPartialSummary", "OutputFinalSummary", "ClearPartialSummary", "ClearFinalSummary", "GetWaferDescriptor", "SetWaferCoordinates", "GetWaferCoordinates", "SetWaferInformation", "SetSubstrateInformation", "SetWaferCenterDie", "SetWaferCoordDirection", "SetWaferFirstDie", "SetWaferReferenceDie", "GetWaferReferenceDie", "SetSummaryType", "SetQAMode", "GetQAMode", "SetQARetestCount", "GetQARetestCount", "EnableSampling", "IsSamplingEnabled", "EnableTestSampling", "IsTestSamplingEnabled", "GetSamplingStartAfter", "SetSamplingStartAfter", "GetSamplingInterval", "SetSamplingInterval", "EnableSkipping", "IsSkippingEnabled", "EnableTestSkipping", "IsTestSkippingEnabled", "GetTestNumbers", "SetLotRetest", "GetLotRetest", "SetLotRetestBins", "SetLotRetestBinNames", "GetLotRetestBinNumbers", "GetLotRetestBinNames", "StartOfLotInstance", "EndOfLotInstance", "StartOfWaferInstance", "EndOfWaferInstance", "OutputFinalSummaryInstance", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Profiler> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Profiler";
            static const size_t numElements = 24;
            static constexpr const char * names[24] = { "Start", "Stop", "Transfer", "Reset", "SetMode", "GetMode", "SetName", "GetName", "SetPath", "GetPath", "EnableAsciiWaveform", "IsAsciWaveformEnabled", "EnableCsv", "IsCsvEnabled", "EnableWaveformObjectGeneration", "IsWaveformObjectGenerationEnabled", "EnableHtmlSummary", "IsHtmlSummaryEnabled", "EnableStats", "IsStatsEnabled", "SetSampleSize", "GetSampleSize", "SetPresentation", "GetPresentation", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Objects> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Objects";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "GetActive", "SetActive", "GetNames", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ExternalEquipmentManager> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ExternalEquipmentManager";
            static const size_t numElements = 12;
            static constexpr const char * names[12] = { "AddEquipment", "DeleteEquipment", "GetEquipmentNames", "GetActiveEquipment", "SetActiveEquipment", "SetRobotNames", "GetRobotNames", "SetRobot", "GetRobot", "DeleteRobot", "GetOptions", "SetOptions", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Famodule> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Famodule";
            static const size_t numElements = 14;
            static constexpr const char * names[14] = { "Invoke", "InvokeParam", "InvokeSite", "InvokeParamSite", "SetInt", "SetSiteInt", "SetString", "SetSiteString", "GetInt", "GetSiteInt", "GetString", "GetSiteString", "GetEquipmentList", "SendCommand", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ImaServerCtrl> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ImaServerCtrl";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Reconnect", "WriteLineWithModule", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StateCallback> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StateCallback";
            static const size_t numElements = 60;
            static constexpr const char * names[60] = { "ProgramLoading", "ProgramLoaded", "ProgramLoadAborted", "ProgramUnloaded", "ProgramSaving", "ProgramSaved", "ProgramUnloading", "ProgramLoadFailed", "ProgramStarting", "ProgramResetting", "ProgramResetDone", "FocusCalibrating", "PatternLoading", "ResolvingTiming", "DatalogFileClosed", "DatalogFileOpened", "ExpressionChanged", "ObjectChanged", "DatalogFilterChanged", "DatalogFailOverrideFilterChanged", "BreakpointChanged", "FocusCalibrationDone", "TransferProfile", "ProgramReady", "ProgramRunning", "ProgramLoadContinuing", "ProgramLoadProgress", "ProgramValidating", "PatternLoadingOnDemand", "PatternLoadContinuing", "ProgramSaveContinuing", "ProgramOverlayContinuing", "AtBreakpoint", "SummaryCompleted", "OperatorChanged", "LotIdChanged", "LotStart", "LotEnd", "SublotIdChanged", "WaitData", "FocusCalibrationBeginning", "PowerFault", "LibraryCompiling", "LibraryCompiled", "RobotChanged", "OpVarSet", "PatternCompiling", "PatternCompiled", "ProgramRunDone", "TesterRestarted", "StreamChanged", "TesterReady", "AlarmCleared", "AlarmSet", "TesterStateChanged", "WaferStart", "WaferEnd", "SelectedSitesChanged", "LoadedSitesChanged", "TesterRestarting", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StatePublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StatePublisher";
            static const size_t numElements = 8;
            static constexpr const char * names[8] = { "Subscribe", "SubscribeObjectExpressionChanges", "Unsubscribe", "SendRecipeStatus", "SendTesterStateChanged", "GetTestResultHistory", "GetJobLoadingHistory", "GetTesterStateHistory", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Gem> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Gem";
            static const size_t numElements = 17;
            static constexpr const char * names[17] = { "Load", "AddRecipe", "GetRecipe", "DeleteRecipe", "GetRecipeList", "AckMessageReceived", "SendMessageToHost", "GetControlState", "SetControlState", "GetDefaultControlState", "SetDefaultControlState", "GetLinkState", "EnableLinkState", "GetDefaultLinkState", "EnableDefaultLinkState", "GetSpoolState", "IsLocal", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StreamCallback> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StreamCallback";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Message", "Response", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StreamPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StreamPublisher";
            static const size_t numElements = 6;
            static constexpr const char * names[6] = { "Subscribe", "Unsubscribe", "Response", "ReadInput", "WriteOutput", "GetHistory", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::IOStreamManager> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::IOStreamManager";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "AddClient", "DeleteClient", "GetClients", "GetStreams", "SetStreams", "SetDatalogDataviewerDestination", "GetDatalogDataviewerDestination", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ErrorCallback> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ErrorCallback";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Message", "Response", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ErrorPublisher> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ErrorPublisher";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "Subscribe", "Unsubscribe", "Respond", "SendMessage", "GetHistory", };
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::MIU> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::MIU";
            static const size_t numElements = 8;
            static constexpr const char * names[8] = { "getInstanceCount", "getInstanceTesterName", "getInstanceState", "getInstanceSites", "Restart", "Kill", "GetRunningReleaseName", "GetRunningBuildNumber", };
        };
    }
}
#endif

