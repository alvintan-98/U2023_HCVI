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

namespace LTXC
{
    namespace Uxi
    {
        /**
        The tester class can be used to communicate with a tester or simulator
        on a local or a remote host.
        */
        class TesterHost : public LTXC::Uipc::Client
        {
        public:
            TesterHost();
            TesterHost(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            TesterHost(const LTXC::Uipc::Object &obj);
            TesterHost &operator=(const LTXC::Uipc::Object &obj);
            virtual ~TesterHost();

            static const uint32_t uipcClassId = 3233066467U;

            /**
            Get the name of the currently selected tester
            */
            std::string GetTesterName(); 
            /**
            Get the path to the tester directory
            */
            std::string GetTesterPath(); 
            /**
            Starts the tester session with optional instancing.
            @param ReleaseOrTpraFile the name of the Tpra file or target release to use when restarting the tester session
                        @param ProgramFile optional name of the Program file to use for the instance configuration
                        @param AdapterBoardName optional name of the Adapterboard to use for the instance configuration
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @par Context
                        The ReleaseOrTpraFile must be specified and will take precedence in Restart. If a test program's tpra file exists, the tpra file will be ignored.
                        @note returns new process id for Unison session
            */
            int32_t Restart(const std::string &ReleaseOrTpraFile, const std::string &ProgramFile, const std::string &AdapterBoardName, bool NonInstanced, const std::string &Options, const std::string &LogFile); 
            /**
            Starts the tester session with instancing and then loads the given program. Does not wait for the program
            to load
            
                        @param ReleaseOrTpraFile the name of the release or Tpra file to use when restarting the tester session
                        @param ProgramFile the test program to load
                        @param AdapterBoardName the test program to use for the instance configuration
                        @param NonInstanced don't use instancing even if the adapterboard specifies it
                        @param UtlmonOptions options to be passed to utlmon
                        @param UtlrtOptions options to be passed to utlrt, e.g. "-noGUI"
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @param Wait true if you want the function to wait for the program load to complete before returning
                        @param Timeout timeout time in seconds. Note: timeout applies only to utlmon coming up, not the program load.
            */
            void LoadProgram(const std::string &ReleaseOrTpraFile, const std::string &ProgramFile, const std::string &AdapterBoardName, bool NonInstanced, const std::string &UtlmonOptions, const std::string &UtlrtOptions, const std::string &LogFile, bool Wait, int32_t Timeout); 
            /**
            Starts the tester session with a new program configuration. Does not wait for the program to load
            @param ReleaseOrTpraFile the name of the release or Tpra file to use when restarting the tester session
                        @param ProgramFile the test program to load
                        @param UtlmonOptions options to be passed to utlmon
                        @param UtlrtOptions options to be passed to utlrt, e.g. "-noGUI"
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @param Wait true if you want the function to wait for the program load to complete before returning
                        @param Timeout timeout time in seconds. Note: timeout applies only to utlmon coming up, not the program load.
            */
            void NewProgram(const std::string &ReleaseOrTpraFile, const std::string &ProgramName, const std::string &UtlmonOptions, const std::string &UtlrtOptions, const std::string &LogFile, bool Wait, int32_t Timeout); 
            /**
            Starts a new diagnostics session
            @param ReleaseOrTpraFile the name of the release or Tpra file to use when restarting the tester session
                        @param Wait true if you want the function to wait for the program load to complete before returning
                        @param Timeout timeout time in seconds. Note: timeout applies only to utlmon coming up, not the program load.
            */
            void StartDiagnostics(const std::string &ReleaseOrTpraFile, const std::string &UtlmonOptions, const std::string &UtlrtOptions, const std::string &LogFile, bool Wait, int32_t Timeout); 
            /**
            Abort an ongoing program load
            */
            void AbortLoad(); 
            /**
            Stops the tester session. Any loaded testprogram will be unloaded.
            @param LogFile the name of the file to log any output from the restart_tester script.
            */
            void Kill(const std::string &LogFile); 
            /**
            Stops the tester session, now.
            @param LogFile the name of the file to log any output from the restart_tester script.
            */
            void KillNoWait(const std::string &LogFile); 
            /**
            Get the running release name for a tester. Returns false if no session is active on the tester
            */
            std::string GetRunningReleaseName(); 
            /**
            Get the running build number for a tester. Returns false if no session is active on the tester
            */
            std::string GetRunningBuildNumber(); 
            /**
            Set an env var, used by UPI SetEnv, throws with strerror from setenv on error
            */
            void SetEnv(const std::string &name, const std::string &value); 
            /**
            Unset an env var, used by UPI SetEnv, does not throw error if var does not exist
            */
            void UnsetEnv(const std::string &name); 
            /**
            Get an env var, used by UPI GetEnv, throws with strerror from setenv on error
            */
            std::string GetEnv(const std::string &name); 
        };

        /**
        The tester class can be used to communicate with a tester or simulator
        on a local or a remote host.
        */
        class TesterHostServant : virtual public LTXC::Uipc::Servant
        {
        public:
            TesterHostServant();
            virtual ~TesterHostServant();

