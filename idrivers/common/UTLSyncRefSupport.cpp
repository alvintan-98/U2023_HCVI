#include <dev/UTLSyncRefSupport.h>

// This routine will find the specified PropertyManager and then check if it has SelfSufficient
// physical drivers connected to it. If not, the routine will return a NULL pointer.
static UTL_PROPERTY_MANAGER *UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
{
    if (generic_driver_name != NULL) {
        static UTL_DRIVER_MANAGER *DM = NULL;
        if (DM == NULL)
            DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL) {
            UTL_PROPERTY_MANAGER *PM = DM -> GetPropertyManager(generic_driver_name);
            if (PM != NULL) {                                   // check that there are valid self sufficient physical drivers
                int ndrivers = DM -> GetDriversNum();
                for (int ii = 0; ii < ndrivers; ii++) {
                    UTL_DRIVER *drv = DM -> GetDriver(ii);
                    if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || 
                                                (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
                        const char *drv_gen = drv -> GetGenericName();
                        if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0)) {
                            if (drv -> ModelSupported(model))
                                return PM;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

bool UTL_GetSyncRefDestinationLine(const StringS& syncref, const PinML& pins, IntM1D& line)
{
	if ( syncref.Length() < 1 )
	{
		return false;
	}
 
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        bool result = false;
        if (PMan == NULL)
            PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan != NULL) {
            UTL_SR_TASK_STRUCT st(UTL_SR_GET_DEST_LINES, syncref, pins, line);
            PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
            result = st.Result;
        }
        return result;
 
}

bool UTL_GetSyncRefSourceLine(const StringS& syncref, const PinML& pins, IntM1D& line)
{
	if ( syncref.Length() < 1 )
	{
		return false;
	}
 
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        bool result = false;
        if (PMan == NULL) 
            PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan != NULL) {
            UTL_SR_TASK_STRUCT st(UTL_SR_GET_SRC_LINES, syncref, pins, line);
            PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
            result = st.Result;
        }
        return result;
}

/// Returns the actual crates and virtual lines allocated to connect the given sync reference and pins.
/// On DMDx the crates will be assigned a value of -1
bool UTL_GetSyncRefGDTLine(const UTL::StringS& syncref, const UTL::PinML& pins, UTL::IntM1D& crates, UTL::IntM1D& lines)
{
    if (syncref.Length() < 1)
    {
        return (false);
    }

    static UTL_PROPERTY_MANAGER *PMan = NULL;
    bool result = false;
    if (PMan == NULL)
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
    if (PMan != NULL)
    {
        UTL_SR_TASK_STRUCT st(UTL_SR_GET_GDT_LINES, syncref, pins, crates, lines);
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
        result = st.Result;
    }
    return (result);
}

/// Returns the actual crate and  virtual pattern trigger source line allocated for the given sync reference and site.
/// On DMDx the crate will be assigned a value of -1
bool UTL_GetSyncRefGDTSourceLineForPatternTrigger(const StringS& syncref, UTL::SITE site, IntS& crate, IntS& patTrigLine)
{
    if (syncref.Length() < 1)
        return (false);

    static UTL_PROPERTY_MANAGER *PMan = NULL;
    bool result = false;
    if (PMan == NULL)
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);

    if (PMan != NULL)
    {
        IntM1D lines(1);
        IntM1D crates(1);
        PinML dummy;
        UTL_SR_TASK_STRUCT st(UTL_SR_GET_PAT_TRIG_GDT_LINE, syncref, dummy, crates, lines);
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
        patTrigLine = (lines[0].GetConfig() == SV_SCALAR_S) ? lines[0].GetScalarValue() : lines[site][0];
        crate = (crates[0].GetConfig() == SV_SCALAR_S) ? crates[0].GetScalarValue() : crates[site][0];
        result = st.Result;
    }
    return (result);
}

bool UTL_GetSyncRefBackplaneLine(const StringS& syncref, IntM& line)
{
	if ( syncref.Length() < 1 )
    {
        return false;
    }
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    bool result = false;
    if (PMan == NULL) 
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
    if (PMan != NULL) {
        UTL_SR_TASK_STRUCT st(UTL_SR_GET_BKP_LINES, syncref, line);
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
        result = st.Result;
    }
    return result;
 
}

/// Returns the pattern trigger resources and source sync line allocated to them for the current burst.
/** This information is used by the instrument driver to make the connection between the pattern trigger 
  * resources to their corresponding system backplane sync lines. The return results will be filtered by 
  * hwTypes. Only resources which are allocated to the given hwTypes will be returned. Returns false 
  * if no burst is currently connected. 
 */
bool UTL_GetSyncRefPatternTriggerAndSyncLine(utl_HWAttr hwTypes, std::vector<UTL_PatternTrigger> &triggers, std::vector<int> &lines, std::vector<std::string> &syncRefs)
{
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    bool result = false;
    if (PMan == NULL) 
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
    if (PMan != NULL) {
        UTL_SR_TASK_STRUCT st(UTL_SR_GET_PATTERN_TRIGGER, hwTypes);
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
        //
        // find the shortest of the 4 arrays (this is just insurance, they better all be the same size)
        int numTriggers = std::min (std::min(st.SlotId.size(), st.SegmentId.size()), std::min(st.InstanceId.size(), st.SyncLinesVal.size()));
        for (int i = 0; i < numTriggers; i++)
        {
            triggers.push_back(UTL_PatternTrigger(st.SlotId[i], st.SegmentId[i], st.InstanceId[i]));
            lines.push_back(st.SyncLinesVal[i]);
            syncRefs.push_back(st.SyncRefs[i]);
        }
        result = st.Result;
    }
    return result;
}

bool UTL_ReportRFTriggerPins(const StringS& syncref, const PinML& pins, const PinML& sub_pins, const bool is_source, const int rf_setup_id, const int transaction_count)
{
    if ( syncref.Length() < 1 )
        return false;

    static UTL_PROPERTY_MANAGER *PMan = NULL;
    bool result = false;
    if (PMan == NULL) 
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);

    if (PMan != NULL) {
        int context_id(rf_setup_id+1); // SYNC_MODEL uses context_id == 0 as non-RF
        UTL_SR_TASK_STRUCT st(UTL_SR_REPORT_RF_TRIGGGER_PINS, syncref, pins, sub_pins, is_source, context_id, transaction_count);
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
        result = st.Result;
    }
    return result;
}

bool UTL_ResolveRFTriggers()
{
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    bool result = false;
    if (PMan == NULL) 
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);

    if (PMan != NULL) {
        UTL_SR_TASK_STRUCT st(UTL_SR_RESOLVE_RF_TRIGGGERS);
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
        result = st.Result;
    }
    return result;
}

void UTL_ReportDeletedRFSetup(const int rf_setup_id)
{
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    bool result = false;
    if (PMan == NULL) 
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);

    if (PMan != NULL) {
        int context_id(rf_setup_id+1); // SYNC_MODEL uses context_id == 0 as non-RF
        UTL_SR_TASK_STRUCT st(UTL_SR_REPORT_DELETED_RF_SETUP);
        st.ContextID = context_id;
        PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    }
}

