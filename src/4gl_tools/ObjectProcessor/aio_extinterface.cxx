// HISTORY:
//   07-16-97  RST  Adding Region Timer.


#include <stdio.h>
// #include <aio_stage1.hxx>
// #include <aio.h>
// #include <aio.tab.h>
// #include <object_load.hxx>

#include <EVO_ExtIntf.hxx>
#include <TestProg.hxx>
#include <VirtNamePool.hxx>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/ExternalInterface.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetExternalInterface function (which takes a ExternalInterface BaseSymbol object as input and
// outputs a ProgramData::ExternalInterface object) with the central dispatcher.
std::shared_ptr<ProgramData::ExternalInterface> GetExternalInterface(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerExternalInterface(EV_EXTINTF, GetExternalInterface);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::ExternalInterface& programDataObject)
{
    if (object->GetType() != EV_EXTINTF)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_ExtIntf* externalInterface = static_cast<EVO_ExtIntf*>(object);

    if (externalInterface == nullptr)
        return;

    externalInterface->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, object);

    // This will only happen when overlaying the active external interface
    bool restoreActiveExternalInterface = false;
    if (object == EV_CURTP->GetActiveExtIntf())
        restoreActiveExternalInterface = true;

    if (programDataObject.robotName)
    { // something to load
        externalInterface->InsertRobot(programDataObject.robotName->c_str());
        for (const ProgramData::Field<ProgramData::ExternalInterface_Setting>& settingField : programDataObject.settings)
        {
            if (settingField)
            {
                ProgramData::ExternalInterface_Setting setting = *settingField;
                if (setting.field && setting.value)
                    externalInterface->InsertOption(setting.field->c_str(), setting.value->c_str());
            }
        }
    }
    if (restoreActiveExternalInterface)
        EV_CURTP->SetActiveExtIntf(externalInterface);
}

std::shared_ptr<ProgramData::ExternalInterface> GetExternalInterface(const BaseSymbol* object)
{
    tr_check_shm_sem_c                              CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::ExternalInterface> rval = std::shared_ptr<ProgramData::ExternalInterface>(new ProgramData::ExternalInterface());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_EXTINTF)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));


    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVO_ExtIntf* externalInterface = static_cast<const EVO_ExtIntf*>(object);

    const char* robotName = externalInterface->GetRobot();
    if (robotName && *robotName)
        rval->robotName = robotName;

    int numOptions = externalInterface->NumOptions();
    for (int i = 0; i < numOptions; ++i)
    {
        char *token = nullptr, *value = nullptr;
        if (externalInterface->GetOption(i, token, value))
        {
            ProgramData::ExternalInterface_Setting setting;
            if (token && value)
            {
                setting.field = token;
                setting.value = value;
                rval->settings.push_back(setting);
            }
        }
    }
    return rval;
}
#ifdef LEGACY_ASCII