            static const uint32_t uipcClassId = 3233066467U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            Get the name of the currently selected tester
            */
            virtual std::string GetTesterName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get the path to the tester directory
            */
            virtual std::string GetTesterPath() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Starts the tester session with optional instancing.
            @param ReleaseOrTpraFile the name of the Tpra file or target release to use when restarting the tester session
                        @param ProgramFile optional name of the Program file to use for the instance configuration
                        @param AdapterBoardName optional name of the Adapterboard to use for the instance configuration
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @par Context
                        The ReleaseOrTpraFile must be specified and will take precedence in Restart. If a test program's tpra file exists, the tpra file will be ignored.
                        @note returns new process id for Unison session
            */
            virtual int32_t Restart(std::string &&/* ReleaseOrTpraFile*/ , std::string &&/* ProgramFile*/ , std::string &&/* AdapterBoardName*/ , bool /* NonInstanced*/ , std::string &&/* Options*/ , std::string &&/* LogFile*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Starts the tester session with instancing and then loads the given program. Does not wait for the program
            to load
            
                        @param ReleaseOrTpraFile the name of the release or Tpra file to use when restarting the tester session
                        @param ProgramFile the test program to load
                        @param AdapterBoardName the test program to use for the instance configuration
                        @param NonInstanced don't use instancing even if the adapterboard specifies it
                        @param UtlmonOptions options to be passed to utlmon
                        @param UtlrtOptions options to be passed to utlrt, e.g. "-noGUI"
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @param Wait true if you want the function to wait for the program load to complete before returning
                        @param Timeout timeout time in seconds. Note: timeout applies only to utlmon coming up, not the program load.
            */
            virtual void LoadProgram(std::string &&/* ReleaseOrTpraFile*/ , std::string &&/* ProgramFile*/ , std::string &&/* AdapterBoardName*/ , bool /* NonInstanced*/ , std::string &&/* UtlmonOptions*/ , std::string &&/* UtlrtOptions*/ , std::string &&/* LogFile*/ , bool /* Wait*/ , int32_t /* Timeout*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Starts the tester session with a new program configuration. Does not wait for the program to load
            @param ReleaseOrTpraFile the name of the release or Tpra file to use when restarting the tester session
                        @param ProgramFile the test program to load
                        @param UtlmonOptions options to be passed to utlmon
                        @param UtlrtOptions options to be passed to utlrt, e.g. "-noGUI"
                        @param LogFile the name of the file to log any output from the restart_tester script.
                        @param Wait true if you want the function to wait for the program load to complete before returning
                        @param Timeout timeout time in seconds. Note: timeout applies only to utlmon coming up, not the program load.
            */
            virtual void NewProgram(std::string &&/* ReleaseOrTpraFile*/ , std::string &&/* ProgramName*/ , std::string &&/* UtlmonOptions*/ , std::string &&/* UtlrtOptions*/ , std::string &&/* LogFile*/ , bool /* Wait*/ , int32_t /* Timeout*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Starts a new diagnostics session
            @param ReleaseOrTpraFile the name of the release or Tpra file to use when restarting the tester session
                        @param Wait true if you want the function to wait for the program load to complete before returning
                        @param Timeout timeout time in seconds. Note: timeout applies only to utlmon coming up, not the program load.
            */
            virtual void StartDiagnostics(std::string &&/* ReleaseOrTpraFile*/ , std::string &&/* UtlmonOptions*/ , std::string &&/* UtlrtOptions*/ , std::string &&/* LogFile*/ , bool /* Wait*/ , int32_t /* Timeout*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Abort an ongoing program load
            */
            virtual void AbortLoad() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Stops the tester session. Any loaded testprogram will be unloaded.
            @param LogFile the name of the file to log any output from the restart_tester script.
            */
            virtual void Kill(std::string &&/* LogFile*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Stops the tester session, now.
            @param LogFile the name of the file to log any output from the restart_tester script.
            */
            virtual void KillNoWait(std::string &&/* LogFile*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get the running release name for a tester. Returns false if no session is active on the tester
            */
            virtual std::string GetRunningReleaseName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get the running build number for a tester. Returns false if no session is active on the tester
            */
            virtual std::string GetRunningBuildNumber() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set an env var, used by UPI SetEnv, throws with strerror from setenv on error
            */
            virtual void SetEnv(std::string &&/* name*/ , std::string &&/* value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Unset an env var, used by UPI SetEnv, does not throw error if var does not exist
            */
            virtual void UnsetEnv(std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Get an env var, used by UPI GetEnv, throws with strerror from setenv on error
            */
            virtual std::string GetEnv(std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            TesterHostServant(const TesterHostServant &) = delete;
            TesterHostServant &operator=(const TesterHostServant &) = delete;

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
        template <> struct traits< ::LTXC::Uxi::TesterHost> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TesterHost";
            static const size_t numElements = 14;
            static constexpr const char * names[14] = { "GetTesterName", "GetTesterPath", "Restart", "LoadProgram", "NewProgram", "StartDiagnostics", "AbortLoad", "Kill", "KillNoWait", "GetRunningReleaseName", "GetRunningBuildNumber", "SetEnv", "UnsetEnv", "GetEnv", };
        };
    }
}
#endif

