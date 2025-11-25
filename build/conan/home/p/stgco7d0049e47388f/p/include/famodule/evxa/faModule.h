#ifndef __FAPROC_USER_MODULE_API_HEADER__

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include <cmos_curi_interface_events.h>
#include <curi_userHooks.h>
#include <isg_platform_plugins.h>
#include <memory>

#include "ProgramControlWrapper.h"

#define _FAPROC_STRINGIFY_(X) _FAPROC_STRINGIFY_INTERMEDIATE_(X)
#define _FAPROC_STRINGIFY_INTERMEDIATE_(X) #X


#if __x86_64__
typedef int32_t FA_LONG;
typedef uint32_t FA_ULONG;
#define _FAPROC_LONG_FS_ d
#define _FAPROC_ULONG_FS_ u
#else
typedef long FA_LONG;
typedef unsigned long FA_ULONG;
#define _FAPROC_LONG_FS_ ld
#define _FAPROC_ULONG_FS_ lu
#endif


class CfaModuleInterface : public isg::platform_interface::CUserInterface {
public:
	CfaModuleInterface() {}

	virtual ~CfaModuleInterface() {}

	// Some example tester access functions, will be expanded upon.        

	virtual const std::string& testerName(void) = 0;

	virtual bool getTesterInfo(std::string& testerName, int& head) = 0;

	virtual bool load(const std::string& whichProgram, bool wait, bool display) = 0;

	virtual bool getProgramPath(std::string& whichProgram) = 0;

	virtual std::ostream& debugStream(void) = 0;

	virtual std::ostream& debugStream(const std::string& text, bool eos = false) = 0;

    virtual ProgramControl& programCtrl(void) = 0;

    virtual EVXAStatus getEvxaStatus(void) = 0;

    virtual bool       getEvxaStatusBuffer(std::string& evxaStatus) = 0;

    virtual void       clearEvxaStatus(void) = 0;

    virtual bool getEvxaExpression(const std::string& token, std::string& value, EVX_EXPR_DISPLAY_MODE mode) = 0;

    virtual bool setEvxaExpression(const std::string& token, const std::string& value) = 0;

    virtual bool createPoll(const std::string& pollReference, const std::string& pollStr, FA_LONG pollID, std::string& pollReply, FA_ULONG approxTime_ms = 20) = 0;

    virtual bool createPoll(const std::string& pollReference, const std::string& pollStr, FA_LONG pollID, FA_ULONG approxTime_ms = 20) = 0;

    virtual void sendTEMSMessage(const std::string &uri, const std::string &message) = 0;
};



class CFaModule : public isg::platform_interface::CUserHooks {
    private:
        CfaModuleInterface& m_ctrl;

    public:
        CFaModule(CfaModuleInterface& eCtrl) : isg::platform_interface::CUserHooks(eCtrl), m_ctrl(eCtrl)
        {}

        CFaModule(CfaModuleInterface& eCtrl, std::string& erStr, FA_LONG& erCode)
                     : isg::platform_interface::CUserHooks(eCtrl, erStr, erCode), m_ctrl(eCtrl)
        {}

        CFaModule(CfaModuleInterface& eCtrl, std::string& erStr, FA_LONG& erCode, const std::string& hName, const std::string& hVersion, FA_LONG hVerNum)
                     : isg::platform_interface::CUserHooks(eCtrl, erStr, erCode, hName, hVersion, hVerNum), m_ctrl(eCtrl)
        {}

        virtual ~CFaModule() {}

        CfaModuleInterface& ctrl(void) { 
            ProgramControl::enableProgramCtrl(); // This is going to flag that the famodule has been recompiled
            return m_ctrl; 
        }

	virtual bool evxioMessage(bool responseNeeded, bool responseAquired, const std::string& evxio_msg) { return true; }
};


#define __FAPROC_USER_MODULE_API_HEADER__
#endif // __FAPROC_USER_MODULE_API_HEADER__
