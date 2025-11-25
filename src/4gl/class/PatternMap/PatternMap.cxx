//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternMap.cxx
// Created: Apr 23, 2003
//
// Description: This file contains the PatternMap object. This object contains
//              a list of pattern objects, and the evo/epf files that are 
//              bound to these patterns. The pattern map allows the user to
//              dynamically bind pattern binarys (epfs) to a pattern name
//              and pattern group. The pattern map can inherit the contents
//              of other pattern maps. Each pattern map row can contains one
//              or more evo/epf files to be mapped to the pattern object for
//              the row. 
//

#include <PatternMap.hxx>
#include <alloca.h>
#include <filestuff.h>
#include <unistd.h>
#include <TIPattern.hxx>
#include <sys/types.h>
#include <sys/stat.h>
#include <PatternGroup.hxx>
#include <PatSetup.hxx>
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include <stdexcept>
#include <sstream>

extern bool LtxSoftwareUnitTest; 
using namespace std;


//=============================================================================
// This class contains a String/Expr that is used as an entry in the PatternMap 
// object.  The PMExprId is a unique id for the pattern map that is
// used to create the named expression, by using this id, the pattern map can
// create/recreate the expression to get the changes that occured.
//=============================================================================


//------------------------------------------------------------
// Default Contructor, id contains SHMNULL.
//------------------------------------------------------------
PMExpr::
PMExpr(): string()
  
{
  exprid.parts.contains_expr = 0;
  exprid.parts.data = 0xFFFFFFFF;
}

//------------------------------------------------------------
// creates an PMExprString object which contains a string.
//------------------------------------------------------------
PMExpr::
PMExpr(const char* str): string(str, BASE_SHMINFO)
  
{
  exprid.parts.contains_expr = 0;
  exprid.parts.data = 0xFFFFFFFF;
}

//------------------------------------------------------------
// creates an PMExprString object which contains a exprid.
//------------------------------------------------------------
PMExpr::
PMExpr(int expridv)
  
{
  exprid.parts.contains_expr = 1;
  exprid.parts.data = expridv;
}

//------------------------------------------------------------
// Removes the shared memory allocated by this method.
//------------------------------------------------------------
PMExpr::
~PMExpr()
  
{
    string.free();
}

//------------------------------------------------------------
// Returns the ExprId contained in the object. This method will
// return -1 if the object contains a String instead of an exprid.
//------------------------------------------------------------
int PMExpr::
GetExprId() const
  
{
  if (exprid.parts.contains_expr == 1)
    return exprid.parts.data;
  else
    return -1;
}

//------------------------------------------------------------
// Return the string contained in the object. This will return
// NULL if the string contains and ExprId.
//------------------------------------------------------------
const char* PMExpr::
GetString() const
  
{
  const char* exprstr = NULL;
  if (exprid.parts.contains_expr == 0)
      exprstr = string.dref();

  return exprstr;
}

//------------------------------------------------------------
// Modify the contents of the string contain in the object.
//------------------------------------------------------------
void PMExpr::
ChangeString(const char* str)
  
{
  exprid.parts.contains_expr = 0;
  exprid.parts.data = 0xFFFFFFFF;
  if (str == NULL)
      string.free();
  else
  string.strcpy(str, BASE_SHMINFO);
}

//------------------------------------------------------------
// Sets the ExprId for the PMExprString object. This sets the
// first char to Expr type, then the next 4 bytes to the specified
// epxrid.
//------------------------------------------------------------
void PMExpr::
SetExprId(int expridv)
  
{
  exprid.parts.contains_expr = 1;
  exprid.parts.data = expridv;
}

//------------------------------------------------------------
// Returns last value of resolved expression
//------------------------------------------------------------
const char* PMExpr::
GetLastExprValue() const
{
  if (exprid.parts.contains_expr == 1)
    return string.dref();
  return NULL;
}

//------------------------------------------------------------
// Sets last value of resolved expressio
//------------------------------------------------------------
void PMExpr::
SetLastExprValue(const char* str)
{
  if (exprid.parts.contains_expr == 1)
    string.strcpy(str, BASE_SHMINFO);
}



//=============================================================================
// This object contains the FileName, Source and Binary Path for alternate
// versions of the pattern. This is used for PatternCompile when expressions
// are used in the PatternMap entries. The sub rows are used to get the list
// of all the pattern that need to be compiled.
//=============================================================================

//------------------------------------------------------------
//------------------------------------------------------------
PatternMapSubRow::
PatternMapSubRow():
    FileName(),
    SrcPath(),
    BinaryPath()
{
}

//------------------------------------------------------------
//------------------------------------------------------------
PatternMapSubRow::
~PatternMapSubRow()
{
}


//------------------------------------------------------------
// Returns a string for the specified entry type. Valid entries
// are EVP_PMFileName, EVP_PMEvoPath and EVP_PMEpfPath, other
// entry types will cause NULL to be returned.
//------------------------------------------------------------
const char* PatternMapSubRow::
GetEntryString(EVP_PMSegEntryType entry_type) const
{
    const char* entry_string = NULL;
    switch (entry_type) {
    case EVP_PMFileName: entry_string = FileName.dref(); break;
    case EVP_PMEvoPath:  entry_string = SrcPath.dref();  break;
    case EVP_PMEpfPath:  entry_string = BinaryPath.dref(); break;
    }
  
    return entry_string;
}

//------------------------------------------------------------
// Change the FileName, EvoPath or EpfPath entries to the
// specified string. This method modifys the string and
// sets the ContainsExpr and Dirty flags appropriately.
//------------------------------------------------------------
void PatternMapSubRow::
ChangeEntryString(EVP_PMSegEntryType entry_type, const char* entry_string)
{
  switch (entry_type) {
      
  case EVP_PMFileName: 
      if (entry_string == NULL)
	  FileName.free();
      else
	  FileName.strcpy(entry_string, BASE_SHMINFO);
    break;

  case EVP_PMEvoPath:  
      if (entry_string == NULL)
	  SrcPath.free();
      else
	  SrcPath.strcpy(entry_string, BASE_SHMINFO);
    break;

  case EVP_PMEpfPath:  
      if (entry_string == NULL)
	  BinaryPath.free();
      else
	  BinaryPath.strcpy(entry_string, BASE_SHMINFO);

    break;
  }
}




//=============================================================================
// This object contains all the data needed to create one TIPattern object.
// It also contains some data members used for the dirty system.
//=============================================================================

//------------------------------------------------------------
// Create a new PatternMapRow object. Sets the PatternName.
//------------------------------------------------------------
PatternMapRow::
PatternMapRow(EVO_PatternMap* parent, 
	      const char* patname, 
	      const EVO_PatSetup* pat_setup):
  BaseSharedObject(),
  Parent(parent),
  PatternName(),
  ResolvedPat(),
  FileName(),
  EvoPath(),
  EpfPath(),
  RowFlags(0),
  Hide(false),
  PatSetup(pat_setup),
  SubRows(BASE_SHMINFO, sizeof(PatternMapSubRow), 1, 0)
{


  PatternName.SetString(patname, BASE_SHMINFO);

}

//------------------------------------------------------------
// Copy Constructor (clone a PatternMap row object);
//------------------------------------------------------------
PatternMapRow::
PatternMapRow(EVO_PatternMap* parent, int row_index, const PatternMapRow& source_row):
  BaseSharedObject(),
  Parent(parent),
  PatternName(),
  ResolvedPat(),
  FileName(),
  EvoPath(),
  EpfPath(),
  RowFlags(0),
  Hide(false),
  SubRows(BASE_SHMINFO, sizeof(PatternMapSubRow), 1, 0)

{

  // copy the PatternName from the source row
  const char* source_pat_name = source_row.GetPatternName();
  PatternName.SetString(source_pat_name, BASE_SHMINFO);
  
  Hide = false;
  for (int entry_type = EVP_PMFileName; entry_type < EVP_PMEntrysPerRow; entry_type++)   {
      const char* entrystr = NULL;
      Expr* entryexpr = NULL;
      entryexpr = source_row.GetEntry((EVP_PMSegEntryType)entry_type, entrystr);
      if (entryexpr != NULL)  {
	  // value is an expression, get the expression string
	  const char* exprstr = entryexpr->GetString();
	  ChangeEntry((EVP_PMSegEntryType)entry_type, exprstr, row_index);
      }
      else  {
	  // value is a string
	  if (entrystr != NULL)
	      ChangeEntry((EVP_PMSegEntryType)entry_type, entrystr, row_index);
      }
  }


  int num_sub_rows = GetNumSubRows();
  for (int sub_row_index = 0; sub_row_index < num_sub_rows; sub_row_index++) {
      PatternMapSubRow* subrow = ((PatternMapRow&)source_row).GetSubRow(sub_row_index);
      if (subrow != NULL) {

	  const char* file_name = subrow->GetEntryString(EVP_PMFileName);
	  const char* src_path = subrow->GetEntryString(EVP_PMEvoPath);
	  const char* binary_path = subrow->GetEntryString(EVP_PMEpfPath);
	  InsertSubRow(sub_row_index);
	  ChangeSubRowEntry(EVP_PMFileName, file_name, sub_row_index);
	  ChangeSubRowEntry(EVP_PMEvoPath, src_path, sub_row_index);
	  ChangeSubRowEntry(EVP_PMEpfPath, binary_path, sub_row_index);
      }
      }


}

//------------------------------------------------------------
// Destructor - Deallocates shared memory used by this object.
//------------------------------------------------------------
PatternMapRow::
~PatternMapRow()
  
{
    if (ResolvedPat.dref() != NULL)
        ResolvedPat.dref()->DelAncestor(Parent.dref());
}

  
//**************************************************************************
// PatternMapRow Access methods
//**************************************************************************

//------------------------------------------------------------
// Return a pointer to the parent pattern map object
//------------------------------------------------------------
EVO_PatternMap* PatternMapRow::
GetParentPatternMap() const
  
{
    EVO_PatternMap *rval = Parent.dref();
    if (!rval)
        throw runtime_error ("PatternMapRow::GetParentPatternMap() parent pointer is null");
    return rval;
}

const EVO_PatSetup* PatternMapRow::
GetPatSetup() const
{
    return PatSetup.dref();
}

//------------------------------------------------------------
// Returns the ExprId for the specified entry type. This ExprId 
// is used by the PatternMap object to create a named Expr so 
// PatternMap can check for changes or return the value to the 
// calling program.
//------------------------------------------------------------
int PatternMapRow::
GetEntryExprId(EVP_PMSegEntryType entry_type) const
{
  int exprid = -1;
  switch (entry_type) {
  case EVP_PMFileName: exprid = FileName.GetExprId(); break;
  case EVP_PMEvoPath:  exprid = EvoPath.GetExprId(); break;
  case EVP_PMEpfPath:  exprid = EpfPath.GetExprId(); break;
  }
    
  return exprid;
}

//------------------------------------------------------------
// Change the FileName, EvoPath, or EpfPath  entries 
// ExprId for the specified entry type. The exprid is used
// to create a named expression.
//------------------------------------------------------------
void PatternMapRow::
ChangeEntryExprId(EVP_PMSegEntryType entry_type, int exprid)
{
  switch (entry_type) {
  case EVP_PMFileName: 
    FileName.SetExprId(exprid); 
    SetFlags(EVP_PMRowFileNameDirty | EVP_PMRowFileNameExpr | EVP_PMRowCheckFileErr);
    break;

  case EVP_PMEvoPath:  
    EvoPath.SetExprId(exprid);
    SetFlags(EVP_PMRowSrcPathDirty | EVP_PMRowSrcPathExpr | EVP_PMRowCheckFileErr);
    break;

  case EVP_PMEpfPath:  
    EpfPath.SetExprId(exprid); 
    SetFlags(EVP_PMRowBinaryPathDirty | EVP_PMRowBinaryPathExpr | EVP_PMRowCheckFileErr);
    break;
  }
}



