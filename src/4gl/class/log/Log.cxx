/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

    Module: Log.cxx - class to provide data organization, and
        communication from enVision TestMethods to enVision tools.

    Created: Don Organ, December 16, 1990

    Purpose: See comments in .hxx file.

    History:
        Prototype: DVO 12/16/90

  BIT_0 for method entry 
  BIT_1 for method exit 
  BIT_2 for failures
  BIT_3 - 31 for method interior details 

 ***************************************************************************/

#define BIG_RESIZE 100


#include <X11/Xlib.h>
#include <Log.hxx>
#include <TestProg.hxx>
#include <sstream>

using namespace std;
//#include "include/Profiler/ProfilerTimer.hxx"
extern signed int WindowID;

/*-------------------------------------------
        EVO_Log()
  -------------------------------------------*/
EVO_Log::
EVO_Log (const char *name, boolean the_multisite)
: BaseSymbol(name, EV_LOG),
TitleStr (),
ColumnTitles (BASE_SYMBOL_SHMINFO),
ColumnTitles2 (BASE_SYMBOL_SHMINFO),
BasicType (BASE_SYMBOL_SHMINFO, EVS_TYPE_NONE),
ColumnType (BASE_SYMBOL_SHMINFO),
Data (BASE_SYMBOL_SHMINFO),
DataMaxRowIndex (BASE_SYMBOL_SHMINFO, -1),
DataHints(BASE_SYMBOL_SHMINFO),
ColumnEnables(BASE_SYMBOL_SHMINFO),
my_multisite_log( the_multisite ),
my_site( 0 )
{
    TR_DEBUG1 (LOG,BIT_0,0,"ENTER EVO_Log::EVO_Log (char *name) = %s", name);
    Comm.SetNull();
    tool_type = EVS_TOOLTYPE_NONE;
    TR_DEBUG0 (LOG,BIT_1,0,"EXIT EVO_Log::EVO_Log (char *name)");
}                                       

/*-------------------------------------------
        EVO_Log()
  -------------------------------------------*/
EVO_Log::
EVO_Log ()
: BaseSymbol(EV_LOG),
TitleStr (),
ColumnTitles (BASE_SYMBOL_SHMINFO),
ColumnTitles2 (BASE_SYMBOL_SHMINFO),
BasicType (BASE_SYMBOL_SHMINFO, EVS_TYPE_NONE),
ColumnType (BASE_SYMBOL_SHMINFO),
Data (BASE_SYMBOL_SHMINFO),
DataMaxRowIndex (BASE_SYMBOL_SHMINFO, -1),
DataHints(BASE_SYMBOL_SHMINFO),
ColumnEnables(BASE_SYMBOL_SHMINFO),
my_multisite_log( FALSE ),
my_site( 0 )
{
    TR_DEBUG0 (LOG,BIT_0,0,"ENTER EVO_Log::EVO_Log ()");
    Comm.SetNull();
    tool_type = EVS_TOOLTYPE_NONE;
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EVO_Log::EVO_Log ()");
}        


/*-------------------------------------------
        EVO_Log()
  -------------------------------------------*/
EVO_Log::
~EVO_Log ()
{
    TR_DEBUG0 (LOG,BIT_0,0,"ENTER EVO_Log::~EVO_Log ()");

    if (!TitleStr.IsNull()) TitleStr.free();    //   DESTRUCT the TitleSt    

    int ii = 0;  //  DESTRUCT the ColumnTitles
    for (ii = 0; ii < ColumnTitles.GetSize(); ii++)
        if (!ColumnTitles[ii].IsNull()) ColumnTitles[ii].free();
    for (ii = 0; ii < ColumnTitles2.GetSize(); ii++)
        if (!ColumnTitles2[ii].IsNull()) ColumnTitles2[ii].free();

    for (int aa = 0; aa < ColumnType.GetSize(); aa++) //   DESTRUCT the ColumnType
    {
        if (!ColumnType[aa].IsNull())
        {
            ExprType *expr_ptr = ColumnType[aa].dref();
            if (expr_ptr != NULL)
            {
                delete expr_ptr;
                ColumnType[aa].SetNull();
            }
        }
    }

    for ( int yy = 0; yy < Data.GetSize(); yy++ )
    {
        for (int xx = 0; xx < Data[yy].GetSize(); xx++) //   DESTRUCT the Data
        {
            evs_basic_type type = evs_basic_type(BasicType[xx]);
            switch (type)
            {
            case EVS_TYPE_EXPR:
                {
                    FloatArray *fa_ptr = (FloatArray *) Data[yy][xx].dref();
                    if (fa_ptr != NULL)
                    {
                        delete fa_ptr;
                        Data[yy][xx].SetNull();
                    }
                }
                break;
            case EVS_TYPE_PIN:
            case EVS_TYPE_INT:
            case EVS_TYPE_RESULT:
            case EVS_TYPE_COLOR_INDEX:
                {
                    IntArray *ia_ptr = (IntArray *) Data[yy][xx].dref();
                    if (ia_ptr != NULL)
                    {
                        delete ia_ptr;
                        Data[yy][xx].SetNull();
                    }
                }
                break;
            case EVS_TYPE_UINT:
                {
                    Unsigned32Array *ia_ptr = (Unsigned32Array *) Data[yy][xx].dref();
                    if (ia_ptr != NULL)
                    {
                        delete ia_ptr;
                        Data[yy][xx].SetNull();
                    }
                }
                break;
            case EVS_TYPE_STRING:
                {
                    Chrptr1dArray *sa_ptr = (Chrptr1dArray *)Data[yy][xx].dref();
                    if (sa_ptr != NULL)
                    {
                        int asize = sa_ptr->GetSize();
                        for (int zz = 0; zz < asize; zz++)
                        {
//                             sm_chrptr* strptr = (*sa_ptr)[zz].dref();
//                             if (!strptr->IsNull()) strptr->free();
                            if (!(*sa_ptr)[zz].IsNull()) (*sa_ptr)[zz].free();
                        }
                        delete sa_ptr;
                        Data[yy][xx].SetNull();
                    }
                }
                break;
            case EVS_TYPE_COMPOSITE:
                {
                    EV_LogCompositeArray* sa_ptr = ( EV_LogCompositeArray* )Data[yy][xx].dref();
                    if (sa_ptr != NULL)
                    {
                        int asize = sa_ptr->GetSize();
                        for (int zz = 0; zz < asize; zz++)
                        {
                            EV_LogComposite *comp = GetLogComposite(xx,zz);
                            if (comp != NULL) delete comp;
                        }
                        delete sa_ptr;
                        Data[yy][xx].SetNull();
                    }
                }
                break;
            default: EV_ASSERT1 (0,"Can not destruct unknown data type: %d", type);
            }
        }
        Data[yy].Zap();
    }
    if (!Comm.IsNull()) //        Destruct the Comm object
    {
        EV_Comm *temp = Comm.dref();        
        delete temp;
        Comm.SetNull();
    }
    //////////////////////////////////////////////

    TR_DEBUG0 (LOG,BIT_1,0,"EXIT EVO_Log::~EVO_Log ()..............");
}  /* ~EVO_Log() */

/*-------------------------------------------
        SetTitle()
  -------------------------------------------*/
void EVO_Log::
SetTitle (const char *title_string)
{
    TR_DEBUG1 (LOG,BIT_0,0,"ENTER EVO_Log::SetTitle() title_string = %s",title_string);
    TitleStr.strcpy (title_string, BASE_SYMBOL_SHMINFO);
    TR_DEBUG0 (LOG,BIT_1,0,"EXIT EVO_Log::SetTitle()");
}                                       /* SetTitle() */

/*-------------------------------------------
        DefineColumn()
  -------------------------------------------*/
