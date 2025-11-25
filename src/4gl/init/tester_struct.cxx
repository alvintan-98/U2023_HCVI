/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: tester_struct.cxx

	Created: Don Organ

	Purpose: Member functions for tester_struct.

	History:
	    10-14-93  vas  Added TesterHWConfig structure
	    11-18-93  vas  Added DebugDump for UserConfigBds
	     7-31-97  MWS  Remove `#ifdef S_TPA #else' code.
                           Remove unneeded S_TPA #defines.

 ***************************************************************************/




#include <tester_struct.h>

//#include <cmrpc.hxx>

extern void ev_dump_bd_array (FILE *fout, unsigned int indent, const char *section, evC_board_id_array_t bd_array);

/*-------------------------------------------
	tester_struct::Init()
  -------------------------------------------*/
void tester_struct::
Init ()
{
    struct_size = sizeof (*this);
    strcpy (sccs_string, "@(#) 5/23/94 8.5 tester_struct.cxx LTX");

    tester_fault = FALSE;
dc_conf_key = 0;

    DynamicConfig.Init ();
    UserConfig.Init ();
    TesterHWConfig.Init ();
};                                     /* Init() */

/*-------------------------------------------
	tester_struct::InitCMFields()
  -------------------------------------------*/
//To remove ev_cm
//void tester_struct::
//InitCMFields(struct EV_CM_RESPONSE* /* cm_ptr */)
//{
  /*EV_ASSERT1(cm_ptr,"tester_struct::InitCMFields() Passed in NULL argument! (this=%08x)", this);
 UserConfig.test_head = cm_ptr -> head -1;
UserConfig.max_test_head = cm_ptr -> total_head; */
  //}; /* InitCMFields() */


  /* find a board by register name and instance in system (not instance per TPA)
     and return its status -- set head_num < 0 if non test head board. */

evC_board_status_t tester_struct::
GetUserBdStatus(reg_names reg, int32 head_num, int32 sys_instance)
{
    int index = 0;
    int32 instance_per_tpa = 0;
    boolean inst_found = FALSE;
    int tpa = 0;

    while ((!inst_found) && (index < MAX_BOARDS_PER_SYS)) {
        if ((UserConfigBds[index].reg == reg) && ((UserConfigBds[index].head == head_num) || (head_num < 0))) {
            if (UserConfigBds[index].instance == sys_instance) {
                inst_found = TRUE;
                break;
            }
            instance_per_tpa++;
        }
        index++;
    }

    if (index < MAX_BOARDS_PER_SYS)
	return(UserConfigBds[index].status);
    else
	return(UNKNOWN_STATUS);
}

evC_board_status_t tester_struct::
GetBdStatus(evC_board_types_t bd_type, int32 head_num, int32 sys_instance)
{
    int index = 0;
    int32 instance_per_tpa = 0;
    boolean inst_found = FALSE;
    int tpa = 0;

    while ((!inst_found) && (index < MAX_BOARDS_PER_SYS)) {
        if ((UserConfigBds[index].bd_type == bd_type) && ((UserConfigBds[index].head == head_num) || (head_num < 0))) {
            if (UserConfigBds[index].instance == sys_instance) {
                inst_found = TRUE;
                break;
            }
            instance_per_tpa++;
        }
        index++;
    }

    if (index < MAX_BOARDS_PER_SYS)
	return(UserConfigBds[index].status);
    else
	return(UNKNOWN_STATUS);
}


/*-------------------------------------------
	tester_struct::GetBdSerialNum()
  -------------------------------------------*/
int32 tester_struct::
GetBdSerialNum(reg_names reg, int32 head_num, int32 sys_instance)
{
    int index = 0;
    int32 instance_per_tpa = 0;
    boolean inst_found = FALSE;
    int tpa = 0;

    while ((!inst_found) && (index < MAX_BOARDS_PER_SYS)) {
        if ((UserConfigBds[index].reg == reg) && ((UserConfigBds[index].head == head_num) || (head_num < 0))) {
            if (UserConfigBds[index].instance == sys_instance) {
                inst_found = TRUE;
                break;
            }
            instance_per_tpa++;
        }
        index++;
    }

    if (index < MAX_BOARDS_PER_SYS)
	return(UserConfigBds[index].serial_num);
    else
	return(0);
}

int32 tester_struct::
GetBdSerialNo(evC_board_types_t bd_type, int32 head_num, int32 sys_instance)
{
    int index = 0;
    int32 instance_per_tpa = 0;
    boolean inst_found = FALSE;
    int tpa = 0;

    while ((!inst_found) && (index < MAX_BOARDS_PER_SYS)) {
        if ((UserConfigBds[index].bd_type == bd_type) && ((UserConfigBds[index].head == head_num) || (head_num < 0))) {
            if (UserConfigBds[index].instance == sys_instance) {
                inst_found = TRUE;
                break;
            }
            instance_per_tpa++;
        }
        index++;
    }

    if (index < MAX_BOARDS_PER_SYS)
	return(UserConfigBds[index].serial_num);
    else
	return(0);
}

/*-------------------------------------------
	tester_struct::DebugDump()
  -------------------------------------------*/
void
 tester_struct::
DebugDump (FILE * fout, unsigned int indent, const char *section)
const
{
    fprintf (fout, "%stester_struct::DebugDump. sizeof(tester_struct)=%zu, this=%0*tx\n", EV_NS(ev_Indent (indent)), sizeof (*this), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    if (ev_DumpEnable (fout, section, "misc", "Miscellaneous data fields")) {
        fprintf (fout, "%sstruct_size=%d\n", EV_NS(ev_Indent (indent+1)), struct_size);
        fprintf (fout, "%ssccs_string=%s\n", EV_NS(ev_Indent (indent+1)), EV_NS(sccs_string));
        fprintf(fout,"%sdc_conf_key=%d\n", EV_NS(ev_Indent(indent+1)), dc_conf_key );
        fprintf(fout,"%stester_fault=%s\n", EV_NS(ev_Indent(indent+1)), EV_NS(BooleanName(tester_fault) ));
    }

    if (ev_DumpEnable (fout, section, "dynam", "Dynamic Configuration")) DynamicConfig.DebugDump(fout,indent+2,section);
    if (ev_DumpEnable (fout, section, "user", "User Configuration")) UserConfig.DebugDump(fout,indent+2,section);
    if (ev_DumpEnable (fout, section, "bds", "User Configuration Boards")) ev_dump_bd_array(fout,indent+2,section,(evC_board_id_array_t)UserConfigBds);  /* Casting done for C++3.0    Neela */
    if (ev_DumpEnable (fout, section, "hdw", "Tester HW Configuration")) TesterHWConfig.DebugDump(fout,indent+2,section);

    fprintf (fout, "%sEnd of tester_struct::DebugDump\n", EV_NS(ev_Indent (indent)));
};				       /* tester_struct::DebugDump() */

//==============================================================================
