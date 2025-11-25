#ifndef UDIAGS_CONTROLLAYER_H
#define UDIAGS_CONTROLLAYER_H

#include <map>
#include <PinVars.h>
#include <UDSDiagSupportConstants.h>

namespace UDS
{

class UDSTask;
    class UTL_UDSGlobalTaskList;

    class UDIAGS_ControlLayer
    {
    public:
        static UDIAGS_ControlLayer *GetUDIAGS_ControlLayer();
        bool ExecuteTask(int index);    // Invoke TaskExecute on the indicated task
        bool Initialize(int index);     // Invoke InitParams on the indicated task
        bool Update(int index);         // Invoke UpdateCharParams of the indicated task
        bool ExecuteAction(int index);  // Execute custom action (not implemented)
        int GetTaskStatus(int index);   // return UDS::DiagStatus
        UDSTask *GetTask(int index, bool createIfNotFound = false);
        void ReloadLibraries();  //163665
        int GetTaskIdFromName(const char *name);
        UTL_UDSGlobalTaskList *GetGlobalTaskList();
        void SetConfiguredPins (UTL::PinML pinExpr);
        UTL::PinML GetConfiguredPins ();
        bool SetCharParameter(const char *TaskName, const char *Name, int Value);
        bool SetCharParameter(const char *TaskName, const char *Name, unsigned int Value);
        bool SetCharParameter(const char *TaskName, const char *Name, double Value);
        bool SetCharParameter(const char *TaskName, const char *Name, bool Value);
        bool SetCharParameter(const char *TaskName, const char *Name, const char *Value);
        // DiagBridgeTM interface to characterization parameters.
        int  GetNumCharParameter(int task_index);
        bool GetCharParameter(int task_index, int param_index, UTL::StringS &Name, UTL::BasicVar &defaultValue, UTL::StringS &desc);
        bool SetCharParameter(int task_index, const UTL::StringS &Name, const UTL::BasicVar &value);
    private:
        UDIAGS_ControlLayer(); // don't let anyone create an instance, except through GetUDIAGS_ControlLayer()
        static UDIAGS_ControlLayer *ptrUDIAGS_ControlLayer;
        UTL::PinML configuredPins;
        std::map <int, UDSTask *> taskPointers;                  // indexed by task number in the global tasklist
        std::map <std::string, void *> openLibs;
    }; // class UDIAGS_ControlLayer {
}
#endif