//------------------------------------------------------------
// Get the specified row entry. If the entry is a string the 
// return value will be NULL and the string will be returned via
// the string data member, otherwise a pointer to the expression
// is returned.
//------------------------------------------------------------
Expr* PatternMapRow::
GetEntry(EVP_PMSegEntryType entry_type, 
	 const char*& string) const
{
  Expr* expr = NULL;
  
  // Get the data for the other types of entries
  int exprid = GetEntryExprId(entry_type);
  if (exprid != -1)
    {
      EVO_PatternMap* parent = Parent.dref();
      expr = parent->GetExpr(exprid);
    }
  else
    {
	switch (entry_type) {
	case EVP_PMFileName: string = FileName.GetString(); break;
	case EVP_PMEvoPath:  string = EvoPath.GetString(); break;
	case EVP_PMEpfPath:  string = EpfPath.GetString(); break;
	}
    }
  return expr;
}

//------------------------------------------------------------
// Change the FileName, EvoPath or EpfPath entries to the
// specified string. This method modifys the string and
// sets the ContainsExpr and Dirty flags appropriately.
//------------------------------------------------------------
void PatternMapRow::
ChangeEntryString(EVP_PMSegEntryType entry_type, const char* entry_string)
{
  switch (entry_type) {

  case EVP_PMFileName: 
    FileName.ChangeString(entry_string); 
    SetFlags (EVP_PMRowFileNameDirty | EVP_PMRowCheckFileErr);
    ResetFlags (EVP_PMRowFileNameExpr);
    break;

  case EVP_PMEvoPath:  
    EvoPath.ChangeString(entry_string); 
    SetFlags (EVP_PMRowSrcPathDirty | EVP_PMRowCheckFileErr);
    ResetFlags (EVP_PMRowSrcPathExpr);
    break;

  case EVP_PMEpfPath:  


    EpfPath.ChangeString(entry_string); 

    int mark_dirty = TRUE;
    if (ResolvedPat.dref() != NULL && entry_string != NULL)   {
	// check to see if the pattern is being overlayed, this happens when
	// the path is /tmp and the patternLV is a sourcelv. In this case we
	// don't want to rebind the pattern.
	if (strcmp("/tmp", entry_string)==0)
	  mark_dirty = FALSE;
      }

    if (mark_dirty)
      SetFlags(EVP_PMRowBinaryPathDirty | EVP_PMRowCheckFileErr);

    ResetFlags(EVP_PMRowBinaryPathExpr);
    break;
  } 

}


//------------------------------------------------------------
// Set/Change the row entry to the entry_string. The
// entry string can contain a string or and expression. The
// Row object is modified and the appropriate dirty/contains
// expr flags are set.
//------------------------------------------------------------
void  PatternMapRow::
ChangeEntry(EVP_PMSegEntryType entry_type, 
		   const char* entry_string, 
		   int row_index)
{ 

    if (entry_string != NULL && strlen(entry_string) == 0)
      entry_string = NULL;
  
  if (StrContainsExpr(entry_string))
    {
      EVO_PatternMap* parent = Parent.dref();
      int exprid = GetEntryExprId(entry_type);

      // check to see if this field was an expression already
      Expr *named_expr = NULL;
      if (exprid == -1)
	  {
	    // create a new expression for this field
	    exprid = parent->GetUniqueExprId();
	    
	    named_expr = CreateExpr(exprid);

	    // update exprid lookup locator
	    parent->SetExprInfo(exprid, named_expr, row_index, entry_type);
	  }
      else
	{
	  named_expr = parent->GetExpr(exprid);
	}
      
      named_expr->FixType(EXPR_STRING);
      named_expr->Change(entry_string);
      
      ChangeEntryExprId(entry_type, exprid);
      SetFlags(EVP_PMRowDirty | EVP_PMRowExpr);
    }
    else
    {
      // store the entry_string  as a string.
      ChangeEntryString(entry_type, entry_string);
      SetFlags(EVP_PMRowDirty);

      // update flags
      if (FlagSet(EVP_PMRowExpr))
	  ResetFlags(EVP_PMRowExpr);
    }
}


//------------------------------------------------------------
// Returns a pointer the the resolved pattern.
//------------------------------------------------------------
EVO_TIPattern* PatternMapRow::
GetResolvedPattern() const
  
{
    return ResolvedPat.dref();
}



//------------------------------------------------------------
// Set the pointer for the resolved pattern for this row.
//------------------------------------------------------------
void PatternMapRow::
SetResolvedPattern(EVO_TIPattern* resolvedpat, bool add_anc)
{
    if (GetResolvedPattern())
        GetResolvedPattern()->DelAncestor(GetParentPatternMap());

    ResolvedPat = resolvedpat;

    if (resolvedpat != NULL)
	resolvedpat->AddAncestor(GetParentPatternMap());
}


//------------------------------------------------------------
// Set/clear the dirty flag for the specified entry .
// Used to set a  dirty/clear after an expression changes
//------------------------------------------------------------
void PatternMapRow::
UpdateRowDirtyFlags(int entry_type, boolean setflag, int clearing_all)
{
  
    switch (entry_type) {
    case EVP_PMFileName:     
	if (setflag)
	    SetFlags(EVP_PMRowFileNameDirty| EVP_PMRowCheckFileErr); 
	else
	    ResetFlags(EVP_PMRowFileNameDirty| EVP_PMRowCheckFileErr); 
	break;
	
    case EVP_PMEvoPath:
	if (setflag)
	    SetFlags(EVP_PMRowSrcPathDirty | EVP_PMRowCheckFileErr);
	else
	    ResetFlags(EVP_PMRowSrcPathDirty | EVP_PMRowCheckFileErr);
	break;
	
    case EVP_PMEpfPath:      
	if (setflag)
	    SetFlags(EVP_PMRowBinaryPathDirty | EVP_PMRowCheckFileErr); 
	else
	    ResetFlags(EVP_PMRowBinaryPathDirty | EVP_PMRowCheckFileErr); 
	break;
	}	
	
	if (setflag)
	    SetFlags(EVP_PMRowDirty);
	else
	    {
		if (clearing_all)
		    ResetFlags(EVP_PMRowDirty);
	    }
}

//**************************************************************************
// PatternMap SubRow methods
//**************************************************************************
//------------------------------------------------------------
// Returns a pointer to the specified SubRow
//------------------------------------------------------------
PatternMapSubRow* PatternMapRow::
GetSubRow(int sub_row_index) const
{ 
    PatternMapSubRow *rval = (PatternMapSubRow*)&(((PatternMapRow*)this)->SubRows[sub_row_index]);
  return rval;
}


//------------------------------------------------------------
// Add an Empty SubRow at the specified index. If the index
// is -1, the SubRow will be apended to the end of the list.
// The return value is the index where the SubRow was created.
//------------------------------------------------------------
int PatternMapRow::
InsertSubRow(int sub_row_index)
{
    if (sub_row_index >= 0)
	SubRows.Skootch(sub_row_index);
    return sub_row_index;
}

//------------------------------------------------------------
// Remove the specified SubRow form the row.
//------------------------------------------------------------
void PatternMapRow::
DeleteSubRow(int  sub_row_index) 
{
    if (sub_row_index >= 0)
	SubRows.Squeeze(sub_row_index);
}

//------------------------------------------------------------
// Get the specified SubRow entry. 
//------------------------------------------------------------
const char* PatternMapRow::
GetSubRowEntry(EVP_PMSegEntryType entry_type, 
	       int sub_row_index) const
{
    PatternMapSubRow* sub_row =  GetSubRow(sub_row_index);
    return (sub_row != NULL) ? sub_row->GetEntryString(entry_type) : NULL;
}

//------------------------------------------------------------
// Set/Change the SubRow entry to the entry_string. 
//------------------------------------------------------------
void PatternMapRow::
ChangeSubRowEntry(EVP_PMSegEntryType entry_type, 
		  const char* entry_string, 
		  int sub_row_index)
{
    if (sub_row_index < 0)
	return;

    PatternMapSubRow* sub_row =  GetSubRow(sub_row_index);
    if (sub_row != NULL)
	sub_row->ChangeEntryString(entry_type, entry_string);
}

//-------------------------------------------------------------------------------------------------
// Print out debug information about the PatternMapRow class
//-------------------------------------------------------------------------------------------------
void PatternMapRow::
DebugDumpL(FILE *file, unsigned int indent) const
{

  const char* pattern_name = PatternName.GetString();
  fprintf (file, "%sPatternName = %s\n", EV_NS(Indent(indent)), pattern_name);
  
  for (int entry_type = EVP_PMFileName; entry_type < EVP_PMEntrysPerRow; entry_type++)  {
      const char* entrystr = NULL;
      Expr* entryexpr = NULL;
      char entry_type_name[32];
      
      switch (entry_type) {
      case EVP_PMFileName: strcpy(entry_type_name, "FileName"); break;
      case EVP_PMEvoPath : strcpy(entry_type_name, "EvoPath"); break;
      case EVP_PMEpfPath : strcpy(entry_type_name, "EpfPath"); break;
      }
      entryexpr = GetEntry((EVP_PMSegEntryType)entry_type, entrystr);
      if (entryexpr != NULL)  {
	  // value is an expression, get the expression string
	  const char* exprstr = entryexpr->GetString();
	  const char* exprval = entryexpr->GetValue(NATURAL_FORMAT);
	  fprintf (file, "%s%s: Expr (string = '%s', value = '%s')\n", EV_NS(Indent(indent+1)), entry_type_name, EV_NS(exprstr), EV_NS(exprval));
	  entryexpr->DebugDump (file, indent+1);
      }
      else   {
	  fprintf (file, "%s%s: String = '%s'\n", EV_NS(Indent(indent+1)), entry_type_name, EV_NS(entrystr));
      }
  }

  int num_sub_rows = GetNumSubRows();
  fprintf (file, "%sNum SubRows = %d\n", EV_NS(Indent(indent)), num_sub_rows);
  for (int sub_row_index = 0; sub_row_index < num_sub_rows; sub_row_index++) {
      const char* file_name = GetSubRowEntry(EVP_PMFileName, sub_row_index);
      const char* src_path = GetSubRowEntry(EVP_PMEvoPath, sub_row_index);
      const char* binary_path = GetSubRowEntry(EVP_PMEpfPath, sub_row_index);
      //32_to_64 porting
      if (file_name != NULL)
          fprintf(file,"%sFileName[%d] = %s\n", EV_NS(Indent(indent)), sub_row_index, file_name);
      if (src_path != NULL)
          fprintf(file,"%sSrcPath[%d] = %s\n", EV_NS(Indent(indent)), sub_row_index, src_path);
      if (binary_path != NULL)
          fprintf(file,"%sBinaryPath[%d] = %s\n", EV_NS(Indent(indent)), sub_row_index, binary_path);
  }


  fprintf(file, "\n");
}


//------------------------------------------------------------
// Create the expression object for the specified entry_type
// and exprid.
//------------------------------------------------------------
Expr* PatternMapRow::
CreateExpr(int exprid) const
{
  char exprid_str[32];
  sprintf (exprid_str, "%d", exprid);
  
  const SharedString *resource_shared_string = EV_CURTP->GetSharedStringTable().Submit(EV_PATTERN_MAP, exprid_str);
  Expr *named_expr = new(BASE_SHARED_SHMINFO)Expr(Parent, resource_shared_string, &PatternName);

  return named_expr;
}
 
//------------------------------------------------------------
// Returns TRUE if the string contains and Expression. Checks
// to see if the string contains a '(' or ' , if it does the
// string will be stored as an expression.
//------------------------------------------------------------
boolean PatternMapRow::
StrContainsExpr(const char* string)
{
  if (string == NULL)  return FALSE;
  return strchr(string, '(') || strchr(string, '\'');
}

//------------------------------------------------------------
// Checks for a change in the resolved expression in the segments. 
// Needed to resolve during EXPR_PROC_EXEC mode of the Expression Processor. 
// This routine will get the value of each expression and compare it to its previous
// value and will return true if it does not resolve to the same string.
//------------------------------------------------------------
static EVP_PMSegEntryType evp_RowEntries[] = { EVP_PMFileName, EVP_PMEvoPath, EVP_PMEpfPath };
static EVP_PMRowDirtyFlags evp_RowEntryFlags[] = { EVP_PMRowFileNameExpr, EVP_PMRowSrcPathExpr, EVP_PMRowBinaryPathExpr };
bool PatternMapRow::
CheckForExprValueChange()
{
    bool changed = false;
    EVO_PatternMap* parent = Parent.dref();
    if (RowFlags & EVP_PMRowExpr)
	{

	    if (FlagSet(EVP_PMRowFileNameExpr))
		{
		    const char *last_str = FileName.GetLastExprValue();

		    int exprid = GetEntryExprId(EVP_PMFileName);
		    if (exprid != -1)
                        {
			    Expr *expr = parent->GetExpr(exprid);
			    const char* str = (expr != NULL) ? expr->GetStringValue() : NULL;

			    if (((str != NULL) && (last_str != NULL) && (strcmp(str, last_str))) || ((str != NULL) && (last_str == NULL)))
				{
				    FileName.SetLastExprValue(str);
				    UpdateRowDirtyFlags(EVP_PMFileName, TRUE, FALSE); 
				    changed = true;
				}
			}
		}
	    
	    if (FlagSet(EVP_PMRowSrcPathExpr))
		{
		    const char *last_str = EvoPath.GetLastExprValue();
		    int exprid = GetEntryExprId(EVP_PMEvoPath);
		    if (exprid != -1)
			{
			    Expr *expr = parent->GetExpr(exprid);
			    const char* str = (expr != NULL) ? expr->GetStringValue() : NULL;
			    
			    if (((str != NULL) && (last_str != NULL) && (strcmp(str, last_str))) || ((str != NULL) && (last_str == NULL)))
				{
				    EvoPath.SetLastExprValue(str);
				    UpdateRowDirtyFlags(EVP_PMEvoPath, TRUE, FALSE); 
				    changed = true;
				}
			}
		}
	    
	    if (FlagSet(EVP_PMRowBinaryPathExpr))
		{
		    const char *last_str = EpfPath.GetLastExprValue();
		    int exprid = GetEntryExprId(EVP_PMEpfPath);
		    if (exprid != -1)
			{
			    Expr *expr = parent->GetExpr(exprid);
			    const char* str = (expr != NULL) ? expr->GetStringValue() : NULL;
			    
			    
			    if (((str != NULL) && (last_str != NULL) && (strcmp(str, last_str))) || ((str != NULL) && (last_str == NULL)))
				{
				    EpfPath.SetLastExprValue(str);
				    UpdateRowDirtyFlags(EVP_PMEpfPath, TRUE, FALSE); 
				    changed = true;
				}
			}
		}
	    
	}

    return changed;
}


const EVO_TIPattern *PatternMapRow::
GetPatternObject () const
{
    return ((EVO_TIPattern *)TR_FindSymbol(GetPatternName()));
}

const UNO_AliasMap *PatternMapRow::
GetPinAliasMap (EV_Pgid pin) const
{
    const UNO_AliasMap *rval = NULL;
    const EVO_TIPattern* tipat = GetPatternObject ();
    if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN)
        ; // get the alias map for the given pin from the pattern
    return rval;
}


//=============================================================================
// This object dynamically maps pattern objects to one or
// more pattern files using the specified pattern group.
//=============================================================================


//------------------------------------------------------------
// Constructor to create a Named Pattern Map object.
//------------------------------------------------------------
EVO_PatternMap::
EVO_PatternMap(const char* name):
  BaseSymbol(EV_PATTERN_MAP, name),
  Rows(BASE_SHMINFO, 32, 0),
  ExprIdToExprPtr(BASE_SHMINFO, 10, 0),
  BasePatternMaps(BASE_SHMINFO, 1, 0),
  DerivedPatternMaps(BASE_SHMINFO, 1, 0),
  UniqueExprId(0),
  PatternMapFlags(0),
  m_aliasMaps(BASE_SHMINFO),
  PatternBursts(BASE_SHMINFO)
{
    // create the pattern group object for this PatSetup object. The
     // name of the object will be <Namespace>__pg.
     string pg_name = GetNamespace() + "__pg";
     Cpgid.Allocate(pg_name.c_str(), BASE_SYMBOL_SHMINFO, TRUE);
}


//------------------------------------------------------------
// Destructor.
//------------------------------------------------------------
EVO_PatternMap::
~EVO_PatternMap()
  
{
  int num_rows = GetNumRows();
  for (int row_index = 0; row_index < num_rows; row_index++)
      DeleteRow(0);

  int num_exprs = ExprIdToExprPtr.LargestDefined() +1;
  for (int eindex = 0; eindex < num_exprs; eindex++)
    {
      ExprPtr& exprptr = ExprIdToExprPtr[eindex];
      delete exprptr.dref();
    }
}

//------------------------------------------------------------
// Copy Constructor, Clone another pattern map
//------------------------------------------------------------
EVO_PatternMap::
EVO_PatternMap(const char* new_name, const EVO_PatternMap& source_map):
  BaseSymbol(EV_PATTERN_MAP, new_name),
  Rows(BASE_SHMINFO, 32, 0),
  ExprIdToExprPtr(BASE_SHMINFO, 10, 0),
  BasePatternMaps(BASE_SHMINFO, 1, 0),
  DerivedPatternMaps(BASE_SHMINFO, 1, 0),
  UniqueExprId(0),
  PatternMapFlags(0),
  Cpgid(),
  m_aliasMaps(BASE_SHMINFO),
  PatternBursts(BASE_SHMINFO)
{
  int num_source_rows = source_map.GetNumRows();
  for (int row_index = 0; row_index < num_source_rows; row_index++)
    {
      PatternMapRow* source_map_row =  source_map.GetRow(row_index);
      EVO_PatternMap* row_source_map = source_map_row->GetParentPatternMap();
      if (row_source_map != &source_map)
	{
          // PAR UDIG DEPRECATED
          UTL_ReportError (UTL_ERR_INTERNAL, __PRETTY_FUNCTION__, 0, __FILE__, __LINE__);
          return;

	  //// we are inheriting the row
	  //Rows[row_index] = source_map_row;
      //
	  //// add source_map to the BasePatternMaps for this object
	  //AddBasePatternMap((EVO_PatternMap*)&source_map);
      //
	  //// add this map to the DerivedPatternMaps for the source map
	  //((EVO_PatternMap&)source_map).AddDerivedPatternMap(this);
	}
      else
	{
	  // copy the row from the source pattern map
	  PatternMapRow* local_row = new(BASE_SHMINFO) PatternMapRow(this, row_index, *source_map_row);
	  Rows[row_index] = local_row;
	}
    }
  // create the pattern group object for this PatSetup object. The
  // name of the object will be <Namespace>__pg.
  string pg_name = GetNamespace() + "__pg";
  Cpgid.Allocate(pg_name.c_str(), BASE_SYMBOL_SHMINFO, TRUE);
}

//************************************************************
// PatternMap Access methods
//************************************************************

//------------------------------------------------------------
// Returns the default PatternGroup name for the object.
//------------------------------------------------------------
const char* EVO_PatternMap::
GetDefaultPatternGroup() const
  
{
  return Cpgid.GetName();
}

//------------------------------------------------------------
// Returns the number of rows in the PatternMap object. This
// includes local and inherited rows. Each row can be queried
// to see if the row is local or inherited.
//------------------------------------------------------------
int EVO_PatternMap::
GetNumRows() const
{
  return Rows.LargestDefined() +1;
}

//------------------------------------------------------------
// Returns the row index for the specified pattern name. If
// the pattern does not exist in the PatternMap -1 is returned.
//------------------------------------------------------------
int EVO_PatternMap::
FindPattern(const char* patname) const
{
    return FindPattern(0, patname);
}

//------------------------------------------------------------
// Returns the row index for the specified pattern name. If
// the pattern does not exist in the PatternMap -1 is returned.
//------------------------------------------------------------
int EVO_PatternMap::
FindPattern(int start_index, const char* patname) const
{
  int pat_row_index = -1;
  int num_rows = GetNumRows();
  if (patname == NULL || start_index >=  num_rows)
      return pat_row_index;

  for (int row_index = start_index; row_index < num_rows && pat_row_index == -1; row_index++)
    {
      const char* row_patname = GetPatternName(row_index);
      if (row_patname != NULL && strcmp(patname, row_patname) == 0)
	pat_row_index = row_index;
    }

  return pat_row_index;
}


//------------------------------------------------------------
// Checks the pattern at the specified row to see if there is
// a local duplicate error, if found an error message will be
// displayed and a status of -1 will be returned. If this 
// entry is an inherited duplicate of a previous row, the row
// is marked to be hidden and 0 is returned. If this row is a 
// local row and duplicates exist the duplicates will marked
// to be hidden, and unresolved, the return value will be 1
// which will cause the pattern to be remapped. If the row is
// an inheritted row with no duplicate 2 will be returned. If
// deleting_row flag is TRUE, inheritted duplicates will be
// marked dirty (this is used by DeleteRow when a local row
// is deleted).
//------------------------------------------------------------
int EVO_PatternMap::
ProcessDuplicatePattern(int row_index, int deleting_row)

{
  int status = 1;  // local row, with or without inherited duplicates
  const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
  PatternMapRow* pmrow = pmrowptr.dref();
  EVO_PatternMap* search_row_pattern_map = NULL;
  EVO_PatternMap* parent_map = pmrow->GetParentPatternMap();
  int local_row = (parent_map == this);
  const char* patname = pmrow->GetPatternName();
  int num_rows = GetNumRows();

  // search the PatternMap for duplicate entries in the local pattern
  // map that contains this row.

  int found = FALSE;
  int end_row = num_rows;
  if (local_row == FALSE && deleting_row == FALSE)
    {
      end_row = row_index;
      status = 2; // inheritted row no previuous duplicates
    }

  for (int sindex = 0; sindex < end_row && found == FALSE; sindex++)
    {
      // skip check for the original row
      if (sindex != row_index)
	{
	  const BaseSharedShmP<PatternMapRow>& spmrowptr = Rows[sindex];
	  PatternMapRow* search_pmrow = spmrowptr.dref();
	  const char* row_patname = search_pmrow->GetPatternName();
	  EVO_PatternMap* row_patmap = search_pmrow->GetParentPatternMap();
	  if (patname != NULL && row_patname != NULL && strcmp(patname, row_patname) == 0)
	    {
	      if ((local_row == FALSE || deleting_row) && parent_map != row_patmap)
		{
		  // found a row with the same pattern name before this
		  // row, mark this inheritted row to be hidden and stop the search.
		  if (local_row == FALSE)
		    pmrow->HideRow();

		  if (deleting_row)
		    {
		      // mark row dirty so it will be remapped.
                      RequestRemap(sindex);
		      search_pmrow->UnhideRow();
		    }
		  found = TRUE;
		  status = 0;  // inheritted row, previous duplicate
		}
	      else
		{
		  if (parent_map == row_patmap)
		    {
		      // found entry with same name, in this pattern map, this is an error
		      found = TRUE;
		      status = -1;

		      // pattern is a duplicate
		      DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Pattern %s in Namespace %s "
				   "at row %d, has the same name as the pattern in row %d, "
				   "pattern object for row %d will not be created", 
				   EV_NS(patname), EV_NS(GetNamespace().c_str()), row_index,
				   sindex, row_index);
		      
                      search_pmrow->SetResolvedPattern(NULL, false);
		    }
		  else
		    {
		      // same name but different pattern map, mark this row unresloved and hidden
		      search_pmrow->HideRow();
                      search_pmrow->SetResolvedPattern(NULL, false);
		    }
		}
	    }
	}
    }

  return status;
}



//------------------------------------------------------------
// Returns the PatternName for the specified row.
//------------------------------------------------------------
const char*  EVO_PatternMap::
GetPatternName(int row_index) const
{
  if (row_index < 0) return NULL;

 const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
 PatternMapRow* pmrow = pmrowptr.dref();
 if (pmrow == NULL) return NULL;
 
 return pmrow->GetPatternName();
}



//------------------------------------------------------------
// Get the specified Row entry. If the entry is a string the 
// return value will be NULL and the string will be returned via
// the string data member, otherwise a pointer to the expression
// is returned.// Get the specified SubRow entry.
//------------------------------------------------------------
Expr* EVO_PatternMap::
GetRowEntry(int row_index,
	    EVP_PMSegEntryType entry_type, 
	    const char*& string,
	    int sub_row_index) const
{

  if (row_index < 0) return NULL;

  const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
  PatternMapRow* pmrow = pmrowptr.dref();
  if (pmrow == NULL) return NULL;

  Expr* expr = NULL;
  if (sub_row_index == -1) {
      // Get the entry for the main row
      expr = pmrow->GetEntry(entry_type, string);
  }
  else {
      // get the entry for the sub row
      string = pmrow->GetSubRowEntry(entry_type, sub_row_index);
  }

  return expr;
}