boolean EVA_Ext_Intf::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    TR_DEBUG0(EV_OBJLOAD, BIT_12, FALSE, "ENTER EVA_Ext_Intf::Load()");
    if (GetShmAddr() != NULL)
	return TRUE;
    
    EVO_ExtIntf* ext_intf           = NULL;
    boolean set_active_ext_inf = FALSE;
    
    if (GetName() != NULL)
    {
        EVO_ExtIntf* an_obj = (EVO_ExtIntf*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

       boolean request = FALSE;
       boolean overlay = FALSE;
       InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
       {
	  BaseSymbol* active_ext_inf = EV_CURTP->GetActiveExtIntf();
	  if (active_ext_inf == an_obj)
	    set_active_ext_inf = TRUE;
 
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_ExtIntf(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
       } // if request overlay and do overlay

        if (iov)
            delete iov;
       an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
       an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
       ext_intf = an_obj;
    }
    else
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_13, FALSE, "\tMaking new EVO_ExtIntf");
        ext_intf = new (BASE_SHMINFO) EVO_ExtIntf();
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tNew name is %s", GetName());
    }

    tr_assert(ext_intf != NULL);
    SetShmAddr(ext_intf);
    
    if (GetAioPath() != NULL)
        ext_intf->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        ext_intf->PutAioFileName(GetAioFile());

    if (GetComment() != NULL)
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tPuting in comment %s", GetComment());
        ext_intf->PutComment(GetComment());
    }

    if (GetFlavorFilter() != NULL)
        ext_intf->PutFlavorFilter((const char*)GetFlavorFilter());

    ext_intf->SetUserPrivacy(GetPrivacy());
    
    boolean success = TRUE;
    VNamePool error_msg;
    {
       char err[4096] = "";
        sprintf(err, "External Interface, %s, in %s at %d,", EV_NS(GetName()),
                EV_NS(ext_intf->GetAioLoadFromFile()),
                ext_intf->GetEvaLineNumber());
        error_msg.AddName(err);
    }

    int num_names = NumNames();
    if (num_names != 0)
    { // EIM in object
        for (int i = 0; i < num_names; i++)
        {
            const char* name = NameList[i];
            if (name != NULL)
            {
                if ((strcmp(name, "TFCD20") == 0) || (strcmp(name, "ST2000") == 0))
		{
		    static int display_once = 0;
                    if (!display_once)
                        tr_error_handler(ERR_ADVISORY, EV_OBJLOAD, TR, "ERROR_1_STR",
					  0, __FILE__, __LINE__, "The method, TFCD20 "
                                                                "and/or ST2000, has been modified to Qterm\n");
		    display_once = 1;
		    name = "Qterm";
		}

                const BaseSymbol* mid = TR_FindSymbol(name);
                if (mid && (mid->GetType() == EV_MID_EXT_INTF))
                    ext_intf->InsertName(name);
		else
		{
		    char err[1024] = "";
                    if (mid)
                        sprintf(err, "  Name[%d] = %s is not %s, but of type, %s", i,
                                name, EV_NS(ev_GetTypeStr(EV_MID_EXT_INTF)),
                                EV_NS(ev_GetTypeStr(mid->GetType())));
		    else
                        sprintf(err, "  Name[%d] = %s not found", i, name);
                    error_msg.AddName(err);
		    success = FALSE;
		}
	    }
	}
    }
    else
    { // curi robot in object
        if (RobotName != NULL)
        { // something to load
            ext_intf->InsertRobot(RobotName);
            int num_options = NumSettings();
            for (int i = 0; i < num_options; i++)
            {
                const char* token = TokenList[i];
                const char* value = ValueList[i];
                if ((token != NULL) && (value != NULL))
                {
                    ext_intf->InsertOption(token, value);
                }
            }
        }
    }

    if (!success)
        tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, error_msg.GetOneBigString());
    
    if (set_active_ext_inf)
      EV_CURTP->SetActiveExtIntf(ext_intf);
    

    return TRUE;
}
    

void EVO_ExtIntf::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    EVResource KeyWord(EV_KEYWORD);
    
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
      return;

    /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));
    int size = name_list.LargestDefined() + 1;
    if (size > 0)
    { // save EIM
        for (int ii = 0; ii < size; ii++)
        {
            char* name = (char*)name_list[ii].dref();
	    if ((name != NULL) && (name[0] != '\0'))
                fprintf(obj_file_ptr, "%s%s[%d] = %s;\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_NAME)), ii, EV_NS(name));
	}
    }
    else
    { // save curi
        char* rname = (char*)robot_name.dref();
	if ((rname != NULL) && (rname[0] != '\0'))
            fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_ROBOT_EQUIP)), EV_NS(rname));
	int osize = value_list.LargestDefined() + 1;
        for (int ii = 0; ii < osize; ii++)
        {
            char* tname = (char*)token_list[ii].dref();
            char* vname = (char*)value_list[ii].dref();
            if ((tname != NULL) && (tname[0] != '\0') && (vname != NULL) && (vname[0] != '\0'))
		fprintf(obj_file_ptr, "%s%s[%d] = {%s = \"%s\"; %s = \"%s\";}\n", 
                        EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_SETTING)), ii,
                        EV_NS(MAKE_KEYWORD(EVA_FIELD)), EV_NS(tname),
                        EV_NS(MAKE_KEYWORD(EVA_VALUE)), EV_NS(vname));
	}	
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif