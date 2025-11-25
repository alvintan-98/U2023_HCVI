/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

        Module: obj_man_agents.cxx
 ***************************************************************************/

#include <obj_man_agents.hxx>
/*----------------------------------------
	external reference finder
----------------------------------------*/
/*
 *	return help string
 */
const char *ExternalFinderAgent::
Help()
{
    return AgentExternalHelp;
}

/*
 *	return title string
 */
const char *ExternalFinderAgent::
Title()
{
    return AgentExternalTitle;
}

/*
 *	return type of agent
 */
AgentType ExternalFinderAgent::
GetType ()
{
    return RelocateAgent;
}

/*
 *	if file or path field are set in the object, it is a external ref
 */
boolean ExternalFinderAgent::
MarkObject(BaseSymbol *Object)
{
    TR_DEBUG1 (EV_OBJLOAD, BIT_2, FALSE, "Enter ExternalFinderAgent::MarkObject(%s)", Object->Id());
    const char *file_ptr = Object -> GetAioFileName();
    const char *path_ptr = Object -> GetAioPathName();
    const char *cache_file_ptr = Object -> GetAioPathEvc();
    boolean rval = FALSE;
    if (((file_ptr != NULL) && (file_ptr[0] != '\0')) ||
        ((path_ptr != NULL) && (path_ptr[0] != '\0')) ||
        ((cache_file_ptr != NULL) && (cache_file_ptr[0] != '\0')) )
            rval = TRUE;
    TR_DEBUG1 (EV_OBJLOAD, BIT_2, FALSE, "Exit ExternalFinderAgent::MarkObject():%s", BooleanName (rval));
    return rval;
}

/*----------------------------------------
	object relocate agent
----------------------------------------*/
/*
 *	return name of the operation to be performed
 */
const char *PerformRelocate::
OperationName()
{
    return RelocateNameString;
}

/*
 *	return number of parameters for this operation
 */
int PerformRelocate::
NumberOfParm()
{
    return RelocateTitleNum;
}

/*
 *	return type of agent
 */
AgentType PerformRelocate::
GetType ()
{
    return RelocateAgent;
}

/*
 *	perform the operation
 */
void PerformRelocate::
DoIt(BaseSymbol *object, const char *new_ascii_path, const char *new_cache_path, const char  *)
{
    TR_DEBUG3 (EV_OBJLOAD, BIT_3, FALSE, "Enter PerformRelocate::DoIt(object=%s, new_ascii_path=%s ,new_cache_path=%s)",
               object->Id(), new_ascii_path, new_cache_path);
    if ((new_ascii_path != NULL) && (new_ascii_path[0] != '\0'))
        object -> PutAioPathName( new_ascii_path );
    if ((new_cache_path != NULL) && (new_cache_path[0] != '\0')) {
            object -> PutAioPathEvc(new_cache_path);
            /* notify the object itself, let it take care of other things. Possibly ancestors */
            const char *old_path = object -> GetAioPathEvc();
            EVO_ObjPathChangeData data(old_path, new_cache_path);
            object -> SetAncChange(object, EVO_Status::ChangedSubObj,&data);
    }
    TR_DEBUG0 (EV_OBJLOAD, BIT_3, FALSE, "Exit PerformRelocate::DoIt()");
}

/*
 *	return the title for specific parameter to the operation
 */
const char *PerformRelocate::
GetFieldTitle(int num)
{
    EV_ASSERT1 (((num >= 1) && (num <= RelocateTitleNum)), "In PerformRelocate::GetTitle, 1 expected. num=%d", num);
    const char *rval = NULL;
    switch (num) {
        case 1:		rval = RelocateFTitle1;
            break;
        case 2:		rval = RelocateFTitle2;
            break;
        default: 	rval = "";
            break;
     }
     return rval;
}