bool EVO_PatternMap::
RowEntryContainsExpr (int row_index) const
{
    PatternMapRow* pmrow =  GetRow(row_index);
    return (pmrow ? pmrow->EntryContainsExpr() : false);
}


//------------------------------------------------------------
// Set/Change the row entry to the entry_string. The
// entry string can contain a string or and expression. The
// row object is modified and the appropriate dirty/contains
// expr flags are set. The return value is the status, 
// status == 0 is OK, status non zero is an error (row_index does
//  not point to an existing row). This call can only be used to 
// modify the contents of an existing row (if creating a new 
// PatternMap call InsertRow to create the row).
//------------------------------------------------------------
int EVO_PatternMap::
ChangeRowEntry(int row_index,
		   EVP_PMSegEntryType entry_type, 
	           const char* entry_string)
{
  int status = -1;
  if (row_index < 0) return status;

  const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
  PatternMapRow* pmrow = pmrowptr.dref();
  if (pmrow == NULL) return status;


  pmrow->ChangeEntry(entry_type, entry_string, row_index);
  SetFlags(EVP_PMMapRowsDirty);

  return 0;
}


//**************************************************************************
// PatternMapSubRow Access methods
//**************************************************************************

//------------------------------------------------------------
// Returns the number of SubRows in this row.
//------------------------------------------------------------
int EVO_PatternMap::
GetNumSubRows(int row_index) const
{
  if (row_index < 0) return 0;

  PatternMapRow* pmrow = ((EVO_PatternMap*)this)->GetRow(row_index);
  if (pmrow == NULL) return 0;

  int num_sub_rows = 0;
  if (pmrow->GetParentPatternMap() != this && pmrow->RowHidden())
      return 0;

  return pmrow->GetNumSubRows();
}

//------------------------------------------------------------
// Add an Empty SubRow at the specified index. If the index
// is -1, the SubRow will be apended to the end of the list.
// The return value is the index where the SubRow was created.
//------------------------------------------------------------
int EVO_PatternMap::
InsertSubRow(int row_index, int sub_row_index)
{
  if (row_index < 0) return -1;

  PatternMapRow* pmrow = GetRow(row_index);
  if (pmrow == NULL) return -1;

  return pmrow->InsertSubRow(sub_row_index);
}

//------------------------------------------------------------
// Remove the specified SubRow form the row.
//------------------------------------------------------------
void EVO_PatternMap::
DeleteSubRow(int row_index, int sub_row_index)
{
  if (row_index < 0) return;

  PatternMapRow* pmrow = GetRow(row_index);
  if (pmrow == NULL) return;

  pmrow->DeleteSubRow(sub_row_index);
}

//------------------------------------------------------------
// Set/Change the SubRow entry to the entry_string.
// The return value is the status, status == 0 is OK, status 
// non zero is an error (row_index does  not point to an existing row). 
// This call can only be used to  modify the contents of an existing row 
// (if creating a new  PatternMap call InsertRow to create the row).
//------------------------------------------------------------
int EVO_PatternMap::
ChangeSubRowEntry(int row_index,
		   EVP_PMSegEntryType entry_type, 
		   const char* entry_string, 
		   int sub_row_index)
{
  int status = -1;
  if (row_index < 0) return status;

  PatternMapRow* pmrow = GetRow(row_index);
  if (pmrow == NULL) return status;
  
  if (sub_row_index < 0)
      pmrow->ChangeEntry(entry_type, entry_string, row_index);
  else
      pmrow->ChangeSubRowEntry(entry_type, entry_string, sub_row_index);
  
  SetFlags(EVP_PMMapRowsDirty);
  
  return 0;
}





//------------------------------------------------------------
// This method removes the PatternLV from the ResolvedLV at
// the specified row and index. It also sets the dirty system
// to force a rebind of this pattern the next execution. This
// method is called by the TIPattern destructor.
//------------------------------------------------------------
void EVO_PatternMap::
UnBindPatternObj(int row_index)
{
  PatternMapRow* pmrow =  GetRow(row_index);
  if (pmrow == NULL) return;

  pmrow->SetResolvedPattern(NULL, false);

  // update the dirty flags to make a bind happen
  SetRowDirty(EVP_PMFileName, row_index);

}

//------------------------------------------------------------
// Insert a row at the specified row index the PatternMap object.
// If row_index == -1, the row will be added to the end of the Object.
// The row will contain the patern name, and the pattern group initially.
// The FileName, EvoPath, EpfPath are defaulted to NULL, these fields
// only need to be set if the default are not setup. Use the SetEntry
// Method to modify the fields of this row.
//------------------------------------------------------------
int EVO_PatternMap::
InsertRow(int row_index, 
          const char* patname, 
          const EVO_PatSetup* pat_setup)
{
  if (row_index == -1)
    row_index = Rows.LargestDefined() +1;
  else
    Rows.Skootch(row_index);
  
  Rows[row_index] = new(BASE_SHMINFO) PatternMapRow(this, patname, pat_setup);

  /*
    UDIG help - the incremental flag was removed from the API, but I believe this should still
    be used so we can check for DuplicatePattern objects in the PatternMap when a new row is
    added.  This should be added back and the API updated to pass the incremental flag.

 if (incremental && patname != NULL)
    {
      // check for duplicate pattern, and process duplicates if found
      int status = ProcessDuplicatePattern(row_index);
    }
  */

  SetFlags(EVP_PMMapRowsDirty);
  return row_index;
}

//------------------------------------------------------------
// return the index of the row pointed to by the specified
// shmptr. If the row is not found -1 will be returned.
//------------------------------------------------------------
int EVO_PatternMap::
FindRow (const BaseSharedShmP<PatternMapRow>& rowptr)
{
  int index = -1;
  int num_rows = GetNumRows();
  int found = FALSE;
  for (int row_index = 0; row_index < num_rows && found == FALSE; row_index++)
    {
      BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
      if (pmrowptr == rowptr)
	{
	  found = TRUE;
	  index = row_index;
	}
    }
  
  return index;
}


//------------------------------------------------------------
// return the index of the firest row which contains the specified
// parent. If the row is not found -1 will be returned.
//------------------------------------------------------------
int EVO_PatternMap::
FindRow (EVO_PatternMap* parent)
{
  int index = -1;
  int num_rows = GetNumRows();
  int found = FALSE;
  for (int row_index = 0; row_index < num_rows && found == FALSE; row_index++)
    {
      BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
      PatternMapRow* pmrow = pmrowptr.dref();
      if (pmrow->GetParentPatternMap() == parent)
	{
	  found = TRUE;
	  index = row_index;
	}
    }
  
  return index;
}





//------------------------------------------------------------
// Removes the specified row from the PatternMap object.
//------------------------------------------------------------
void EVO_PatternMap::
DeleteRow(int row_index)
  
{
  if (row_index < 0) return;

  // check to see if the pattern map has inheritted dupicate rows
  // if so, cause them to be marked dirty (TRUE) so a remap will happen.
  int status = ProcessDuplicatePattern(row_index, TRUE);

  BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
  PatternMapRow* pmrow = pmrowptr.dref();
  if (pmrow == NULL) return;
  pmrow->UnhideRow();

  // update the derived maps (remove the row in the derived maps also);
  // PAR UDIG DEPRECATED
  //int num_derived_maps = DerivedPatternMaps.LargestDefined() +1;
  //for (int dmi = 0; dmi < num_derived_maps; dmi++)
  //  {
  //    BaseSymbolShmP<EVO_PatternMap>& pmapptr = DerivedPatternMaps[dmi];
  //    EVO_PatternMap* derived_pmap = pmapptr.dref();
  //    if (derived_pmap != NULL)
  //  {
  //    int derived_row_index = derived_pmap->FindRow(pmrowptr);
  //    if (derived_row_index >= 0)
  //      derived_pmap->DeleteRow(derived_row_index);
  //  }
  //  }


  Rows.Squeeze(row_index);

  EVO_PatternMap* row_parent = pmrow->GetParentPatternMap();
  if (row_parent == this)
    delete pmrow;
  else
    {
      // remove this parent from the BasePatternMaps array none of
      // the existing rows have this parent PatternMap.
      UpdateBasePatternMaps(row_parent);
    }
  RebuildAliasMapsFromPatterns(); // we modified the pattern list, so regenerate the per-pin alias maps
}

//
// Get the pattern setup object associated with the row
const EVO_PatSetup* EVO_PatternMap::
GetPatSetup(int row_index) const
{
    const EVO_PatSetup* rval = NULL;
    if (row_index >= 0 && row_index <= Rows.LargestDefined()) 
    {
        const PatternMapRow* pmrow = Rows[row_index].dref();
        rval = (pmrow == NULL) ? NULL : pmrow->GetPatSetup();
    }
    return rval;
}

bool PatternMapRow::
EntryContainsExpr()
{
    const char *dummy;
    bool rval = false;
    Expr *exprPtr = NULL;
    exprPtr = GetEntry( EVP_PMFileName, dummy);
    rval |= (exprPtr != NULL);
    exprPtr = GetEntry( EVP_PMFileName, dummy);
    rval |= (exprPtr != NULL);
    exprPtr = GetEntry( EVP_PMFileName, dummy);
    rval |= (exprPtr != NULL);
    return rval;
}

//************************************************************
// PatternMap Runtime methods
//************************************************************

//------------------------------------------------------------
// Returns The resolved path to the specified path / file. The
// path can be a relative path and can have environement variables.
// If the file does not exist NULL will be returned.
//------------------------------------------------------------
const char* EVO_PatternMap::
GetResolvedPath(const char* aio_load_from_file_path,
		const char* filename, 
		const char* ext, 
		const char* path,
		int   dir_only)
{
  if (filename == NULL || path == NULL) return NULL;

  char* complete_filename = NULL;
  if (dir_only == FALSE)
    {
      complete_filename = (char*)alloca(strlen(filename)+strlen(ext)+1);
      sprintf(complete_filename, "%s%s", filename, ext);
    }
  else
    {
      complete_filename = (char*)alloca(2);
      complete_filename[0] = '\0';
    }
  
  const char* default_path = aio_load_from_file_path;
  if (default_path == NULL || default_path[0] == '\0')
    default_path = GetAIODefaultPath();
  else
    default_path = dir_part(default_path);

  // create string for resolved path, FALSE, do not check to see if the file exists.
  const char* resolved_file_name = ResolveObjectFile(complete_filename, path, TRUE, default_path);
  return resolved_file_name;
}

//------------------------------------------------------------
// Returns the complete resolved path to the Evo File. This
// combines the DefaultPath with the specified file name /path
// to get the resolved file.
//------------------------------------------------------------
static const char *dot = ".";
const char* EVO_PatternMap::
GetEvoFilePath(const char* aio_load_from_file_path,
	       const char* filename, 
	       const char*& evo_path, 
	       int dir_only)
{
  if (evo_path == NULL)
    evo_path = dot;
  
  return GetResolvedPath(aio_load_from_file_path, filename, PatternLV::GetSrcExtS(), evo_path, dir_only);
}

//------------------------------------------------------------
// Returns the complete resolved path to the Epf File. This
// combines the DefaultPath with the specified file name /path
// to get the resolved file.
//------------------------------------------------------------
const char* EVO_PatternMap::
GetEpfFilePath(const char* aio_load_from_file_path,
	       const char* filename, 
	       const char*& epf_path, 
	       int dir_only)
{
  if (epf_path == NULL)
    epf_path = dot;
  
  return GetResolvedPath(aio_load_from_file_path, filename, PatternLV::GetExtS(), epf_path, dir_only);
}


//-------------------------------------------------------------------
// Check for pattern file errors in the specified PatternMapRow.
// The return status is 0 is there is no error, status 1 is a warning
// status -1 is an error.
//-------------------------------------------------------------------
int EVO_PatternMap::
CheckPattern(int check_from_bind,
	     int recheck,
	     PatternMapRow* pmrow,
	     int row_index,
	     const char*& filename,
	     const char*& evo_path,
	     const char*& epf_path,
	     const char*& pgname)
{
  int status = 0;
  if (check_from_bind == FALSE || pmrow->FlagSet(EVP_PMRowDislayedErr) == 0)
    {
      EVO_PatternMap* row_pm = pmrow->GetParentPatternMap();
      const EVO_PatSetup* patsetup = pmrow->GetPatSetup();
      if (patsetup == NULL) return false;

      const char* aio_load_from_file = patsetup->GetAioLoadFromFile();
  
      // Get the filename from the object, if the object contains an expression
      // get the expression from the PatternMapRow method, otherwise read the
      // string from the PatternMapRow (this is faster).
      Expr* filename_expr = pmrow->GetEntry(EVP_PMFileName, filename);
      if (pmrow->FlagSet(EVP_PMRowFileNameExpr) == TRUE) {
	  // file name is an expression
	  Expr* filename_exr = pmrow->GetEntry(EVP_PMFileName, filename);
	  if (filename_exr)
	      filename = filename_exr->GetValue(NATURAL_FORMAT);
      }
      
      // Support the old syntax, if the file name is NULL make the filename be the same as
      // the pattern name. Note: this syntax is only being supported on the first segment
      // for compatability with the old object.

      if (filename == NULL || filename[0] == '\0')
	filename = pmrow->GetPatternName();
      
      if (filename == NULL)
	{
	  if (row_pm != this)
	    {
	      const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
	      row_index = row_pm->FindRow(pmrowptr);
	    }

	  DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Namespace %s, has missing a FileName "
		       "at row %d.", GetNamespace().c_str(), row_index);
	  
	  // file errors have been processed for this entry
	  if (check_from_bind == FALSE)
	    pmrow->SetFlags(EVP_PMRowDislayedErr);
	  return -1;
	}
      
      
      // Get the Evo Path from the object, if the object contains an expression
      // get the expression from the PatternMapRow method, otherwise read the
      // string from the PatternMapRow (this is faster).
      Expr* evo_path_expr = pmrow->GetEntry(EVP_PMEvoPath, evo_path);
      if (pmrow->FlagSet(EVP_PMRowSrcPathExpr) == TRUE) 	{
	  // evo path is an expression
	  Expr* evo_path_exr = pmrow->GetEntry(EVP_PMEvoPath, evo_path);
	  if (evo_path_exr)
	      evo_path = evo_path_exr->GetValue(NATURAL_FORMAT);
      }
      if (evo_path == NULL || evo_path[0] == '\0')
	{
	  evo_path = pmrow->GetPatSetup()->GetDefaultSourcePath();
	}
      
  
      // Get the Epf Path from the object, if the object contains an expression
      // get the expression from the PatternMapRow method, otherwise read the
      // string from the PatternMapRow (this is faster).
      Expr* evf_path_expr = pmrow->GetEntry(EVP_PMEpfPath, epf_path);
      if (pmrow->FlagSet(EVP_PMRowBinaryPathExpr) == TRUE) {
	  //epf path is an expression
	  Expr* epf_path_exr = pmrow->GetEntry(EVP_PMEpfPath, epf_path);
	  if (epf_path_exr)
	      epf_path = epf_path_exr->GetValue(NATURAL_FORMAT);
      }
      if (epf_path == NULL || epf_path[0] == '\0')
	{
	  epf_path = pmrow->GetPatSetup()->GetDefaultBinaryPath();
	}
      
  
      if (pmrow->FlagSet(EVP_PMRowCheckFileErr))
	{

	  // check to see if the pattern is a newly created pattern object, in this
	  // case there will be no epf file to find.
	  int created_new_pat = FALSE;
	  const char* tipat_name = pmrow->GetPatternName();
	  EVO_TIPattern* tipat = (EVO_TIPattern *)TR_FindSymbol(tipat_name);
	  if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN)
	    {
	      // tipattern already exists, now check to see if the PatternLV exists
	      // and is an overlayed PatternLV or not.
		PatternLV* resolved_lv = tipat->GetGenericPatternLVI();
		if (tipat->GetNewPatternFlag() == true || (resolved_lv != NULL && resolved_lv->OverlayedPatternLV()))
		created_new_pat = TRUE;
		
	    }

	  
	  // entry is not from a new pattern check for existance of epf file.
	  if (created_new_pat == FALSE)
	    {

	      // get the resolved path to the files
		const char* resolved_evo_path = row_pm->GetEvoFilePath(aio_load_from_file, filename, evo_path, FALSE);
		const char* resolved_epf_path = row_pm->GetEpfFilePath(aio_load_from_file, filename, epf_path, FALSE);
      
	      // Check to make sure the epf file exists
	      if (resolved_epf_path == NULL)
		{
		  const char* patname = pmrow->GetPatternName();
		  
		  // file does not exist, check for the directory
		  resolved_epf_path = GetEpfFilePath(aio_load_from_file, filename, epf_path, TRUE);
		  if (resolved_epf_path == NULL)
		    {
		      if (row_pm != this)
			{
			  // the the PatternMap name of the map that was inherited to get this entry, also
			  // get the row_index in that pattern map ???
			  const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
			  row_index = row_pm->FindRow(pmrowptr);
			}
		      
		      // epf directory does not exist
		      DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Error in Namespace %s, " 
				   "unable to bind Pattern %s to file %s/%s,  directory '%s' "
				   "does not exist", EV_NS(row_pm->GetNamespace().c_str()), EV_NS(patname), epf_path, EV_NS(filename), epf_path);
		    }
		  else
		    {
		      if (row_pm != this)
			{
			  // the the PatternMap name of the map that was inherited to get this entry, also
			  // get the row_index in that pattern map ???
			  // the the PatternMap name of the map that was inherited to get this entry, also
			  // get the row_index in that pattern map ???
			  const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
			  row_index = row_pm->FindRow(pmrowptr);
			}
		      
		      
		      // epf file does not exist
		      DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Error in Namespace %s,"
				   "unable to bind Pattern %s to file %s/%s%s, file does not exist "
				   , EV_NS(row_pm->GetNamespace().c_str()), EV_NS(patname), epf_path, EV_NS(filename), PatternLV::GetExtS());
		    }
		  
		  // file errors have been processed for this entry
		  if (check_from_bind == FALSE)
		    pmrow->SetFlags(EVP_PMRowDislayedErr);
		  return -1;
		}
	      
	      // check for a LOCK file, if found ignore this pattern file and give an error message
	      const char* lock_epf_path = GetResolvedPath(aio_load_from_file, filename, ".LOCK", epf_path, FALSE);
	      if (lock_epf_path != NULL)
		{
		  const char* patname = pmrow->GetPatternName();
		  
		  // lock file exists
		  DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Error in Namespace %s,"
			       "unable to bind Pattern %s to file %s/%s%s, the pattern compile was incomplete. "
			       "Delete the file %s/%s.LOCK if present, correct any errors, and re-compile."
			       , EV_NS(row_pm->GetNamespace().c_str()), EV_NS(patname), epf_path, EV_NS(filename),                      
                               epf_path, EV_NS(filename), PatternLV::GetExtS());
		  
		  // file errors have been processed for this entry
		  if (check_from_bind == FALSE)
		    pmrow->SetFlags(EVP_PMRowDislayedErr);
		  return -1;
		}

	  
	      // check for a .epf.LOCK file, if found ignore this pattern file and give an error message
	      // This style of LOCK file is created by the flexfile software when files are created/updated
	      // at envision runtime. This check is for historical purposes the flexfile LOCK is being
	      // modified to be the same as the epf LOCK
	      const char* flex_lock_epf_path = GetResolvedPath(aio_load_from_file, filename, ".upf.LOCK", epf_path, FALSE);
	      if (flex_lock_epf_path != NULL)
		{
		  const char* patname = pmrow->GetPatternName();
		  
		  // lock file exists
		  DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Error in Namespace %s,"
			       "unable to bind Pattern %s to file %s/%s%s, the pattern compile was incomplete. "
			       "Delete the file %s/%s%s.LOCK if present, correct any errors, and re-compile."
			       , EV_NS(row_pm->GetNamespace().c_str()), EV_NS(patname), epf_path, EV_NS(filename), PatternLV::GetExtS(),
			       epf_path, EV_NS(filename), PatternLV::GetExtS());
		  
		  // file errors have been processed for this entry
		  if (check_from_bind == FALSE)
		    pmrow->SetFlags(EVP_PMRowDislayedErr);
		  return -1;
		}
	      

	      // check the date/time stamp, warn users about files to recompile
	      //int date_time_errors = FALSE;
	      if (resolved_epf_path && resolved_evo_path)
		{
		  struct stat cache_buf, ascii_buf;
		  time_t cache_time_stamp = 0;
		  time_t ascii_time_stamp = 0;
		  
		  if (stat(resolved_epf_path, &cache_buf) != -1)
		    cache_time_stamp = cache_buf.st_mtime;
		  
		  if (stat(resolved_evo_path, &ascii_buf) != -1)
		    ascii_time_stamp = ascii_buf.st_mtime;
		  
		  if (cache_time_stamp < ascii_time_stamp)
		    {
		      
		      DisplayError(ERR_CONTINUE,__FILE__,__LINE__, " Pattern source file %s is newer than the "
				   "binary file %s. The binary file will be loaded",
				   EV_NS(resolved_evo_path), EV_NS(resolved_epf_path));
		      //date_time_errors = TRUE;
		      status = 1;
		    }
		}
	      
	    }
	}
      
      
      // file errors have been checked for this entry and there are no errors
      pmrow->ResetFlags(EVP_PMRowCheckFileErr);
      
    }
  
  if (check_from_bind && pmrow->FlagSet(EVP_PMRowDislayedErr))
    // there was a error on this row reported by the check, set status to 
    // abort bind of this pattern.
    status = -1;
  
  // re-enable checking displaying the errors the next bind that happens
  if (recheck)
    pmrow->ResetFlags(EVP_PMRowDislayedErr);
  
  return status;
}

//------------------------------------------------------------
// Create the MixedSignal PatternLVs that are needed for the specified
// TIPattern. 
//------------------------------------------------------------
bool  EVO_PatternMap::
CreateMixedSignalPatterns (EVO_TIPattern* tipat, 
			   EV_PatternType& pattern_type,
                           bool& displayedErrorMsg)
{
  PatternLV* patlv = NULL;
  EV_Cpgid cpgid = GetCpgid();
  return tipat->CreateGenericLoadVariations(pattern_type, cpgid, displayedErrorMsg);
}
  
// ------------------------------------------------------------
// Binds the Pattern for the specified segment. This method first
// Checks the segment files for validity (if not already done), 
// then checks to see if a rebind is needed. The return status
// will be 0 on success, and non zero if the pattern cannot be
// bound.
//------------------------------------------------------------
int EVO_PatternMap::
BindPattern(PatternMapRow* pmrow, 
	    int row_index,
	    int recheck_error,
	    EVO_TIPattern*& tipat)
{
  // check to see if there are any file errors in this segment
  const char* filename = NULL;
  const char* evo_path = NULL;
  const char* epf_path = NULL;
  const char* pgname = NULL;
  int remap_pattern = FALSE;
  
  int status = CheckPattern(TRUE, recheck_error, pmrow, row_index,
			    filename, evo_path, epf_path, pgname);
  if (status < 0)
    return status;

  const EVO_PatSetup* patsetup = pmrow->GetPatSetup();
  if (patsetup == NULL) return false;
  const char* aio_load_from_file = patsetup->GetAioLoadFromFile();
  
  if (pmrow->FlagSet(EVP_PMRowDislayedBindErr | EVP_PMRowDislayedCorruptFileErr) == FALSE)
    {
      // see if the TIPattern object has been created 
      const char* tipat_name = pmrow->GetPatternName();
      tipat = (EVO_TIPattern *)TR_FindSymbol(tipat_name);
      
      EVO_PatternMap* row_pm = pmrow->GetParentPatternMap();
      EVO_TIPattern* resolved_pat =  pmrow->GetResolvedPattern();
      if ((resolved_pat == NULL)  || (tipat == NULL) || (tipat->GetType() == EV_NULL_SYMBOL) || (tipat->GetNewPatternFlag() == true))
	{
	  // this is the first time this entry has been mapped, check to see if the
	  // TIPattern object exists.
	  if (tipat == NULL || tipat->GetType() ==  EV_NULL_SYMBOL)
	    {
	      // nead to create the TIPattern object
	      tipat = new(BASE_SHARED_SHMINFO) EVO_TIPattern(tipat_name);
	      
	      // update BaseSymbol aio paths etc. I don't know if this is still
	      // needed, maybe delete this later if not required.
	      tipat->PutAioLoadFromFile(aio_load_from_file);
	      tipat->PutAioPathEvc(epf_path);
	      tipat->PutAioPathName(evo_path);
	      tipat->EnableErrorLog();

	      if (pmrow->FlagSet(EVP_PMRowTemporary))
		// make this pattern be a temporary pattern file, it will not be saved in the 
		// pattern map when the program is saved.
		tipat->Status_Reserved();
	    }
	  else
	    {
	      if (tipat->GetType() != EV_TI_PATTERN)
	        {
		  // symbol exists and is not a TIPattern
	          DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Pattern %s in Namespace %s "
			       "could not be created because it already exists as a non-"
			       "pattern object", EV_NS(tipat_name), EV_NS(row_pm->GetNamespace().c_str()));
		  
	          pmrow->SetResolvedPattern(NULL, false);

		  // file errors have been processed for this entry
	          if (recheck_error == FALSE)
		      pmrow->SetFlags(EVP_PMRowDislayedBindErr);
	          return -1;
	        }
	      else
		 {
		  // TIPattern exists - make sure we have the original path set up.
                  const char* pname = tipat->GetEpfPathName();
		  tipat->SetEpfPathName(pname);

		  EV_Cpgid cpgid = tipat->GetCpgid();
		  const EVO_PatSetup* patsetup = pmrow->GetPatSetup();
		  if (patsetup == NULL) {
		      return -1;
		  }
		  
		  EV_Cpgid ps_cpgid = patsetup->GetCpgid();
		  if (cpgid != ps_cpgid) {
		      EVP_PatternGroup* pg = cpgid.GetPatternGroup();
		      if (pg == NULL) return -1;
		      
		      std::string ns = pg->GetDisplayName();
		      DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Pattern %s in Namespace %s "
				   "could not be created, the pattern already exists in Namespace %s"
				   , EV_NS(tipat_name), EV_NS(row_pm->GetNamespace().c_str()), EV_NS(ns.c_str()));
		      
		      pmrow->SetResolvedPattern(NULL, false);
		      
		      // file errors have been processed for this entry, flag this as a corrupt file error
		      if (recheck_error == FALSE)
			  pmrow->SetFlags(EVP_PMRowDislayedBindErr);
		      return -1;
		  }

		  // TIPattern exists, but this pattern has not been resolved yet. Check to
		  // see if this is a duplicate pattern give error or hide.
		  status = ProcessDuplicatePattern(row_index);
		  if (status < 1) return status;

		  // pattern is either is a new local pattern and was previously mapped to an
		  // inheritted pattern map. Need to now remap the pattern to the
		  // local pattern map pattern.
		  remap_pattern = TRUE;

		  // Get the PatternLV that is currently mapped for this pattern.
		  resolved_pat = pmrow->GetResolvedPattern();
		  bool overlayed_pattern = false;
		  if (resolved_pat && resolved_pat->GetType() == EV_TI_PATTERN) {
		      PatternLV* patlv = resolved_pat->GetGenericPatternLV(0);
		      if (patlv != NULL)
			  overlayed_pattern = patlv->OverlayedPatternLV();
		  }
	      if (resolved_pat == NULL || overlayed_pattern || (resolved_pat !=NULL && resolved_pat->GetType() == EV_NULL_SYMBOL))
		    // this segment has not been created yet, or this segment was created via clone/create and
		    // has not bee resolved yet
		    remap_pattern = FALSE;
		  status = 0;
   		}
	    }
	  // remap_pattern will be false if the pattern that is being created is
	  // a new pattern, it does not exist in shared memory yet.
	 if (remap_pattern == FALSE)
	   {
	     // This is the initial binding of this pattern, either the pattern does not exist yet
             // or it was created online.
	     EV_PatternType pattern_type (UTL_LOGIC_PAT, EVP_DigitalId(0), EVP_ExecuteSource);
	     PatternLV* patlv = tipat->GetGenericPatternLVI(0);
	     
	     // check special case, PatternLV exist but has not been mapped yet, this will happen when
	     // a pattern is cloned. In this case we want to keep the existing patternlv, and just
	     // set the Resolved pointer in the PatternMap.
	     if (patlv != NULL)
	       {
		 // the pattern was created online just set the ResolvedPattern.
		   pmrow->SetResolvedPattern(tipat, true);
	       }
	     else
	       {
		  // pattern object is a new pattern
		  tipat->SetFileNames (filename, evo_path, epf_path, NULL);
		  tipat->EnableFlexFileSharing();

		  char* dmsd_aliasmap_name = NULL;
		  status = tipat->Initialize(dmsd_aliasmap_name, NULL);

		 if (status != 0)
		   {
		     
		     //Notify Thread Object about existence of the TIPattern, This is done
		     //because the thread initially contains a NULL_SYMBOL, when the TIPattern
		     // object destructs, it creates a new NULL_SYMBOL and then trys to replace
		     // it in the Thread, but since the thread contains NULL_SYMBOLs it cannot
		     // be replaced. Thus the thread ends up with a non-existant NULL_SYMBOL.
		     // To fix this we are first calling CheckNullReplace to replace the NULL_SYMBOL
		     // in the thread with the tipat, then when the tipat destructs, it will 
		     // replace itself in the thread with the new NULL_SYMBOL.
		     tipat->CheckNullReplace(TRUE);
		     
		     // error message is display by the Initialize method 
		     tipat->Destruct(true);
		     tipat = NULL;
		     pmrow->SetResolvedPattern(NULL, false);
		     
		     // file errors have been processed for this entry, flag this as a corrupt file error
		     if (recheck_error == FALSE)
			 pmrow->SetFlags(EVP_PMRowDislayedCorruptFileErr);
		     return -2;
		   }

                 
                 // UDIG temp way to handle MixedSignal patterns differently for DigitalPatterns
                 bool displayErrMsg = false;
                 bool cstatus = CreateMixedSignalPatterns(tipat, pattern_type, displayErrMsg);

		 if (cstatus == false)
		   {
                       if (displayErrMsg == false) 
                           DisplayError(ERR_EVERROR, __FILE__, __LINE__, "Pattern %s in Namespace %s "
                                        "could not be created, could not create the Pattern object"
                                        , EV_NS(tipat_name), EV_NS(row_pm->GetNamespace().c_str()));

                        tipat->CheckNullReplace(TRUE);
                       
                        tipat->Destruct(true);
                        tipat = NULL;
                        pmrow->SetResolvedPattern(NULL, false);

                        // file errors have been processed for this entry, flag this as a corrupt file error
                        if (recheck_error == FALSE)
                            pmrow->SetFlags(EVP_PMRowDislayedCorruptFileErr);
                        return -2;
                    }
		 if (tipat->FlexFileShared())
		   {
		     EVf_FlexFile *fileptr = tipat->GetSharedFlexFile();
		     if (fileptr != NULL)
		       {
			 fileptr->CloseFile();                           // close the file for now, reopen to page
			 delete fileptr;                                 // in block data to the work space.
		       }
		    tipat->DisableFlexFileSharing ();
		   }
                    // set the resolved patternlv object
		 pmrow->SetResolvedPattern(tipat, true);
                }
	   }
	}
      else
	remap_pattern = TRUE;

      if (remap_pattern)
	{
	  
	  // check to see if any of the files dirty and need to be reloaded
	  if (resolved_pat->PatternDirty() && resolved_pat->Is_Reserved() == FALSE) 
	    {
		
	      if (LtxSoftwareUnitTest == false && DisplayError(YES_NO,  __FILE__, __LINE__,
							       "Pattern, %s, is being "
							       "reloaded from disk. This operation will cause "
							       "the incremental changes to be lost.  Re-load pattern and discard "
							       "the incremental changes?", EV_NS(tipat->GetName())) != 1)
		  
		  // User aborted bind on the pattern
		return 0;
	    }

	    pgname = GetDefaultPatternGroup();
            std::string pg_name(pgname);
            resolved_pat->RemapPattern(evo_path, epf_path, filename, pg_name.c_str(), 0);
	  
	  // set the resolved patternlv object
	  pmrow->SetResolvedPattern(resolved_pat, true);
	}      
    }
  else
    {
      // this bind is after the initial error was displayed, if the file was corrput
      // we need to pass that status back to BindPattern so it can remove the bad
      // TIPattern, and replace it with a NULL symbol. This is being done to handle an
      // issue where multi-segment patterns have an error in one of the segments. At the
      // end of the bind we want to make sure the Thread contains a NullSymbol, this is
      // so the bad segment does not affect the threads SegmentSet. By keeping the
      // NullSymbol, the Thread will keep the pattern name (if the thread contained
      // TIPattern objects for these "bad" patterns the SetCell would error for patterns
      // which contained different SegmentSets, and that entry in the thread would
      // lose the pattern name) and thus the problem can be corrected by recompiling 
      // the pattern and rebinding it.
      // Null
    if (pmrow->FlagSet(EVP_PMRowDislayedCorruptFileErr))
      status = -2;
    else
      status = -1;
    }
  // re-enable checking displaying the errors the next bind that happens
  if (recheck_error)
    pmrow->ResetFlags(EVP_PMRowDislayedBindErr | EVP_PMRowDislayedCorruptFileErr);

  return status;
}

//------------------------------------------------------------
// Check the PatternMap object to see if any rows/segments are
// dirty and need to be rebound. If dirty calls BindPatterns
// to bind all the dirty PatternMap rows/segments. The final_bind
// parameter will set a flag that causes error conditions to
// be rechecked the next execution of BindPatterns. Returns
// the number of patterns that had errors.
//------------------------------------------------------------
int EVO_PatternMap::
CheckAndBindPatterns(int final_bind)
{
  std::string msg;
  return CheckAndBindPatterns(final_bind, msg);
}
  
int EVO_PatternMap::CheckAndBindPatterns(int final_bind, std::string &msg)
{
  int num_errors = 0;

	// This loop is needed to look for PatternMap row expressions that changed during run-time
  if (final_bind && FlagSet(EVP_PMMapRowsExpr))
    {
      int nrows = GetNumRows();
      for (int row = 0; row < nrows; row++)
        {
          PatternMapRow* pmrow = GetRow(row);
          if ((pmrow != NULL) && (pmrow -> CheckForExprValueChange()))
            SetFlags(EVP_PMMapRowsDirty);
        }
    }


  if (FlagSet(EVP_PMMapDirty))
      num_errors = BindPatterns(final_bind, msg);

  // During final bind we want to check for Dsp references that may still be 
  // in conflict.  We don't want those patterns to load that have conflicts.
  if (FlagSet(EVP_PMapBadDspRef) && (final_bind == true)) {
      char name_list[262144];
      name_list[0] = '\0';
      bool conflict = false;
      int num_rows = GetNumRows();
      for (int row_index = 0 ; row_index < num_rows; row_index++) {
	  PatternMapRow* pmrow =  GetRow(row_index);
	  EVO_TIPattern* resolved_pat = pmrow->GetResolvedPattern();
	  if (resolved_pat != NULL && resolved_pat->GetType() == EV_TI_PATTERN) {
	      int num_domains = resolved_pat->GetNumDomains();
	      for (int domain_index = 0; domain_index < num_domains; domain_index++) {
		  PatternLV* patlv = resolved_pat->GetGenericPatternLVI(domain_index);
		  if (patlv != NULL) {
		      EVP_DspSupportData* dsp_support_data = patlv->GetDspSupportData(); 
		      if ((dsp_support_data != NULL) && (dsp_support_data->GetDspConflictFlag() == true)) {
			  patlv->ResetLoaderStatus(EVP_StaleUI);  // pattern won't load now
			  const char* pat_name = patlv->GetName();
			  if (conflict) strcat(name_list, ", ");
			  strcat (name_list, pat_name);
			  conflict = true;
		      }
		  }
	      }
	  }
	  if (!conflict) 
	      ResetFlags(EVP_PMapBadDspRef);
	  else {
	      int len = strlen(name_list) + 256 ;
	      char msg_str[len];
	      sprintf (msg_str, "There are still errors "
		       "in the pattern map due to unresolved DSP Control References. "
		       "The following patterns containing DSP conflicts will not execute or load: %s.\n", name_list);
	      DisplayError(CONTINUE, __FILE__, __LINE__, msg_str);
	  }
      }
  }
  return num_errors;
}

//------------------------------------------------------------
// Dynamically binds the pattern names to the specifed pattern
// files / pattern groups. This method creates the TIPattern
// Object for the each row of the pattern map. The final_bind
// parameter will set a flag that causes error conditions to
// be rechecked the next execution, and to bind patterns map
// entries which contain expressions. Returns the number of 
// patterns that had errors.
//------------------------------------------------------------
int EVO_PatternMap::
BindPatterns(int final_bind, std::string &msg)
{
#if defined(PHASE_EXEC_LIB)
  // clear the directory cache, this is needed in case new files were added durring
  // the program execution (which is done by LogicVision).
    // PAR UDIG - logic vision no longer supported, still needed?
  ev_clear_file_cache();
#endif

#if defined(PHASE_EV_LIB)
    // PAR UDIG - PHASE_EV_LIB indicates that this call is coming from a tool, probably
    // pattern tool. But what is going to cause the update that exits the loop?
  EVD_SymbolLookup& digital_ids = EV_CURTP->Stage2()->GetDigitalIdLookup();
  int num_ids = 0;
  num_ids = digital_ids.IndexAllocated();
    while (num_ids == 0)
    {
    sleep(1);
    num_ids = digital_ids.IndexAllocated();
  }
#endif

  int num_errors = 0;
  int num_rows = GetNumRows();
  boolean defaults_dirty = FlagSet(EVP_PMMapDefaultsDirty);
  int num_patterns_bound = 0;
  int num_rows_bound = 0;
  int num_rows_dirty = 0;

  // enable caching for GCellid and EVPIdLookupTable to speed up
  // loading the PatRefReqTable data for the Pattern objects.
  EVP_GCellID::EnableCache();
  
  // enable caching for the GCellTable
  EVP_IDLookupTable* gcell_table = EVP_GCellID::GetGCellTable();
  gcell_table->EnableCache();
  // Create seg_info_struct to be used for checking new segment set
  ev_VSegmentInfo_struct seg_info_struct;
  boolean UpdateIDs = FALSE;

  int row_index = 0;
  for (row_index = 0; row_index < num_rows; row_index++)  {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
	
      PatternMapRow* pmrow =  GetRow(row_index);

      if (pmrow->FlagSet(EVP_PMRowDirtyMask) || defaults_dirty)  {
	  num_rows_dirty++;

	  // bind the row it does not contain expressions, or if 
	  // this is the final bind (the bind after the on load flow)
	  if (final_bind || pmrow->FlagSet(EVP_PMRowEntryExpr) == FALSE) {
	      EVO_TIPattern* tipat = NULL;
	      // Zap the seg_info_struct, before filling for next row
	      seg_info_struct.Clear();
	      int corrupt_file_error = FALSE;
	      
	      // bind the pattern if it does not contain expressions, or if
	      // this is the final bind (the bind after the on load flow)
	      int status = BindPattern(pmrow, row_index, final_bind, tipat);
	      if (status == -2) {
		  corrupt_file_error = TRUE;
		  pmrow->SetResolvedPattern(NULL, false);
	      }
	      if (status != 0)
		  num_errors++;
	      else  {
		  
		  tipat->UpdateTimeStamp(); // update with loaded file timestamp
		  
		  // Reset the dirty flag for the segment, it has been processed
		  // and does not need to be reprocessed until something is dirty.
		  pmrow->ResetFlags(EVP_PMRowDirtyMask);
	      }

	      if (!msg.empty()) { // msg for the patsetup tool
		  const char *name = pmrow->GetPatternName();
		  msg += (status == 0 ? "  Marked " : "  Failed to mark ");
		  msg += (name ? name : "");
		  msg += "\n";
	      }

	      // all the dirty segments for this row have been successfully bound
	      pmrow->ResetFlags(EVP_PMRowDirtyMask);
	      num_rows_bound++;

	      // if  patterns in this row was corrupt, destruct the TIPattern
	      // object. This is done so the NullSymbol will remain the Thread.
	      if (corrupt_file_error) {
		  if (tipat != NULL) {
		      //Notify Thread Object about existence of the TIPattern, This is done
		      //because the thread initially contains a NULL_SYMBOL, when the TIPattern
		      // object destructs, it creates a new NULL_SYMBOL and then trys to replace
		      // it in the Thread, but since the thread contains NULL_SYMBOLs it cannot
		      // be replaced. Thus the thread ends up with a non-existant NULL_SYMBOL.
		      // To fix this we are first calling CheckNullReplace to replace the NULL_SYMBOL
		      // in the thread with the tipat, then when the tipat destructs, it will 
		      // replace itself in the thread with the new NULL_SYMBOL.
		      tipat->CheckNullReplace(TRUE);
		      
		      // error message is display by the Initialize method 
		      tipat->Destruct();
		      tipat = NULL;
		  }
	      }
	      if (tipat != NULL)	{
		  
		  //Notify Thread Object about existence of the TIPattern, if this is the
		  //first time the pattern is created. For remapping the TIPattern object
		  //stays and RemapPattern is called, therefore the NULL_SYMBOLS do not have
		  //to be replaced.
		  BaseStatusObj* obj = tipat->GetAncestor(0);
		  if (obj != NULL && obj->GetType() == EV_NULL_SYMBOL)
		      tipat->CheckNullReplace(TRUE);

	      }
	  }
      }
  }

  if (num_rows_dirty == num_rows_bound)
      // all the dirty rows for this pattern map have been successfully bound
      ResetFlags(EVP_PMMapDirty);
  else
      ResetFlags(EVP_PMMapDefaultsDirty);
  
  // disable caching for GCellid and EVPIdLookupTable done with loading
  // the pattern objects.
  EVP_GCellID::DisableCache();
  
  // enable caching for the GCellTable
  gcell_table->DisableCache();
  
  Notify(EV_TEST_PROG, EV_TP_NT_PATTERNMAP);
  return num_errors;
}

//------------------------------------------------------------
// Set ExprIdToLocation array for the exprid specified, based
// on the row, segment, and entry type for the expression.
//------------------------------------------------------------
void EVO_PatternMap::
SetExprInfo( int exprid, 
	     Expr* expr, 
	     int row, 
	     int entry_type)
{
  int exprloc = CalculateExprLoc(row, entry_type);
  ExprIdToExprPtr[exprid] = expr;
  expr->SetParentLookupId(exprloc);
  SetFlags(EVP_PMMapRowsExpr);
}



//------------------------------------------------------------
// Display error message to the user
//------------------------------------------------------------
int  EVO_PatternMap::
DisplayError(enum Severity severity, 
	     const char *file, 
	     int line, 
	     const char *message, ...)
{
  // Insert the printf-style arguments into the message

  va_list var = {};

  //va_start(var, line);
  va_start(var,message);
  char assembledMsg[MAX_ERR_LEN];
  vsprintf(assembledMsg, message, var);
  va_end(var);
  
  // Send the message to the error tool
  return tr_error_handler(severity, PATTERN_MAP, ERR_TR, "ERROR_1_STR", 0,
			  file, line, assembledMsg);
}

//**************************************************************************
// PatternMap pattern management methods
//**************************************************************************


//------------------------------------------------------------
// Set the dirty flag for the specified entry, row, and segment index.
// This will force the pattern at the specified row/segment to 
// be rebound the next time CheckAndBindPatterns is called.
//------------------------------------------------------------
void  EVO_PatternMap::
RequestRemap(int row)
{
  SetRowDirty(EVP_PMFileName, row);
  PatternMapRow* pmrow = GetRow(row);
  if (pmrow != NULL) {
      EVO_TIPattern* tipat = pmrow->GetResolvedPattern();
      if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN)  {
	  tipat -> ChangeNotify();        // Notify Object refer this pattern
      } 
      pmrow->ResetFlags(EVP_PMRowDislayedBindErr | EVP_PMRowDislayedCorruptFileErr);
  } 
  Notify(EV_TEST_PROG, EV_TP_NT_PATTERNMAP);
}


//------------------------------------------------------------
// reset the dirty flag for the specified entry, row, and segment index.
// This make the pattern map object not do a rebind of the pattern, it
// will clear all dirty bits for the specified segment.
//------------------------------------------------------------
void  EVO_PatternMap::
ClearRemapFlag(int row_index)
{
    ResetRowDirty(EVP_PMFileName, row_index, FALSE);
  PatternMapRow* row = GetRow(row_index);
  if (row != NULL) {
      EVO_TIPattern* tipat = row->GetResolvedPattern();
      if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN)  {
	  tipat -> ChangeNotify();        // Notify Object refer this pattern
      } 
  } 
  Notify(EV_TEST_PROG, EV_TP_NT_PATTERNMAP);
}

//------------------------------------------------------------
// clears the dirty flag for all the patterns in the pattern map.
// After this call no patterns will be rebound the next call
// the CheckAndBindPatterns.
//------------------------------------------------------------
void  EVO_PatternMap::
ClearAllPatternsRemapFlags()
{
#if PHASE_EV_LIB
    WNQueue HoldNotify;       // allow UI only reveive a group of Notify 
#endif

  int num_rows = GetNumRows();
  for (int row_index = 0; row_index < num_rows; row_index++)  {
      PatternMapRow* pmrow =  GetRow(row_index);
      ResetRowDirty(EVP_PMFileName, row_index, TRUE);
      if (pmrow != NULL) {
	  EVO_TIPattern* tipat = pmrow->GetResolvedPattern();
	  if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN)  {
	      tipat -> ChangeNotify();        // Notify Object refer this pattern
	  } 
      }
  }

  Notify(EV_TEST_PROG, EV_TP_NT_PATTERNMAP);
}

//------------------------------------------------------------
// Returns TRUE if a remapping has been requested for this pattern
// object.
//------------------------------------------------------------
boolean EVO_PatternMap::
RemapRequested(int row_index) const
{
    PatternMapRow* pmrow =  GetRow(row_index);
    if (pmrow == NULL) return FALSE;

  return pmrow->FlagSet(EVP_PMRowDirtyMask);
}

//------------------------------------------------------------
void EVO_PatternMap::UpdateRemapFlagForTimeStamp(int row)
{
    PatternMapRow* pmrow =  GetRow(row);
    if (pmrow == NULL) return;

    EVO_TIPattern* tipat = pmrow->GetResolvedPattern();
    if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN)  {
        if (tipat && tipat->NewTimeStamp()) { // file has newer timestamp
            SetRowDirty(EVP_PMFileName, row);
            tipat->ChangeNotify(); // Notify Object refer this pattern
            Notify(EV_TEST_PROG, EV_TP_NT_PATTERNMAP);
        }
    }
}



void EVO_PatternMap::
DebugDump__vtl(FILE *file, unsigned int indent, const char*) const
{
    DebugDumpL (file, indent, NULL);
}
//-------------------------------------------------------------------------------------------------
// Print out debug information about the PatternMAp class
//-------------------------------------------------------------------------------------------------
void EVO_PatternMap::
DebugDumpL(FILE *file, unsigned int indent, const char*) const
{

  fprintf (file, "DebugDump of PatternMap '%s', \n", GetName());
  fprintf (file, "\n");
  // copy num default segments
  const char* def_pg = GetDefaultPatternGroup();
  
  fprintf (file, "%sDefault PatternGroup = %s\n", EV_NS(Indent(indent)), EV_NS(def_pg));

  int num_rows = GetNumRows();
  fprintf (file, "%sNum Rows = %d\n", EV_NS(Indent(indent)), num_rows);
  fprintf (file, "\n");
  
  for (int row_index = 0; row_index < num_rows; row_index++)
    {
      int inherited_row = false; //InheritedRow(row_index);
      PatternMapRow* pmap_row =  GetRow(row_index);
      if (inherited_row)
	{
	  EVO_PatternMap* parent_map = pmap_row->GetParentPatternMap();
	  const char* parent_name = parent_map->GetName();
	  fprintf (file, "%sPatternMapRow[%d] (InheritedFrom : %s) \n", EV_NS(Indent(indent)), row_index, parent_name);
	}
      else
	fprintf (file, "%sPatternMapRow[%d] \n", EV_NS(Indent(indent)), row_index);

      pmap_row->DebugDumpL(file, indent+1);
    }
  fprintf (file, "%sAliasMaps\n", EV_NS(Indent(indent)));
  for (int pin_idx = 0; pin_idx < m_aliasMaps.LargestDefined(); pin_idx++)
  {
      if (!m_aliasMaps[pin_idx].IsNull())
      {
          fprintf (file, "%sPin=%s, AliasMap=%s\n", EV_NS(Indent(indent)), 
                   EV_NS(EV_Pgid(pin_idx).GetName()), EV_NS(GetPinAliasMap (pin_idx)->GetName()));
      }
  }
}

//------------------------------------------------------------
// Call back from the expression when it changes. Used to mark
// the expression in the PatternMapRow dirty.
//------------------------------------------------------------
void EVO_PatternMap::
SetExprChange__vtl(const EVO_Status& exprstatus, const Expr *expr)
{

  if (exprstatus.IsChangeBitSet(EVO_Status::ChangedExprEquation))
      expr->GetValue();
  if (exprstatus.IsChangeBitSet(EVO_Status::ChangedExprValue))
    {
      // expression changed mark the row/segment dirty for the
      // expression that was modified.
      
      int expr_loc = expr->GetParentLookupId();
      
      // The expr_loc encodes the location of the expression using the 
      // following formula: loc = row * EVP_PMEntrysPerRow + EVP_PMEntryType;
      
      // Now get the row/segment and entry type back out of the location
      int locs_per_row = EVP_PMEntrysPerRow;
      int row_index = expr_loc / locs_per_row;
      int entry_type = expr_loc % EVP_PMEntrysPerRow;
      
      // mark the location dirty, cause Bind/Evaluate on next execution
      SetRowDirty(entry_type, row_index);
    }
}

//------------------------------------------------------------
// Set the dirty flag for the specified entry, row, and segment index.
// This will force the pattern at the specified row/segment to 
// be rebound the next time CheckAndBindPatterns is called.
//------------------------------------------------------------
void EVO_PatternMap::
SetRowDirty(int entry_type, int row_index)
  
{
  if (row_index < 0) return;

  BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
  PatternMapRow* pmrow = pmrowptr.dref();
  if (pmrow != NULL)
    pmrow->UpdateRowDirtyFlags(entry_type, TRUE, FALSE);
  
  SetFlags(EVP_PMMapRowsDirty);
}

//------------------------------------------------------------
// Reset the dirty flag for the specified entry, row, and segment index.
//------------------------------------------------------------
void EVO_PatternMap::
ResetRowDirty(int entry_type, int row, int clearing_all)
{
  if (row < 0) return;

  BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row];
  PatternMapRow* pmrow = pmrowptr.dref();
  if (pmrow != NULL)
    pmrow->UpdateRowDirtyFlags(entry_type, FALSE, clearing_all);
  
  if (clearing_all == FALSE)
    {
      int dirty = FALSE;
      dirty = pmrow->FlagSet(EVP_PMRowDirtyMask);

      // all of the segments are not dirty, clear the seg dirty bit from the row also.
      if (dirty == FALSE)
	pmrow->ResetFlags(EVP_PMRowDirty);
    }
}

//------------------------------------------------------------
// Returns a pointer to the PatternMapRow for the specifed index.
// If the row does not exist NULL is returned.
//------------------------------------------------------------
PatternMapRow* EVO_PatternMap::
GetRow(int row_index) const
  
{
  PatternMapRow* pmrow = NULL;
  if (row_index >= 0 && row_index <= Rows.LargestDefined())
  {
      const BaseSharedShmP<PatternMapRow>& pmrowptr = Rows[row_index];
      pmrow = pmrowptr.dref();
  }
  return pmrow;
}

//------------------------------------------------------------
// Remove the entry for the specified base_map from the 
// BasePatternMap array for this object (this map no longer
// contains any inherited rows from the base_map).
//------------------------------------------------------------
void EVO_PatternMap::
RemoveBaseMapEntry(EVO_PatternMap* base_pmap)
{
  // remove the BasePatternMap entry for the source rows parent
  int num_base_maps = BasePatternMaps.LargestDefined() +1;
  int found = FALSE;
  for (int bmi = 0; bmi < num_base_maps && found == FALSE; bmi++)
    {
      BaseSymbolShmP<EVO_PatternMap>& pmapptr = BasePatternMaps[bmi];
      EVO_PatternMap* pmap = pmapptr.dref();
      if (pmap == base_pmap)
	{
	  BasePatternMaps.Squeeze(bmi);
	  found = TRUE;
	}
    }
}

  
//------------------------------------------------------------
// Update the contents of the BasePatternMaps array if the
// specified base_pmap is not used in this PatternMap any more.
// This is called when a row is deleted, or rows are made
// local.
//------------------------------------------------------------
void  EVO_PatternMap::
UpdateBasePatternMaps(EVO_PatternMap* base_pmap)
{
  // update the BasePatternMaps array if needed, check to see if any
  // other rows in this pattern map have the same source parent
  int srow = FindRow(base_pmap);
  if (srow == -1)
    {
      RemoveBaseMapEntry(base_pmap);
    }
}

std::string EVO_PatternMap::
GetNamespace()
{
    // the pattern map is called Namespace__pm, so to get the namespace we just have
    // to strip off the last 4 characters.
    std::string rval = EV_NS(GetName());
    rval = rval.substr (0, rval.size()-4);
    return rval;
}




// PAR UDIG - this code has been superceded by code in the pattern group
// remove it once that code has been validated.


//
// Set the alias map on the pin. If there was already an alias map
// set for that pin and it does not match the new alias map then
// return false.
bool EVO_PatternMap::
SetPinAliasMap (EV_Pgid pin, UNO_AliasMap* newAliasMap)
{
    bool rval = true;

    const UNO_AliasMap* oldAliasMap = GetPinAliasMap(pin);
    if (oldAliasMap != NULL && oldAliasMap != newAliasMap)
        rval = false; // alias map was not consistent with pre-existing map

    if (newAliasMap)
        m_aliasMaps[pin] = newAliasMap;
    return rval;
}

//
// Get the alias map for a pin. If there is no alias map defined for
// the pin, return the default alias map.
const UNO_AliasMap *EVO_PatternMap::
GetPinAliasMap (EV_Pgid pin) const // get the alias map for the given pin
{
    const UNO_AliasMap *rval = m_aliasMaps[pin].dref();
    return rval;
}

bool EVO_PatternMap::
RebuildAliasMapsFromPatterns()
{
    bool rval = true;
    m_aliasMaps.Zap(); // reset existing alias map definitions
    //
    // loop over pattern map rows and build the per-pin alias map list
    int numRows = GetNumRows();
    for (int rowIdx = 0; rowIdx < numRows; rowIdx++)
    {
        PatternMapRow* row = GetRow(rowIdx);
        const EVO_TIPattern* pattern = row ? row->GetPatternObject() : NULL;
        if (pattern)
        {
            if (CheckPatternAliasMap(pattern) == false)
            {
                DeleteRow (rowIdx); // delete the bad row from the pattern map
                // Note: DeleteRow will recursively call this function, so just bail at this point
                return false;
            }
        }
    }
    return rval;
}

//
// Error check the alias map settings from the pattern and store them
bool EVO_PatternMap::
CheckPatternAliasMap (const EVO_TIPattern* tipat)
{
    bool rval = true;

    UTL::PinML patternPins; // PAR UDIG TBD - get the pinlist from the pattern
    for (UTL::PinMLIter pinIter = patternPins.Begin(); !pinIter.End(); ++pinIter)
    {
        UNO_AliasMap *patternPinAliasMap = NULL; // PAR UDIG TBD - get the pin alias map from the pattern
        EV_Pgid pin = UTL_GetPgidFromPinML(*pinIter);
        if (SetPinAliasMap (pin, patternPinAliasMap) == false) // returns false if there was a conflict
        {
            ostringstream errMsg;
            std::string aliasMap = EV_NS(GetPinAliasMap(pin)->GetName());
            std::string namespaceName = GetNamespace();
            std::string patternName = EV_NS(tipat->GetName());
            std::string otherPinAliasMap = EV_NS(GetPinAliasMap(pin)->GetName());
            std::string pinName = EV_NS(pin.GetName());
            // find the pattern which provided the conflicting alias map
            int numRows = GetNumRows();
            for (int rowIdx = 0; rowIdx < numRows; rowIdx++)
            {
                PatternMapRow* row = GetRow(rowIdx);
                const UNO_AliasMap *aliasMap = row ? row->GetPinAliasMap(pin) : NULL;
                if (aliasMap && aliasMap != patternPinAliasMap)
                {
                    std::string otherPatternName;
                    errMsg << "In the namespace: " << namespaceName << ", the pattern " << patternName << " uses AliasMap " << aliasMap
                        << " on pin " << pinName << " and the pattern " << otherPatternName << " uses AliasMap " << otherPinAliasMap 
                        << "on the same pin. These patterns cannot be included in the same namespace.";
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
                    return false;
                }
            }
            UTL_ReportError (UTL_ERR_INTERNAL, "This shouldn't happen", NULL, __FILE__, __LINE__);
        }
    }
    return true;
}

void EVO_PatternMap::
RegisterPatternBurst(const EV_PatternBurst *burst)
{
    int newIdx = PatternBursts.LargestDefined() + 1;
    PatternBursts[newIdx] = burst;
}

void EVO_PatternMap::
UnregisterPatternBurst(const EV_PatternBurst *burst)
{
    for (int idx = 0; idx <= PatternBursts.LargestDefined(); idx++)
    {
        if (burst == PatternBursts[idx].dref())
        {
            PatternBursts.Squeeze(idx);
            break;
        }
    }
}

EV_PatternBurst* EVO_PatternMap::
GetPatternBurstByName (const char *burstName) const
{
    EV_PatternBurst* rval = NULL;
    for (int idx = 0; idx <= PatternBursts.LargestDefined(); idx++)
    {
        EV_PatternBurst *burst = PatternBursts[idx].dref();
        if (burst->IsInherited()) continue;
        const char *localBurstName = burst ? burst->GetName() : NULL;
        if (burstName && localBurstName && (strcmp(burstName, localBurstName) == 0))
        {
            rval = burst;
            break;
        }
    }
    return rval;
}

int EVO_PatternMap::
GetNumPatternBursts() const
{
    return (PatternBursts.LargestDefined() + 1);
}

const char* EVO_PatternMap::
GetPatternBurstName(int pattern_burst_idx) const
{
    const char* rval = NULL;
    if (pattern_burst_idx >= 0 && pattern_burst_idx <= PatternBursts.LargestDefined())
    {
        EV_PatternBurst *burst = PatternBursts[pattern_burst_idx].dref();
        rval = burst ? burst->GetName() : NULL;
    }
    return rval;
}

const EV_PatternBurst* EVO_PatternMap::
GetPatternBurst (int pattern_burst_idx) const
{
    const EV_PatternBurst* rval = NULL;
    if (pattern_burst_idx >= 0 && pattern_burst_idx <= PatternBursts.LargestDefined())
    {
        rval = PatternBursts[pattern_burst_idx].dref();
    }
    return rval;

}

void EVO_PatternMap::
SetAncChange__vtl (BaseStatusObj* descendent, const EVO_Status& des_status, EVO_StatusData* des_data)
{
    const BaseSymbol* symbol = static_cast<const BaseSymbol*>(descendent);
    if (!symbol) return;
    
    ev_type obj_type = symbol->GetType();
    if (des_status.IsChangeBitSet(EVO_Status::DeletedSubObj)) {
	    
        // sub-object is deleted, TIPattern object is destructed.
        if (obj_type == EV_TI_PATTERN)  {
            int row_index = FindPattern(0, symbol->GetName());
            if (row_index >= 0) {
                PatternMapRow* pmrow =  GetRow(row_index);
                pmrow->SetResolvedPattern(NULL, false);
            }
        }
    }
}
    


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:








