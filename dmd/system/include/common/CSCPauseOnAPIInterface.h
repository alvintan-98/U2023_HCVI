#ifndef INCLUDE_RTOM_CSCPAUSEONAPIINTERFACE_H_HEADER_INCLUDED_C0DA4181
#define INCLUDE_RTOM_CSCPAUSEONAPIINTERFACE_H_HEADER_INCLUDED_C0DA4181

#include <string>
#include "CscDmdApi.h"

namespace csc {

enum eTestType {
    PIN_PMU,
    PMU,
    DPS,
    FUNC,
    VARIABLE,
    VIS,
	HDVI,
    UNKNOWN
};

}

// Class
//     CSCPauseAPIInterface
// Description
//    This is the interface class for all APIs to use to check if it is in
// pause condition. The implementation is in test executive. This is a
// singleton class too. Because the object will be  passed from test executive.
// And has to be same instance.
class CSCPauseOnAPIInterface
{
 public:
   // ------------------------------------------------------------------------
   // NAME
   // 
   //   isPauseOn
   // 
   // SYNOPSIS
   // 
   //      bool isPauseOn()
   // 
   // RETURN VALUE
   // 
   //    true - pause is on
   //    false - pause is off..
   // 
   // ARGUMENTS
   //    NONE.
   // 
   // DESCRIPTIONS
   // 
   // The function checks if the pause is on. pause is on means all pause
   // condition
   // previously set is enabled. If off, all pause condition will turn off.
   // This will be used in APIs to check the pause condition.
   // 
   // ------------------------------------------------------------------------
   virtual bool isPauseOn() = 0;

   // ------------------------------------------------------------------------
   // NAME
   // 
   //   pauseOnTest
   // 
   // SYNOPSIS
   // 
   //    void pauseOnTest(csc::eTestType test, CSCControlFlags testStatus)
   // 
   // RETURN VALUE
   // 
   //    none.
   // 
   // ARGUMENTS
   //   CSCTestType - pmu, dps, func.. to check for pause condition.
   //   CSCAPIStatus status - pass, fail.
   // 
   // DESCRIPTIONS
   // 
   // The function check the pause condition, if pause on, start parser to
   // parse
   // command. Otherwise, it will continue.
   // 
   // 
   // ------------------------------------------------------------------------
   virtual bool pauseOnTest(csc::eTestType test, CSC::DMD::CSCControlFlags testStatus) = 0;

   virtual bool pauseOnEvent(CSC::DMD::CSCControlFlags event) = 0;

   virtual bool pauseOnPatternExec() = 0;
   virtual bool pauseRun() = 0;
   virtual bool pauseOnObject(const std::string& name) = 0;
   virtual bool pauseOnFlowNode(const std::string& name) = 0;

   // ------------------------------------------------------------------------
   // NAME
   // 
   //   pauseOnAPI
   // 
   // SYNOPSIS
   // 
   //    void pauseOnAPI(char *APIName)
   // 
   // RETURN VALUE
   // 
   //    none.
   // 
   // ARGUMENTS
   //    char * APIName - it will tell user where they pause.
   // 
   // DESCRIPTIONS
   // 
   // The function check the pause condition, if pause on, start parser to
   // parse 
   // command. Otherwise, it will continue.
   // 
   // 
   // ------------------------------------------------------------------------
   virtual bool pauseOnAPI(const std::string &apiName) = 0;
   virtual bool pauseOnAPI(const std::string &apiName, const std::string& altApiName) = 0;

   // set pause check flag.
   virtual void setPauseOnFlag(bool onOff) = 0;

   // get pause check flag.
   virtual bool getPauseOnFlag() = 0;

   // enable/disable pause.
   virtual void enable(bool enable) = 0;

   // set stop check flag.
   virtual void setCheckStop(bool onOff) = 0;

   virtual ~CSCPauseOnAPIInterface();
protected:
   CSCPauseOnAPIInterface(const CSCPauseOnAPIInterface& right);

 private:
   // The singleton instance. It will set by test executive passing a single
   // object.
   static CSCPauseOnAPIInterface* m_instance;
};



#endif /* INCLUDE_RTOM_CSCPAUSEONAPIINTERFACE_H_HEADER_INCLUDED_C0DA4181 */