boolean EVO_Log::
DefineColumn (int column, const char *header, const char *header2, evs_basic_type type)
{
    boolean ret_val = TRUE;
    TR_DEBUG4 (LOG,BIT_0,0,
               "ENTER EVO_Log::DefineColumn (column = %d, header = %s, header2 = %s, type = %d)",
               column,header,header2,type);
    if ((this == NULL) || (column < 0))
    {
        TR_DEBUG2 (LOG,BIT_2,0,
                   "EVO_Log::DefineColumn (int, char *, char *, evs_basic_type ) this = 0x%X, column = %d *** aborting ***",
                   this, column );
        ret_val = FALSE;
    }
    else
    {
        if (BasicType[column] != EVS_TYPE_NONE)
        {
            TR_DEBUG1 (LOG,BIT_2,0,
                       "EVO_Log::DefineColumn (int, char *, char *, evs_basic_type ) BasicType[%d] != EVS_TYPE_NONE *** aborting ***",
                       column );
            ret_val = FALSE;
        }
        else
        {
            BasicType[column] = type;
            if (header != NULL)  ColumnTitles[column].strcpy (header, BASE_SYMBOL_SHMINFO);
            if (header2 != NULL) ColumnTitles2[column].strcpy (header2, BASE_SYMBOL_SHMINFO);
            if ( type == EVS_TYPE_EXPR ) // Added to fix bug where EVS_TYPE_EXPR doesnt act right 2-9-95 VG
            {
                ExprType *ptr = new(BASE_SYMBOL_SHMINFO) ExprType(EXPR_REAL);
                ColumnType[column] = *ptr;
                TR_DEBUG2 (LOG,BIT_3,0,
                           "EVO_Log::DefineColumn (int, char *, char *, evs_basic_type ) type = %d, exprt = %s SUCCEEDS", type, ptr->PrintType() );
            }
        }
    }
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::DefineColumn(int column, char *header, char * header2, evs_basic_type type): ret_val = %d",ret_val);
    return ret_val;
}    /* DefineColumn() */

/*-------------------------------------------
        SetValue()
  -------------------------------------------*/
boolean EVO_Log::
SetValue (int column, int row, double value, ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::SetValue double", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;

    boolean ret_val = TRUE;
    TR_DEBUG3 (LOG,BIT_0,0,
               "ENTER EVO_Log::SetValue (column = %d, row = %d, value = %lf )",
               column, row, value );
    if ((this == NULL) || (column < 0) || (row < 0))
    {
        TR_DEBUG3 (LOG,BIT_2,0,
                   "EVO_Log::SetValue (int, int, double ) this = 0x%X, column = %d, row = %d *** aborting ***",
                   this, column, row );
        ret_val = FALSE;
    }
    else
    {
        if ( GetBasicType (column) != EVS_TYPE_EXPR ) /* Verify that the column is the proper type. */
        {
            TR_DEBUG1 (LOG,BIT_2,0,
                       "EVO_Log::SetValue (int, int, double ) BasicType[%d] != EVS_TYPE_NONE *** aborting ***",
                       column );
            ret_val = FALSE;
        }
        else
        {
            ExprType *etype = GetExprType ( column );   // fails here ..... 
            if ( etype == NULL)
            {
                TR_DEBUG1 (LOG,BIT_2,0,
                           "EVO_Log::SetValue (int, int, double ) GetExprType[%d] is NULL *** aborting ***",
                           column );
                ret_val = FALSE;
            }
            else
            {
                // LTXun02633 - instead of restricting to only EXPR_REAL,
                // ask the ExprType if it has float data.
                if (!etype->HasFloatData())
                {
                    TR_DEBUG0 (LOG,BIT_2,0,
                               "EVO_Log::SetValue ( int, int, double ) etype does not have float data *** aborting ***" );
                    ret_val = FALSE;
                }
                else  /* Consider that Data element as a pointer to a FloatArray. */
                {
                    FloatArray *fa_ptr = (FloatArray *) Data[a_site][column].dref ();
                    if (fa_ptr == NULL)   /* If it doesn't yet exist, then create it */
                    {
                        fa_ptr = new(BASE_SYMBOL_SHMINFO) FloatArray( BASE_SYMBOL_SHMINFO, TR_NO_FLOAT, BIG_RESIZE, row+1 );
                        Data[a_site][column] = *fa_ptr;
                    }
                    (*fa_ptr)[row] = value; // Moved here to fix buf where only 1 expr goes in. 2-9-95 VG
                    CalcMaxRowIndex(column, a_site, row, (value == fa_ptr->GetDefault()));
                }
            }
        }
    }
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::SetValue(int column, int row, double value): ret_val = %d", ret_val);
    return ret_val;
}                                       /* SetValue() */

/*-------------------------------------------
        SetValue()
  -------------------------------------------*/
boolean EVO_Log::
SetValue (int column, int row, int value, ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::SetValue int", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;

    TR_DEBUG3 (LOG,BIT_0,0,
               "ENTER EVO_Log::SetValue (column = %d, row = %d, value = %d )",
               column, row, value);
    if ((this == NULL) || (column < 0) || (row < 0))
    {
        TR_DEBUG3 (LOG,BIT_2,0,
                   "EVO_Log::SetValue (int, int, int ) this = 0x%X, column = %d, row = %d *** aborting ***",
                   this, column, row );
        return FALSE;
    }

    switch (GetBasicType(column))       /* Verify that the column is the proper type. */
    {
    case EVS_TYPE_EXPR:
        {
            TR_DEBUG0 (LOG,BIT_1,0,"SetValue (int, int, int ) Type: EVS_TYPE_EXPR");
            boolean ret_val = SetValue (column, row, (double) value, the_site);
            TR_DEBUG1 (LOG,BIT_1,0,
                       "EXIT EVO_Log::SetValue (int, int, int ) ret_val = %d", ret_val);
            return ret_val;
        }
    case EVS_TYPE_PIN:
    case EVS_TYPE_INT:
    case EVS_TYPE_COLOR_INDEX:
    case EVS_TYPE_RESULT:
        {            /* Consider that Data element as a pointer to a IntArray. */
            TR_DEBUG0 (LOG,BIT_3,0,"SetValue (int, int, int ) Type: EVS_TYPE_INT or other int types"); 
            IntArray *ia_ptr = (IntArray *) Data[a_site][column].dref ();
            TR_DEBUG1 (LOG,BIT_3,0, "SetValue (int, int, int ) ia_ptr = %x",ia_ptr);
            if (ia_ptr == NULL)    /* If it doesn't yet exist, then create it */
            {
                ia_ptr = new(BASE_SYMBOL_SHMINFO) IntArray(BASE_SYMBOL_SHMINFO, -1, BIG_RESIZE, row+1 );
                Data[a_site][column] = *ia_ptr;
            }
            (*ia_ptr)[row] = value;
            CalcMaxRowIndex(column, a_site, row, (value == ia_ptr->GetDefault()));
            TR_DEBUG0 (LOG,BIT_1,0, "EXIT EVO_Log::SetValue (int, int, int) RETURN TRUE");
            return TRUE;
        }

    case EVS_TYPE_UINT:
        {            /* Consider that Data element as a pointer to a IntArray. */
            TR_DEBUG0 (LOG,BIT_3,0,"SetValue (int, int, int ) Type: EVS_TYPE_INT or other int types"); 
            Unsigned32Array *ia_ptr = (Unsigned32Array *) Data[a_site][column].dref ();
            TR_DEBUG1 (LOG,BIT_3,0, "SetValue (int, int, int ) ia_ptr = %x",ia_ptr);
            if (ia_ptr == NULL)    /* If it doesn't yet exist, then create it */
            {
                ia_ptr = new(BASE_SYMBOL_SHMINFO) Unsigned32Array(BASE_SYMBOL_SHMINFO, 0xFFFFFFFF, BIG_RESIZE, row+1 );
                Data[a_site][column] = *ia_ptr;
            }
            (*ia_ptr)[row] = value;
            CalcMaxRowIndex(column, a_site, row, (value == ia_ptr->GetDefault()));
            TR_DEBUG0 (LOG,BIT_1,0, "EXIT EVO_Log::SetValue (int, int, int) RETURN TRUE");
            return TRUE;
        }

    default :
        TR_DEBUG0 (LOG,BIT_1,0,  "EXIT EVO_Log::SetValue (int, int, int)  default case, RETURN FALSE");
        return FALSE;
    }
}                                       /* SetValue() */



/*-------------------------------------------
        SetValue()
  -------------------------------------------*/
boolean EVO_Log::
SetValue (int column, int row, const char *str, ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::SetValue const char *", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;

    TR_DEBUG3 (LOG,BIT_0,0,
               "ENTER EVO_Log::SetValue (column = %d, row = %d, str = %s)",
               column, row, str );
    if ((this == NULL) || (column < 0) || (row < 0))
    {
        TR_DEBUG3 (LOG,BIT_2,0,
                   "EVO_Log::SetValue (int, int, const char* ) this = 0x%X, column = %d, row = %d *** aborting ***",
                   this, column, row );
        return FALSE;
    }

    if (GetBasicType (column) != EVS_TYPE_STRING)  /* Verify that the column is the proper type. */
    {
        TR_DEBUG0 (LOG,BIT_2,0,
                   "EVO_Log::SetValue (int, int, const char* ) GetBasicType (column) != EVS_TYPE_STRING *** aborting ***" );
        return FALSE;
    }
    /* Consider that Data element as a pointer to a Chrptr1dArray (each of its elements is a
       sm_chrptr). */
    Chrptr1dArray *sa_ptr = (Chrptr1dArray *) Data[a_site][column].dref ();
    if (sa_ptr == NULL)   /* If it doesn't yet exist, then create it */
    {
        sa_ptr = new(BASE_SYMBOL_SHMINFO) Chrptr1dArray(BASE_SYMBOL_SHMINFO, BIG_RESIZE,row+1);
        Data[a_site][column] = *sa_ptr;
    }
    (*sa_ptr)[row].strcpy (str, BASE_SYMBOL_SHMINFO);
    CalcMaxRowIndex(column, a_site, row, (strlen (str) == 0));

    TR_DEBUG0 (LOG,BIT_1,0,
               "EXIT EVO_Log::SetValue (int, int, const char *) RETURN TRUE");
    return TRUE;
};                                       /* SetValue() */


/*-------------------------------------------
        GetLogComposite
  -------------------------------------------*/
EV_LogComposite *EVO_Log::
GetLogComposite (int column, int row, ev_SiteNumber the_site )
{
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;

    EV_LogComposite *ret_val = NULL;
    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::GetLogComposite (column = %d, row = %d) ", column,row);
    if ((this == NULL) || (column < 0) || (row < 0))
    {
        TR_DEBUG3 (LOG,BIT_2,0,
                   "EVO_Log::GetLogComposite ( int, int ) this = 0x%X, column = %d, row = %d *** aborting ***",
                   this, column, row );
        ret_val = NULL;
    }
    else
    {
        if (GetBasicType (column) != EVS_TYPE_COMPOSITE)  /* Verify that the column is the proper type. */
        {
            TR_DEBUG0 (LOG,BIT_2,0,
                       "EVO_Log::GetLogComposite ( int, int ) GetBasicType (column) != EVS_TYPE_COMPOSITE *** aborting ***" );
            ret_val = NULL;
        }
        else
        {
            /* Consider that Data element is a pointer to a ShmptrArray.   */
            /* (Where each element is a shmptr to a EV_LogComposite object) */
            EV_LogCompositeArray *sa_ptr = (EV_LogCompositeArray *) Data[a_site][column].dref ();
            if (sa_ptr == NULL)   /* If it doesn't yet exist, then bail  */
            {
                TR_DEBUG0 (LOG,BIT_2,0,
                           "EVO_Log::GetLogComposite ( int, int ) sa_ptr == NULL *** aborting ***" );
                ret_val = NULL;
            }
            EV_ASSERT0 ( sa_ptr != NULL, "EVO_Log::GetLogComposite() data element column missing.");
            EV_LogComposite *comp = ((*sa_ptr)[row]).dref();/* get the pointer to the EV_LogComposite */
            if (comp != NULL) /* It's there so return pointer to it */
            {
                ret_val = comp;
                TR_DEBUG1 (LOG,BIT_4,0,"GetLogComposite ( int, int ) comp = %s",comp->to_cmd_line());
            }
            else /* NOT THERE, so return NULL */
            {
                ret_val = NULL;
            }
        }
    }
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::GetLogComposite(int column, int row): ret_val = %x",ret_val);
    return ret_val;
}

/*-------------------------------------------
        Zap()
  -------------------------------------------*/
void EVO_Log::
Zap (int column)
{
    TR_DEBUG1 (LOG,BIT_0,0,  "ENTER EVO_Log::Zap (column = %d )",  column);
    if ((this == NULL) || (column < 0))
    {
        TR_DEBUG1 (LOG,BIT_2,0,"EXIT EVO_Log::Zap (int column = %d) *** aborting ***", column);
        return;
    }
    switch (BasicType[column])
    {
    case EVS_TYPE_NONE:  break;
    case EVS_TYPE_EXPR:
        {
            for ( int a_site = 0; a_site <= GetMaxSiteIndex(); a_site++ )
            {
                FloatArray *fa_ptr = (FloatArray *) Data[a_site][column].dref ();
                TR_DEBUG1 (LOG,BIT_0,0, "ZAP EVS_TYPE_EXPR: fa_ptr = %x",fa_ptr);
                delete fa_ptr;
                Data[a_site][column].SetNull();
            }
            delete (ColumnType[column].dref());
            ColumnType[column].SetNull();
        }
        break;
    case EVS_TYPE_PIN:
    case EVS_TYPE_INT:
    case EVS_TYPE_COLOR_INDEX:
    case EVS_TYPE_RESULT:
        {
            for ( int a_site = 0; a_site <= GetMaxSiteIndex(); a_site++ )
            {
                IntArray *ia_ptr = (IntArray *) Data[a_site][column].dref ();
                TR_DEBUG1 (LOG,BIT_5,0, "ZAP EVS_TYPE_INT types:ia_ptr = %x",ia_ptr);
                delete ia_ptr;
                Data[a_site][column].SetNull();
            }
        }
        break;
    case EVS_TYPE_UINT:
        {
            for ( int a_site = 0; a_site <= GetMaxSiteIndex(); a_site++ )
            {
                Unsigned32Array *ia_ptr = (Unsigned32Array *) Data[a_site][column].dref ();
                TR_DEBUG1 (LOG,BIT_5,0, "ZAP EVS_TYPE_INT types:ia_ptr = %x",ia_ptr);
                delete ia_ptr;
                Data[a_site][column].SetNull();
            }
        }
        break;
    case EVS_TYPE_STRING:
        {
            for ( int a_site = 0; a_site <= GetMaxSiteIndex(); a_site++ )
            {
                Chrptr1dArray *sa_ptr = (Chrptr1dArray *) Data[a_site][column].dref ();
                TR_DEBUG1 (LOG,BIT_5,0, "ZAP EVS_TYPE_STRING: sa_ptr = %x",sa_ptr);
                if (sa_ptr != NULL)
                {
                    for (int ii = 0; ii < sa_ptr->GetSize(); ii++)
                        if (sa_ptr -> operator[] (ii).dref () != NULL)
                            sa_ptr -> operator[] (ii).free ();
                    delete sa_ptr;
                    Data[a_site][column].SetNull();
                }
            }
        }
        break;
    case EVS_TYPE_COMPOSITE:
        {
            for ( int a_site = 0; a_site <= GetMaxSiteIndex(); a_site++ )
            {
                EV_LogCompositeArray *sa_ptr = (EV_LogCompositeArray *) Data[a_site][column].dref ();
                TR_DEBUG1 (LOG,BIT_5,0, "ZAP EVS_TYPE_COMPOSITE: sa_ptr = %x",sa_ptr);
                if (sa_ptr != NULL)
                {
                    for (int ii = 0; ii < sa_ptr->GetSize(); ii++)
                    {
                        EV_LogComposite *comp = ((*sa_ptr)[ii]).dref();
                        if (comp != NULL)delete comp;
                    }
                    delete sa_ptr;
                    Data[a_site][column].SetNull();
                }
            }
            delete (ColumnType[column].dref());
            ColumnType[column].SetNull();
        }
        break;
    default:
        tr_error_handler( ERR_EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR",
                          0,__FILE__,__LINE__, "Illegal BasicType");
        break;
    }                                       /* switch */

    ColumnTitles[column].free();
    ColumnTitles2[column].free();

    BasicType[column] = EVS_TYPE_NONE;
    for ( int a_site = 0; a_site <= GetMaxSiteIndex(); a_site++ )
        DataMaxRowIndex[a_site][column] = 0;

    TR_DEBUG0 (LOG,BIT_1,0, "EXIT EVO_Log::Zap (int column)");
}                                       /* Zap() */

/*-------------------------------------------
        GetTitle()
  -------------------------------------------*/
const char *EVO_Log::
GetTitle ()
{
    TR_DEBUG0 (LOG,BIT_0,0,"ENTER EVO_Log::GetTitle()");
    TR_DEBUG1 (LOG,BIT_1,0, "EXIT EVO_Log::GetTitle() return = %s",(char *)TitleStr);
    return TitleStr.GetString();
}                                       /* GetTitle() */

int EVO_Log::GetMaxSiteIndex( void )
{
    if ( isMultisiteLog() ) return Data.LargestDefined();
    return -1;
}

/*-------------------------------------------
        GetMaxColumnIndex()
  -------------------------------------------*/
int EVO_Log::
GetMaxColumnIndex ()
{
    TR_DEBUG0 (LOG,BIT_0,0, "ENTER EVO_Log::GetMaxColumnIndex()");
    TR_DEBUG1 (LOG,BIT_1,0,
                "EXIT EVO_Log::GetMaxColumnIndex() return = %d",BasicType.LargestDefined());
    return BasicType.LargestDefined ();
}                                       /* GetMaxColumnIndex() */

/*-------------------------------------------
        ColumnTitle()
  -------------------------------------------*/
const char *EVO_Log::
ColumnTitle (int column)
{
    TR_DEBUG1 (LOG,BIT_0,0,"ENTER EVO_Log::ColumnTitle(column = %d)",column);
    if ((this == NULL) || (column < 0))
    {
        TR_DEBUG1 (LOG,BIT_2,0,"EXIT EVO_Log::ColumnTitle() return = %s","");
        return "";
    }
    else
    {
        TR_DEBUG1 (LOG,BIT_1,0,
                   "EXIT EVO_Log::ColumnTitle() return = %s",(char *)ColumnTitles[column]);
        return ColumnTitles[column].GetString();
    }
}                                       /* ColumnTitle() */

/*-------------------------------------------
        ColumnTitle2()
  -------------------------------------------*/
const char *EVO_Log::
ColumnTitle2 (int column)
{
    TR_DEBUG1 (LOG,BIT_0,0,"ENTER EVO_Log::ColumnTitle2(column = %d)",column);
    if ((this == NULL) || (column < 0))
    {
        TR_DEBUG1 (LOG,BIT_2,0,"EXIT EVO_Log::ColumnTitle2() return = %s","");
        return "";
    }
    else
    {
        TR_DEBUG1 (LOG,BIT_1,0,
                   "EXIT EVO_Log::ColumnTitle2() return = %s",(char *)ColumnTitles2[column]);
        return ColumnTitles2[column].GetString();
    }
}                                     /* ColumnTitle2() */

/*-------------------------------------------
        GetBasicType()
  -------------------------------------------*/
evs_basic_type EVO_Log::
GetBasicType (int column)
{
    evs_basic_type temp;
    TR_DEBUG1 (LOG,BIT_0,0, "ENTER EVO_Log::GetBasicType(column = %d)",column);
    if ((this == NULL) || (column < 0))
    {
        temp = EVS_TYPE_NONE;
    }
    else
        temp =  evs_basic_type(BasicType[column]);
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::GetBasicType(int column) return = %d",temp);
    return temp;
}                                       /* GetBasicType() */

/*-------------------------------------------
        GetExprType()
  -------------------------------------------*/
ExprType *EVO_Log::
GetExprType (int column)
{
    ExprType *etype = NULL;
    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::GetExprType (column = %d ), basic type = %d", column, BasicType[column] );
    if ((this == NULL) || (column < 0) )
    {
        TR_DEBUG0 (LOG,BIT_1,0, "EXIT EVO_Log::GetExprType (int) col < 0 or this = NULL  *** aborting ***" );
        etype = NULL;
    }
    else
    {
        if ((BasicType[column] == EVS_TYPE_EXPR) || (BasicType[column] == EVS_TYPE_COMPOSITE))
            etype = ColumnType[column].dref ();
        else
        {
            TR_DEBUG0 (LOG,BIT_1,0, "EXIT EVO_Log::GetExprType(int) BasicType[column] != EVS_TYPE_EXPR or EVS_TYPE_COMPOSITE,  *** aborting ***" );
        }
    }
    if ( etype )
        TR_DEBUG1 (LOG,BIT_1,0,  "EXIT EVO_Log::GetExprType (int column): Return = %s",etype->PrintType() );
    else  TR_DEBUG0 (LOG,BIT_1,0,  "EXIT EVO_Log::GetExprType (int column): Return = NULL");
    return etype;
}                                       /* GetExprType() */

/*-------------------------------------------
        GetMaxRowIndex()
  -------------------------------------------*/
int EVO_Log::
GetMaxRowIndex (int column, ev_SiteNumber the_site )
{
//    ProfilerTimer a("EVO_Log::GetMaxRowIndex", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() )
        a_site = (( the_site == ev_NoSite )) ? ev_AllSites : the_site;

    if (( this == NULL ) || ( column < 0 )) return -1;

    if (a_site == ev_AllSites)
    {
        int max_row = -1;
        for ( int site = 0; site <= GetMaxSiteIndex(); site++ )
            max_row = std::max( max_row,  DataMaxRowIndex[site][column]);
        return max_row;
    }
    else
        return DataMaxRowIndex[a_site][column];
}                                       /* GetMaxRowIndex() */

/*-------------------------------------------
        SearchMaxRowIndex()
  -------------------------------------------*/
void EVO_Log::
CalcMaxRowIndex (int column, ev_SiteNumber a_site, int row, bool init_value )
{
    // if we initialize the last element of the array, then we have shortened the array
    // search backwards to find the last non-default member of the array. This is needed
    // to preserve the old behavior of GetMaxRowIndex.
    if (init_value)
    {
        if ((row == DataMaxRowIndex[a_site][column]) && init_value)
            DataMaxRowIndex[a_site][column] = GetMaxRowIndexHelper( column, a_site );
    }
    else // not init_value, real data
        DataMaxRowIndex[a_site][column] = std::max (DataMaxRowIndex[a_site][column], row);
}                                       /* GetMaxRowIndex() */

int EVO_Log::
GetMaxRowIndexHelper (int column, ev_SiteNumber the_site )
{
//    ProfilerTimer a("EVO_Log::GetMaxRowIndexHelper", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = the_site;
    //int temp = 0;
    if ((this == NULL) || (column < 0))
        return -1;
    switch (BasicType[column])
    {
    case EVS_TYPE_NONE:
        TR_DEBUG0 (LOG,BIT_7,0, "EXIT EVO_Log::GetMaxRowIndex(int column) return = -1");
        return -1;
    case EVS_TYPE_EXPR:
        {
            FloatArray *fa_ptr = (FloatArray *) Data[a_site][column].dref ();
            return(fa_ptr) ? fa_ptr -> LargestDefined () : -1;
        }
    case EVS_TYPE_PIN:
    case EVS_TYPE_COLOR_INDEX:
    case EVS_TYPE_RESULT:
    case EVS_TYPE_INT:
        {
            IntArray *ia_ptr = (IntArray *) Data[a_site][column].dref ();
            return(ia_ptr) ? ia_ptr -> LargestDefined () : -1;
        }
    case EVS_TYPE_UINT:
        {
            Unsigned32Array *ia_ptr = (Unsigned32Array *) Data[a_site][column].dref ();
            return(ia_ptr) ? ia_ptr -> LargestDefined () : -1;
        }
    case EVS_TYPE_COMPOSITE:
        {
            EV_LogCompositeArray *ia_ptr = (EV_LogCompositeArray *) Data[a_site][column].dref ();
            return(ia_ptr) ? ia_ptr -> LargestDefined () : -1;
        }
    case EVS_TYPE_STRING:
        {
            Chrptr1dArray *sa_ptr = (Chrptr1dArray *) Data[a_site][column].dref ();
            if ( sa_ptr )
            {
                /*temp =*/ sa_ptr->LargestDefined();
                for (int ii = sa_ptr->LargestDefined(); ii >= 0; ii--)
                {
                    const char* str = (*sa_ptr)[ii].dref();
                    if ((str != NULL) && (strlen (str) > 0))
                        return ii;
                }
            }
            return -1;
        }
    default:
        { 
            ostringstream err;
            err << "GetMaxRowIndexHelper Illegal BasicType: site=" << the_site << " column=" << column << " type=" << BasicType[column];
            tr_error_handler( ERR_EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR",
                              0,__FILE__,__LINE__, err.str().c_str());
        }
    }                                       /* switch */
    TR_DEBUG0 (LOG,BIT_7,0,
               "EXIT EVO_Log::GetMaxRowIndex(int column) return = -1");
    return -1;
}                                       /* GetMaxRowIndexHelper() */

/*-------------------------------------------
        GetValue()
  -------------------------------------------*/
const char *EVO_Log::
GetValue (int column, int row,/* enum ev_ExprDisplayMode the_mode,*/
          ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::GetValue const char *", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;

#define WRAP_DEPTH 8                       /* How many calls to this routine, before a previous output
                                          is overwritten. Must be a power of 2. */
    static char buffer[WRAP_DEPTH][50];
    int static buffer_index = 0;

    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::GetValue(column = %d, row = %d)",column,row);
    if ((this == NULL) || (column < 0) || (row < 0))
    {
        TR_DEBUG1 (LOG,BIT_2,0,
                   "EXIT EVO_Log::GetValue(int column, int row) return = %s","");
        return "";
    }
    buffer_index = (buffer_index + 1) & (WRAP_DEPTH - 1);
    switch (BasicType[column])
    {
    case EVS_TYPE_NONE:
        TR_DEBUG1 (LOG,BIT_1,0,  "EXIT EVO_Log::GetValue(int column, int row) return = %s","");
        return "";
    case EVS_TYPE_EXPR:
        {
            Expr local_expr;               /* Used to do the formatting. */
            double value = GetFloatValue (column, row,a_site);
            ExprType *etype = GetExprType (column);
            if (etype == NULL)  local_expr.FixType (EXPR_REAL);
            else local_expr.FixType (*etype);

            // D. Snitily, LTXun02633 - add code to call value conversion function
            // before jamming. This assumes that this log object is only created from
            // test methods which are passed argument values in their external format.
            // But jam requires assumes values are in their internal format. For
            // instance, dBVs are converted and stored internally as volts in order to
            // make them more easily combinable with volts. But if specified as a test
            // method argument, the test method receives the value converted back into
            // dBV - and the test method would pass that dBV as the log value.
            double convVal = value;
            if (etype)
                convVal = etype->ConvertMethodValueToInternal(value);
            local_expr.Jam (convVal);

            strcpy (buffer[buffer_index], local_expr.GetValue (NATURAL_FORMAT,6)); // 6 significant digits
            TR_DEBUG1 (LOG,BIT_1,0,
                       "EXIT EVO_Log::GetValue(int column, int row) return = %s",buffer[buffer_index]);
            return buffer[buffer_index];
        }
    case EVS_TYPE_PIN:                       /* HELP - should do a lookup here on PinName */
    case EVS_TYPE_INT:
    case EVS_TYPE_COLOR_INDEX:
    case EVS_TYPE_RESULT:
        {
            int value = GetIntValue (column, row,a_site);
            sprintf (buffer[buffer_index], "%d", value);
            TR_DEBUG1 (LOG,BIT_1,0,
                       "EXIT EVO_Log::GetValue(int column, int row) return = %s",buffer[buffer_index]);
            return buffer[buffer_index];
        }
    case EVS_TYPE_UINT:
        {
            unsigned value = GetUIntValue( column, row, a_site );
            sprintf( buffer[buffer_index], "%u", value );
            return buffer[buffer_index];
        }
    case EVS_TYPE_STRING:
        TR_DEBUG1 (LOG,BIT_1,0,
                   "EXIT EVO_Log::GetValue(int column, int row) return = %s",GetString (column, row,a_site));
        return GetString (column, row,a_site);
    case EVS_TYPE_COMPOSITE:
        {
            EV_LogComposite *comp = GetLogComposite(column,row);
            TR_DEBUG1 (LOG,BIT_1,0,
                       "EXIT EVO_Log::GetValue(int column, int row) return = %s",comp->GetCompositeMeasValue());
            return comp->GetCompositeMeasValue();
        }
    default:
        tr_error_handler( ERR_EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR",
                          0,__FILE__,__LINE__, "Illegal BasicType");
    }  /* switch */
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::GetValue(int column, int row) return = %s","");
    return "";
}                                       /* GetValue() */

/*-------------------------------------------
                        GetIntValue()
 -------------------------------------------*/
int EVO_Log::
GetIntValue (int column, int row, ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::GetIntValue", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;

    int temp = -1;
    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::GetIntValue(column = %d, row = %d)", column, row );
    if ((this != NULL) && (column >= 0) && (row >= 0))
    {
        switch (GetBasicType (column))   /* Verify that the column is the proper type. */
        {
        case EVS_TYPE_PIN:
        case EVS_TYPE_INT:
        case EVS_TYPE_COLOR_INDEX:
        case EVS_TYPE_RESULT:
            {
                IntArray *ia_ptr = (IntArray *) Data[a_site][column].dref ();   /* Consider that Data element as a pointer to a IntArray. */
                TR_DEBUG1 (LOG,BIT_6,0,  "ia_ptr = %x",ia_ptr);
                if (ia_ptr != NULL)  temp = (*ia_ptr)[row];
            }
            break;
        case EVS_TYPE_UINT:
            {
                Unsigned32Array *ia_ptr = (Unsigned32Array *) Data[a_site][column].dref ();   /* Consider that Data element as a pointer to a IntArray. */
                TR_DEBUG1 (LOG,BIT_6,0,  "ia_ptr = %x",ia_ptr);
                if (ia_ptr != NULL)  temp = (*ia_ptr)[row];
            }
            break;
        case EVS_TYPE_COMPOSITE:
            {
                EV_LogComposite *comp = GetLogComposite(column,row);
                if (comp->GetCompositeDataType() == EVS_TYPE_INT)
                    temp = comp->GetCompositeIntMeasValue();
            }
            break;
        case EVS_TYPE_EXPR:
            {
                double val = GetFloatValue (column, row, the_site);
                if (val != TR_NO_FLOAT)
                    temp = (int) val;
            }
            break;
        }
    }
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::GetIntValue(int column, int row) return = %d", temp);
    return temp;
}                                       /* GetIntValue() */

unsigned EVO_Log::
GetUIntValue (int column, int row, ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::GetUIntValue", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;

    unsigned temp = TR_NO_INT;
    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::GetUIntValue(column = %d, row = %d)", column, row );
    if ((this != NULL) && (column >= 0) && (row >= 0))
    {
        if ( GetBasicType( column ) == EVS_TYPE_UINT )
        {
            Unsigned32Array *ia_ptr = (Unsigned32Array *) Data[a_site][column].dref ();   /* Consider that Data element as a pointer to a IntArray. */
            if (ia_ptr != NULL)  temp = (*ia_ptr)[row];
        }
    }
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::GetUIntValue(int column, int row) return = %d", temp);
    return temp;
}                                       /* GetIntValue() */

/*-------------------------------------------
                                GetFloatValue()
-------------------------------------------*/
double EVO_Log::
GetFloatValue (int column, int row, ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::GetFloatValue", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;
    double temp = TR_NO_FLOAT;
    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::GetFloatValue(column = %d, row = %d)",column,row);
    if ((this != NULL) && (column >= 0) || (row >= 0))
    {
        evs_basic_type type = GetBasicType(column);      /* Verify that the column is the proper type. */
        switch (type)
        {
        case EVS_TYPE_EXPR:
            {
                ExprType *etype = GetExprType (column);
                if (etype != NULL)
                {
                    // LTXun02633 - instead of restricting to only EXPR_REAL,
                    // ask the ExprType if it has float data.
                    if (etype->HasFloatData())
                    {
                        /* Consider that Data element as a pointer to a FloatArray. */
                        FloatArray *fa_ptr = (FloatArray *) Data[a_site][column].dref ();
                        if (fa_ptr != NULL) temp = (*fa_ptr)[row];
                    }
                    else temp = TR_NO_FLOAT;
                }
                else
                {
                    TR_DEBUG2 (LOG,BIT_0,0,
                               "ENTER EVO_Log::GetFloatValue(column = %d, row = %d) type = EVS_TYPE_EXPR, but exprtype is NULL ",column,row);
                    temp = TR_NO_FLOAT; 
                }

            }
            break;
        case EVS_TYPE_COMPOSITE:
            {
                EV_LogComposite *comp = GetLogComposite(column,row);
                if ( comp->GetCompositeDataType() == EVS_TYPE_EXPR )
                    temp = comp->GetCompositeExprMeasValue();
            }
            break;
        } /* switch */
    }
    return temp;
}  /* GetFloatValue() */

/*-------------------------------------------
                        GetString()
 -------------------------------------------*/
const char *EVO_Log::
GetString (int column, int row, ev_SiteNumber the_site )
{
//    ProfilerTimer ("EVO_Log::GetString", __FILE__, __LINE__, "");
    ev_SiteNumber a_site = getDefaultSite();
    if ( isMultisiteLog() && ( the_site != ev_NoSite )) a_site = the_site;
    const char *temp = NULL;
    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::GetString(column = %d, row = %d)",column,row);
    if ((this != NULL) && (column >= 0) && (row >= 0))
    {
        evs_basic_type type = GetBasicType (column);/* Verify that the column is the proper type. */
        switch (type)
        {
        case EVS_TYPE_STRING:
            {
                /* Consider that Data element as a pointer to a ShmptrArray (each of its elements is a sm_chrptr). */
                Chrptr1dArray *sa_ptr = (Chrptr1dArray *) Data[a_site][column].dref ();
                if (sa_ptr != NULL) temp = ((*sa_ptr)[row]).GetString();
            }
            break;
        case EVS_TYPE_COMPOSITE:
            {
                EV_LogComposite *comp = GetLogComposite(column,row);
                if (comp->GetCompositeDataType() == EVS_TYPE_STRING)
                    temp = comp->GetCompositeStringMeasValue();
            }
            break;
        case EVS_TYPE_EXPR:
            {
                double val = GetFloatValue(column, row, the_site);
                if (val == TR_NO_FLOAT)
                    temp = "";
                else
                {
                    char buff[128];
                    sprintf (buff, "%g", val);  
                    temp = EV_Buffer::Submit (buff);
                }
            }
            break;
        case EVS_TYPE_PIN:
            {
                int val = GetIntValue(column, row, the_site);
                EV_Pgid pgid = val;
                if (pgid.Valid ())
                {
                    const char *pin_name = pgid.GetName ();
                    if (pin_name != NULL)
                        temp = EV_Buffer::Submit (pin_name);
                }
            }
            break;
        case EVS_TYPE_INT:
        case EVS_TYPE_COLOR_INDEX:
        case EVS_TYPE_RESULT:
            {
                int val = GetIntValue(column, row, the_site);
                char buff[128];
                sprintf (buff, "%d", val);  
                temp = EV_Buffer::Submit (buff);
            }

        case EVS_TYPE_UINT:
            {
                unsigned val = GetUIntValue(column, row, the_site);
                char buff[128];
                sprintf (buff, "%u", val);  
                temp = (char *) EV_Buffer::Submit (buff);
            }

            break;
        default:
            break;
        } /* switch */
    }
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::GetString(int column, int row) return = %s", temp);
    return temp;
}                                       /* GetSting() */

/*-------------------------------------------
                SetDTHint()  12-19-90 VG
 -------------------------------------------*/
boolean EVO_Log::
SetDataHint( int row, int value )
{
    boolean ret_val = TRUE;
    TR_DEBUG2 (LOG,BIT_0,0,
               "ENTER EVO_Log::SetDataHint(row = %d, value = %d)",row,value);
    if (( this == NULL) || ( row < 0 ))
        ret_val = FALSE;
    else
        DataHints[row] = value;
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::SetDataHint(int row, int value) ret_val = %d", ret_val);
    return ret_val;
}

/*-------------------------------------------
                GetDataHint() 12-19-90 VG
  -------------------------------------------*/
int EVO_Log::
GetDataHint(int row)        
{
    int ret_val = 0;
    TR_DEBUG1 (LOG,BIT_0,0, "ENTER EVO_Log::GetDataHint(row = %d)",row);
    if (( this == NULL) || ( row < 0 ))
        ret_val = -1;
    else
        ret_val = DataHints[row];
    TR_DEBUG1 (LOG,BIT_1,0,
               "EXIT EVO_Log::GetDataHint(int row) ret_val = %d",ret_val);
    return ret_val;
}

/*-------------------------------------------
                SetColumnEnable() 3-9-94 VG
 -------------------------------------------*/
boolean EVO_Log::
SetColumnEnable( int col, int value )
{
    boolean ret_val = TRUE;
    TR_DEBUG2 (LOG,BIT_5,0,
               "ENTER EVO_Log::SetColumnEnable(col = %d, value = %d)",col,value);
    if (( this == NULL) || ( col < 0 ))
        ret_val = FALSE;
    else
        ColumnEnables[col] = value;
    TR_DEBUG1 (LOG,BIT_5,0,
               "EXIT EVO_Log::SetColumnEnable(int row, int value) ret_val = %d",ret_val);
    return ret_val;
}

/*-------------------------------------------
                GetColumnEnable() 3-9-94 VG
  -------------------------------------------*/
int EVO_Log::
GetColumnEnable(int col)        
{
    int ret_val = 0;
    TR_DEBUG1 (LOG,BIT_5,0, "ENTER EVO_Log::GetColumnEnable(col = %d)",col);
    if (( this == NULL) || ( col < 0 ))
        ret_val = -1;
    else
        ret_val = ColumnEnables[col];
    TR_DEBUG1 (LOG,BIT_5,0,
               "EXIT EVO_Log::GetColumnEnable(int col) ret_val = %d",ret_val);
    return ret_val;
}


/*-------------------------------------------
                GetToolType() 
  -------------------------------------------*/
evs_tool_type EVO_Log::
GetToolType ()
{
    TR_DEBUG1 (LOG,BIT_0,0, "ENTER EVO_Log::GetToolType() return = %d",tool_type);
    return tool_type;
}

