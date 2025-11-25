/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: EVO_ExtIntf.cxx

	Created: Ivy Chow    Mar. 17, 1994

	Purpose: This file defines a BaseSymbol object EVO_ExtIntf.  This class
                 serves as a container of a user defined external interface
                 method names. When this object is loaded in with a test pro-
                 gram, this object will initialize the external interface
                 methods of this test program. This information will be sent
                 to Foreman process and is intialized there also.

 ***************************************************************************/

#include <EVO_ExtIntf.hxx>

EVO_ExtIntf :: EVO_ExtIntf() : BaseSymbol(EV_EXTINTF), name_list(BASE_SYMBOL_SHMINFO),
			       robot_name(), token_list(BASE_SYMBOL_SHMINFO), value_list(BASE_SYMBOL_SHMINFO),
			       intf_type(ExtIntf_NONE)
{
}

EVO_ExtIntf :: EVO_ExtIntf(const char* name) : BaseSymbol(EV_EXTINTF, name), name_list(BASE_SYMBOL_SHMINFO),
					      robot_name(), token_list(BASE_SYMBOL_SHMINFO), value_list(BASE_SYMBOL_SHMINFO),
					      intf_type(ExtIntf_NONE)  
{
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

EVO_ExtIntf :: ~EVO_ExtIntf()
{
    name_list.Zap();
    token_list.Zap();
    value_list.Zap();
    robot_name.free();
}

bool
EVO_ExtIntf :: 
InsertName(const char *name)
{
    bool result = false;
    if (name == NULL || name[0] == '\0') return false;
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() == ExtIntf_CURI) return false;
    int ii = name_list.LargestDefined() + 1;
    name_list[ii].strcpy(name, BASE_SYMBOL_SHMINFO);
    intf_type = ExtIntf_EIM;
    return true;
}

void
EVO_ExtIntf :: 
DeleteName(const char *name)
{
    if (name == NULL || name[0] == '\0') return;
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_EIM) return;
    int size = name_list.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++) 
    { 
        if (strcmp(name,(char *)(name_list[ii].GetString())) == 0) 
	{
	    name_list.Zap(ii);
	    name_list.Squeeze(ii);
	    break;
        }
    }
    int new_size = name_list.LargestDefined() + 1;
    if (new_size == 0) {
	// there are no EIMs left in the object so reset the type
	intf_type = ExtIntf_NONE;
    }
}

void 
EVO_ExtIntf::ClearExtIntf()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    name_list.Zap();
    token_list.Zap();
    value_list.Zap();
    robot_name.free();
    intf_type = ExtIntf_NONE;
}

Chrptr1dArray *
EVO_ExtIntf :: GetNameList ()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_EIM) return NULL;
    return &name_list;
}

const char *
EVO_ExtIntf :: GetRobot () const
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_CURI) return "";
    return robot_name.dref();
}

bool 
EVO_ExtIntf :: InsertRobot (const char *name)
{
    bool result = false;
    if (name == NULL || name[0] == '\0') return false;
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if ((GetIntfType() != ExtIntf_NONE) && (GetIntfType() != ExtIntf_CURI)) return false;  // only 1 robot per container. No EIMs
	robot_name.strcpy(name, BASE_SYMBOL_SHMINFO); // overwrite the existing robot if it exists.
    intf_type = ExtIntf_CURI;
    return true;
}

void
EVO_ExtIntf :: DeleteRobot ()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_CURI) return;
    robot_name.free();
    DeleteOptions();
    intf_type = ExtIntf_NONE;
}

int
EVO_ExtIntf :: NumOptions() const
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if(GetIntfType() != ExtIntf_CURI) return 0;
    int size = token_list.LargestDefined() + 1;
    return size;
}


bool
EVO_ExtIntf :: InsertOption (const char *token, const char *value)
{
    if (token == NULL || token[0] == '\0') return false;
    if (value == NULL || value[0] == '\0') return false;
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_CURI) return false;
    int ii = token_list.LargestDefined() + 1;
    token_list[ii].strcpy(token, BASE_SYMBOL_SHMINFO);
    value_list[ii].strcpy(value, BASE_SYMBOL_SHMINFO);
    return true;
}

void 
EVO_ExtIntf :: DeleteOption(int num)
{
    if (num < 0) return;
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_CURI) return;
    int size = token_list.LargestDefined() + 1;
    if (num > size) return;
    token_list.Zap(num);
    token_list.Squeeze(num);
    value_list.Zap(num);
    value_list.Squeeze(num);
}

void 
EVO_ExtIntf :: DeleteOptions()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_CURI) return;
 
    token_list.Zap();
    value_list.Zap();
    int size = token_list.LargestDefined() + 1;  // should be 0
}

bool 
EVO_ExtIntf :: GetOption(int num, char *&token, char *&value) const
{
    bool result = false;
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (GetIntfType() != ExtIntf_CURI) return false;
    
    if(num > token_list.LargestDefined()) return false;
    token = (char *)token_list[num].GetString();
    value = (char *)value_list[num].GetString();
    return true;

}
ev_ExtIntfType
EVO_ExtIntf :: GetIntfType() const
{
    return intf_type;
}

const char *
EVO_ExtIntf :: GetIntfTypeString () const
{
    switch (GetIntfType()) {
    case ExtIntf_NONE: return "ExtIntf_NONE";
	break;
    case ExtIntf_EIM: return "ExtIntf_EIM";
	break;
    case ExtIntf_CURI: return "ExtIntf_CURI";
	break;
    default:
	return "ExtIntf_NONE";
    }
}


void EVO_ExtIntf::DebugDump__vtl(FILE *file, unsigned int /*  indent  */, const char*)
const
{
    fprintf(file,"\tExternal Interface Type =%s(%d)\n", GetIntfTypeString(), GetIntfType());
    if (GetIntfType() == ExtIntf_EIM) {
	int size = name_list.LargestDefined() + 1;
	fprintf(file,"\tExternal Interface Methods list:\n");
	for (int ii = 0; ii < size; ii ++) 
	    fprintf(file,"\tName[%d]=%s\n",ii, EV_NS((char *)(name_list[ii].dref())));
    }
    else if (GetIntfType() == ExtIntf_CURI) {
	fprintf(file,"\tExternal Interface Robot: %s\n", GetRobot());
	int size = token_list.LargestDefined() + 1;
	for (int ii = 0; ii < size; ii ++) 
	    fprintf(file,"\tSetting[%d]: %s = %s\n",ii, EV_NS((char *)(token_list[ii].dref())), 
		    EV_NS((char *)(value_list[ii].dref())));
    }
}

