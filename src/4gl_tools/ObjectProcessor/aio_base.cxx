#include <stdio.h>
#include "include/symtab.hxx"
#include "include/object_load.hxx"
#ifdef LEGACY_ASCII
#include <aio.hxx>
// #include "include/object_load.hxx"

#include "SourceInfo.hxx"
#include <WhereStack.hxx>

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <algorithm>
#include "program_data/BaseObject.h"
#include "ObjectProcessorUtils.h"
#include <stdexcept>


BaseSymbol* EVA_Object::
    GetShmAddrLoad()
{
    BaseSymbol* rval = NULL;
    if (this != NULL)
    {
        if ((!GetParseErr()) && (operation_flag == TRUE))
        { /* if it had no parsing error, load */
            if (ShmAddr == NULL)
            {
                double      start, end;
                const char* obj_name = GetName();
                // ev_AIOLoadWhereStack frame1(__FILE__, __LINE__, EV_NS(obj_name), GetAsciiFile());
                if (Load() == FALSE)
                    EV_AIO_ERR_2("Unable to load object %s [%s]", EV_NS(obj_name), LineNo.Print().c_str());
    }
    return rval;
}

boolean EVA_Object::
    PostLoad()
{
    BaseSymbol* obj = GetShmAddr();
    if ((obj != NULL) && (GetTransCount() >= 0))
        obj->SetTransactionCount(GetTransCount());
    boolean status = boolean(obj != NULL);
    return status;
}


EVA_Object* EVA_ObjectRef::
    GetObjPtr(boolean echo_error)
{
    EVA_Object* rval = NULL;
    if (IsValid())
    {
        switch (RefType)
        {
        case ObjName:
        {
            rval = EVA_ObjectList::instance()->Find(Name.c_str());
	    /* modified to work with object library */
            if (rval == NULL)
            {
                EVA_Object* ParseAndLoad(const char* name, boolean the_parse);
                rval = ParseAndLoad(Name.c_str(), TRUE);
            }
            if (rval != NULL)
            {
	        /* mark the object if operating in object library mode and it is not just a reference*/
	        if (echo_error == TRUE)
                    rval->SetOperationFlag();
	        else
                    rval->SetOperationFlag(FALSE);
	    }
	    /* Note: only marked objects are valid in this parse tree */
            if ((rval != NULL) && (rval->GetOperationFlag() != TRUE))
	      rval = NULL;
            if (rval == NULL)
            {
                if (echo_error)
                    EV_AIO_ERR_1("No such object %s", Name.c_str());
	    }
	    }
	    break;
	case ObjPtr:
	    rval = Ptr;
	    break;
	}
    }
    else
    {
        if (echo_error)
            EV_AIO_ERR_0("Invalid object reference");
    }
    return rval;
}


BaseSymbol* EVA_ObjectRef::GetObjAndLoad(void)
{
    if (IsValid() == FALSE)
        return NULL;

    switch (RefType)
    {
    case ObjName:
    {
        BaseSymbol* obj  = TR_FindSymbol(GetObjName());
         ev_type     type = (obj ? obj->GetType() : EV_NOTHING);
        if (!obj || type != EV_TI_PATTERN && type != EV_UTEST && type != EV_CTEST || type == EV_TI_PATTERN && obj->IsCacheLoaded()) // TIPattern and is loading cache.
        {
            EVA_Object* ParseAndLoad(const char* the_name, boolean the_parse);
            ParseAndLoad(GetObjName(), FALSE);
        }
        return TR_FindSymbol(GetObjName());
      }

      case ObjPtr:  return Ptr->GetShmAddrLoad();
   } // switch

   return NULL;
} // EVA_ObjectRef::GetObjAndLoad */

BaseSymbol* EVA_ObjectRef::
GetForwardRef()
{
    BaseSymbol* symbol       = NULL;
    const char* eva_obj_name = (const char*)GetObjName();

    symbol = TR_FindSymbol(eva_obj_name);
    if (symbol == NULL)
        symbol = (BaseSymbol*)new (BASE_SHMINFO) EVO_NullSymbol(eva_obj_name, EV_NOTHING);

    return symbol;
} /* GetForwardRef */

/* ascii io SAVE stuff */

void BaseSymbol::
    SaveCommonFields(FILE* eva_file_ptr, int /*indent*/, FILE** obj_file_ptr, const char* /*force_path*/)
{
   *obj_file_ptr = eva_file_ptr;  // Dont Need to save any of the below stuff
} /* SaveCommonFields */
#endif

void BaseSymbol::
    Save(FILE* file, int indent)
{
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    if (!LStatus.IsStatusSet(EVO_SymStatus::Reserved) && !fromUNL)
    {
        if (file)
            SaveEvaComment(file);
    // ExternalRef is exception because it needs to go down the list

    boolean need_save = FALSE;
        int     start_pos = (file ? ftell(file) : 0);
        if (LStatus.IsStatusSet(EVO_SymStatus::NeedsSave) || (SyntaxString.dref() == NULL) || (GetType() == EV_EXTERNAL_REF))
        {
      need_save = TRUE;
      BaseStatusObj::Save(file, indent);
            ResetNeedsSave();
    }
        else if (file)
            fprintf(file, "%s%s", EV_NS(Indent(indent)), SyntaxString.dref());

        if (file && GetType() != EV_TI_PATTERN)
            ObjectProcess::instance()->SavingWhatIsWritten(file, need_save, start_pos,
                                                           ftell(file), this);
    }
}

// TODO: delete from symtab.hxx
#include "include/symtab.hxx"
void BaseSymbol::
    Save__vtl(FILE*, int)
{
}


void BaseSymbol::
    SaveCommonFields(FILE* eva_file_ptr, int /*indent*/, FILE** obj_file_ptr, const char* /*force_path*/)
{
    *obj_file_ptr = eva_file_ptr; // Dont Need to save any of the below stuff
} /* SaveCommonFields */