void EVO_Log::DebugDumpHelper( ev_SiteNumber the_site, FILE *fout, unsigned int indent, const char*)
{
    ev_SiteNumber a_site = the_site;
    if ( isMultisiteLog() )
    {
        fprintf( fout, "\n**********************************************************************\n");
        fprintf( fout, "SITE NUMBER = %d:\n", the_site );
    }

    for (int col = 0; col <= GetMaxColumnIndex(); col++)
    {
        evs_basic_type type = evs_basic_type(BasicType[col]);
        fprintf (fout,"\n%s**********************************************************************\n",Indent(indent));
        fprintf (fout,"%sDATA COLUMN = %d: evs_basic_type = %d\n",Indent(indent),col,type);
        switch (type)
        {
        case EVS_TYPE_EXPR:
            {
                FloatArray *fa_ptr = (FloatArray *) Data[a_site][col].dref();
                fprintf (fout,"%sData FloatArray virtual ptr = %tx\n",Indent(indent),(uintptr_t)fa_ptr);//32_to_64_porting
                if (fa_ptr != NULL)
                {
                    fprintf (fout,"%sData FloatArray shmptr = %s\n",Indent(indent), EV_NS(Data[a_site][col].to_cmd_line()));
                    int fsize = GetMaxRowIndex (col, a_site) + 1;
                    fprintf (fout,"%sData FloatArray Size = %d\n",Indent(indent),fsize);
                    for (int row = 0; row < fsize; row++)
                        fprintf (fout,"%sData FloatArray[row = %d] = %s\n",Indent(indent),row,EV_NS(GetValue(col,row,a_site)));
                }
            }
            break;
        case EVS_TYPE_PIN:
        case EVS_TYPE_INT:
        case EVS_TYPE_RESULT:
        case EVS_TYPE_COLOR_INDEX:
            {
                IntArray *ia_ptr = (IntArray *) Data[a_site][col].dref();
                fprintf (fout,"%sData IntArray virtual ptr = %tx\n",Indent(indent),(uintptr_t)ia_ptr);//32_to_64_porting
                if (ia_ptr != NULL)
                {
                    fprintf (fout,"%sData IntArray shmptr = %s\n",Indent(indent), EV_NS(Data[a_site][col].to_cmd_line()));
                    int isize = GetMaxRowIndex(col,a_site) + 1;
                    fprintf (fout,"%sData IntArray Size = %d\n",Indent(indent),isize);
                    for (int row = 0; row < isize; row++)
                        fprintf (fout,"%sData IntArray[row = %d] = %s\n",Indent(indent),row,EV_NS(GetValue(col,row,a_site)));
                }
            }
            break;
        case EVS_TYPE_UINT:
            {
                Unsigned32Array *ia_ptr = (Unsigned32Array *) Data[a_site][col].dref();
                fprintf (fout,"%sData UIntArray virtual ptr = %tx\n",Indent(indent),(uintptr_t)ia_ptr);//32_to_64_porting
                if (ia_ptr != NULL)
                {
                    fprintf (fout,"%sData UIntArray shmptr = %s\n",Indent(indent), EV_NS(Data[a_site][col].to_cmd_line()));
                    int isize = GetMaxRowIndex(col,a_site) + 1;
                    fprintf (fout,"%sData UIntArray Size = %d\n",Indent(indent),isize);
                    for (int row = 0; row < isize; row++)
                        fprintf (fout,"%sData UIntArray[row = %d] = %s\n",Indent(indent),row,EV_NS(GetValue(col,row,a_site)));
                }
            }
            break;
        case EVS_TYPE_STRING:
            {
                Chrptr1dArray *sa_ptr = (Chrptr1dArray *)Data[a_site][col].dref();
                fprintf (fout,"%sData Chrptr1dArray virtual ptr = %tx\n",Indent(indent),(uintptr_t)sa_ptr);//32_to_64_porting
                if (sa_ptr != NULL)
                {
                    fprintf (fout,"%sData Chrptr1dArray shmptr = %s\n",Indent(indent), EV_NS(Data[a_site][col].to_cmd_line()));
                    int asize = GetMaxRowIndex (col, a_site) + 1;
                    fprintf (fout,"%sData Chrptr1dArray Size = %d\n",Indent(indent),asize);
                    for (int row = 0; row < asize; row++)
                    {
//                              sm_chrptr* strptr = (*sa_ptr)[row].dref();
                        const char* strptr = (*sa_ptr)[row].dref();
                        if (strptr != NULL)
                        {
                            fprintf (fout,
                                     "%sData Chrptr1dArray[row = %d] = %s,virtual ptr = %tx, shmptr = %s\n",
                                     Indent(indent),row, EV_NS(GetValue(col,row,a_site)),(uintptr_t)strptr,EV_NS((*sa_ptr)[row].to_cmd_line()));//32_to_64_porting
                        }
                    }
                }
            }
            break;
        case EVS_TYPE_COMPOSITE:
            {
                EV_LogCompositeArray *sa_ptr = (EV_LogCompositeArray *)Data[a_site][col].dref();
                fprintf (fout,"%sData EV_LogCompositeArray virtual ptr = %tx\n",Indent(indent),(uintptr_t)sa_ptr);//32_to_64_porting
                if (sa_ptr != NULL)
                {
                    fprintf (fout,"%s,Data EV_LogCompositeArray shmptr = %s\n",Indent(indent), EV_NS(Data[a_site][col].to_cmd_line()));
                    int asize = GetMaxRowIndex (col, a_site) + 1;
                    fprintf (fout,"%sData EV_LogCompositeArray Size = %d\n",Indent(indent),asize);
                    for (int row = 0; row < asize; row++)
                    {
                        EV_LogComposite *comp = GetLogComposite(col,row);
                        if (comp != NULL)
                        {
                            fprintf (fout,
                                     "%sData EV_LogCompositeArray[row = %d] = %s, Result = %d, ColorIndex = %d, virtual ptr = %tx, shmptr = %s\n",
                                     Indent(indent),
                                     row,
                                     EV_NS(GetValue(col,row)),
                                     comp->GetCompositeResult(),
                                     comp->GetCompositeColorIndex(),
                                     (uintptr_t)comp,
                                     EV_NS((*sa_ptr)[row]->to_cmd_line()));//32_to_64_porting
                            evs_basic_type dtype = comp->GetCompositeDataType();
                            fprintf (fout,"%sGetCompositeDataType() = %d\n",Indent(indent),dtype);
                            if (dtype == EVS_TYPE_EXPR)
                                fprintf (fout,"%sGetCompositeExprFundamentalType() = %d\n",
                                         Indent(indent),
                                         comp->GetCompositeExprFundamentalType());
                        }
                    }
                }
            }
            break;
        }
    }
}

void EVO_Log::DebugDumpRowHelper(ev_SiteNumber the_site, FILE *fout, unsigned int indent, const char*)
{
    if ( isMultisiteLog() )
    {
        fprintf( fout, "\n**********************************************************************\n");
        fprintf( fout, "SITE NUMBER = %d:\n", the_site );
    }

    // Max Row Indexes
    fprintf (fout,"\n%s**********************************************************************\n",Indent(indent));
    fprintf (fout,"%sMAX ROW INDEXES\n",Indent(indent));
    for (int col = 0; col <= GetMaxColumnIndex();col++)
        fprintf (fout,"%sMaxRowIndex[column = %d] = %d\n",Indent(indent),col,GetMaxRowIndex(col,the_site));
}

/*-------------------------------------------
        DebugDump()
  -------------------------------------------*/
void EVO_Log::
DebugDump__vtl(FILE *fout, unsigned int,  /*  indent  */ const char*)
const
{
    EVO_Log* non_const_this = (EVO_Log*) this;
    int col = 0;
    // object name 
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout, " *************************   L O G   O B J E C T  *********************\n");
    fprintf (fout, " **********************************************************************\n");
    fprintf (fout,"object name = %s, virtual ptr = %tx, shmptr = %s\n",
             EV_NS(GetName()), (uintptr_t)this,EV_NS(to_cmd_line()));//32_to_64_porting

    // TitleStr
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"TITLE STRING\n");
    fprintf (fout,"TitleStr = %s, virtual ptr = %tx, shmptr = %s\n",
             EV_NS(non_const_this -> GetTitle()),(uintptr_t)TitleStr.dref(),EV_NS(TitleStr.to_cmd_line()));//32_to_64_porting

    // Max Column Index
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"MAX COLUMN INDEX\n");
    fprintf (fout,"MaxColumnIndex = %d\n",non_const_this -> GetMaxColumnIndex());

    if ( isMultisiteLog() )
    {
        fprintf (fout,"\n **********************************************************************\n");
        fprintf (fout,"MAX SITE INDEX\n");
        fprintf (fout,"MaxSiteIndex = %d\n",non_const_this -> GetMaxSiteIndex());
    }

    int start_site = ( isMultisiteLog() ? 0 : getDefaultSite() );
    int stop_site  = ( isMultisiteLog() ? non_const_this->GetMaxSiteIndex()+1 : getDefaultSite()+1 );
    int a_site     = 0;
    for ( a_site = start_site; a_site < stop_site; a_site++ )
        non_const_this->DebugDumpRowHelper( a_site, fout, ( isMultisiteLog() ? 1 : 0 ));

    // ColumnTitles
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"COLUMN TITLES\n");
    for (col = 0; col <= non_const_this -> GetMaxColumnIndex();col++)
    {
        fprintf (fout,"ColumnTitles[column = %d] = %s, virtual ptr = %tx, shmptr = %s\n",
                 col,EV_NS(non_const_this ->ColumnTitle(col)),(uintptr_t)ColumnTitles[col].dref(),EV_NS(ColumnTitles[col].to_cmd_line()));//32_to_64_porting
    }
    // ColumnTitles2
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"COLUMN TITLES2\n");
    for (col = 0; col <= non_const_this -> GetMaxColumnIndex();col++)
    {
        fprintf (fout,"ColumnTitles2[column = %d] = %s, virtual ptr = %tx, shmptr = %s\n",
                 col,EV_NS(non_const_this ->ColumnTitle2(col)),(uintptr_t)ColumnTitles2[col].dref(),EV_NS(ColumnTitles2[col].to_cmd_line()));
    }

    // BasicType
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"BASIC TYPE\n");
    for (col = 0; col <= non_const_this -> GetMaxColumnIndex();col++)
        fprintf (fout,"BasicType[column = %d] = %d\n", col,non_const_this ->GetBasicType(col));

    // ColumnType
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"COLUMN TYPE\n");
    for (col = 0; col <= non_const_this ->GetMaxColumnIndex();col++)
    {
        if (non_const_this ->GetExprType(col) != NULL)
            fprintf (fout,"ColumnType[column = %d] virtual ptr = %tx, shmptr = %s\n",
                     col,(uintptr_t)non_const_this ->GetExprType(col),EV_NS(ColumnType[col]->to_cmd_line()));//32_to_64_porting
        else
            fprintf (fout,"ColumnType[column = %d] virtual ptr = NULL, shmptr.SetNull()\n",col);
    }

    // DataHints
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"DATA HINTS\n");
    /*
    for (int index = 0; index <= DataHints.GetSize();index++)
        fprintf (fout,"DataHints[index = %d] = %d\n", index,GetDataHint(index));
    */

    // Comm
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"COMM\n");
    if (!Comm.IsNull())
    {
        fprintf (fout,"Comm virtual ptr = %tx, shmptr = %s\n",(uintptr_t)Comm.dref(),EV_NS(Comm.to_cmd_line()));//32_to_64_porting
    }
    else
        fprintf (fout,"Comm.SetNull()\n");

    // ToolType
    fprintf (fout,"\n **********************************************************************\n");
    fprintf (fout,"TOOL TYPE\n");
    fprintf (fout,"ToolType = %d\n",non_const_this ->GetToolType());

    // Data
    for ( a_site = start_site; a_site < stop_site; a_site++ )
        non_const_this->DebugDumpHelper( a_site, fout, ( isMultisiteLog() ? 1 : 0 ));
}

//------------------------------------------------------------------------------
int EVO_Log::GetDataStorage( int the_col, int the_storage[], int the_size,
                             ev_SiteNumber the_site )
{
    for ( int ii = 0; ii < the_size; ii++ )
        the_storage[ii] = GetIntValue( the_col, ii, the_site );
    return 1;
} // EVO_Log::GetDataStorage */

//------------------------------------------------------------------------------
int EVO_Log::GetDataStorage( int the_col, double the_storage[], int the_size,
                             ev_SiteNumber the_site )
{
    for ( int ii = 0; ii < the_size; ii++ )
        the_storage[ii] = GetFloatValue( the_col, ii, the_site );
    return 1;
} // EVO_Log::GetDataStorage */

//------------------------------------------------------------------------------
int EVO_Log::GetDataStorage( int the_col, const char* the_storage[], int the_size,
                             ev_SiteNumber the_site )
{
    for ( int ii = 0; ii < the_size; ii++ )
        the_storage[ii] = GetString( the_col, ii, the_site );
    return 1;
} // EVO_Log::GetDataStorage */

//------------------------------------------------------------------------------
int EVO_Log::locateRow( int the_column, int the_value,
                        ev_SiteNumber the_site, int the_nth )
{
    int max = GetMaxRowIndex( the_column, the_site ) + 1;  // If not within, -1 is returned
    for ( int ii = 0; ii < max; ii++ )
        if ( the_value == GetIntValue( the_column, ii, the_site ))
        {
            the_nth--;
            if ( the_nth <= 0 ) return ii;
        }
    return -1;
} // EVO_Log::locateRow */

//------------------------------------------------------------------------------
int EVO_Log::locateRow( int the_column, double the_value,
                        ev_SiteNumber the_site, int the_nth )
{
    return locateRow( the_column, the_value, 0.0000001, the_site, the_nth );
} // EVO_Log::locateRow */

//------------------------------------------------------------------------------
int EVO_Log::locateRow( int    the_column, double the_value,
                        double the_plus_minus, ev_SiteNumber the_site,
                        int    the_nth )
{
    int max = GetMaxRowIndex( the_column, the_site ) + 1;  // If not within, -1 is returned
    for ( int ii = 0; ii < max; ii++ )
    {
        double value = GetFloatValue( the_column, ii, the_site );
        if ((( the_value - the_plus_minus ) <= value ) &&
            ( value <= ( the_value + the_plus_minus )))
        {
            the_nth--;
            if ( the_nth <= 0 ) return ii;
        }
    }
    return -1;
} // EVO_Log::locateRow */

//------------------------------------------------------------------------------
int EVO_Log::locateRow( int the_column, const char* the_value,
                        ev_SiteNumber the_site, int the_nth )
{
    int max = GetMaxRowIndex( the_column, the_site ) + 1;  // If not within, -1 is returned
    for ( int ii = 0; ii < max; ii++ )
        if ( strcmp( EV_NS( the_value ),
                     EV_NS( GetString( the_column, ii, the_site ))) == 0 )
        {
            the_nth--;
            if ( the_nth <= 0 ) return ii;
        }
    return -1;
} // EVO_Log::locateRow */

//------------------------------------------------------------------------------
int EVO_Log::clear( int the_column, int the_row )
{
    int start_row = ( the_row < 0 ) ? 0 : the_row;
    int start_col = ( the_column < 0 ) ? 0 : the_column;
    int stop_col = ( the_column < 0 ) ? GetMaxColumnIndex() : the_column;

    // If the log is a single site, then ev_NoSite will be the site value
    int start_site = ( isMultisiteLog() ? 0 : ev_NoSite );
    int stop_site  = ( isMultisiteLog() ? GetMaxSiteIndex()+1 : ev_NoSite+1 );

    for ( int site = start_site; site < stop_site; site++ )
        for ( int col = start_col; col <= stop_col; col++ )
        {
            if (the_row > DataMaxRowIndex[site][col])
                continue;

            int stop_row = ( the_row < 0 ) ? DataMaxRowIndex[site][col] : the_row;
            for ( int row = start_row; row <= stop_row; row++ )
                switch ( GetBasicType( col ))
                {
                case EVS_TYPE_EXPR:
                    SetValue( col, row, TR_NO_FLOAT, site );
                    break;

                case EVS_TYPE_STRING:
                    SetValue( col, row, "", site );
                    break;

                default:
                    SetValue( col, row, -1, site );
                    break;
                } // switch
        } // for column

    return 1;
} // EVO_Log::clear */



