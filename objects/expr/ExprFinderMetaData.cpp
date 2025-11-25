//
// Copyright (C) LTX Corporation 2012
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprFinderMetaData.cpp
// Created: Jul 13, 2012
// Description:
//

#include <ExprFinderMetaData.h>
#include <PatSetup.hxx>
#include <TIPattern.hxx>

////////////////////////////////////////////////////////////////////////////////
//
//  static member functions of class ExprFinderMetaData
//
////////////////////////////////////////////////////////////////////////////////
ExprFinderMetaData::FinderType 
ExprFinderMetaData::StringToFinderType(const char *fTypeStr)
{
  // NUM_TYPES is used as the invalid finder type for now because I don't want to add
  // a NO_TYPE entry 
  FinderType fType = GetInvalidFinderType(); 

  if (fTypeStr != NULL) {
    if (strcmp(fTypeStr, "Calibration") == 0)
      fType = CALIBRATION;
    else if (strcmp(fTypeStr, "Pattern") == 0)
      fType = PATTERN;
    else if (strcmp(fTypeStr, "PatternBurst") == 0)
      fType = PATTERN_BURST;
    else if (strcmp(fTypeStr, "SyncReference") == 0)
      fType = SYNC_REFERENCE;
    else if (strcmp(fTypeStr, "Spec") == 0)
      fType = SPEC;
  }

  return fType;
}

const char* ExprFinderMetaData::FinderTypeToString(FinderType fType)
{
  const char *fTypeStr = "Invalid Type";
  switch (fType) {
  case CALIBRATION:
    fTypeStr = "Calibration";
    break;
  case PATTERN:
    fTypeStr = "Pattern";
    break;
  case PATTERN_BURST:
    fTypeStr = "PatternBurst";
    break;
  case SYNC_REFERENCE:
    fTypeStr = "SyncReference";
    break;
  case SPEC:
    fTypeStr = "Spec";
    break;
  }

  return fTypeStr;
}


////////////////////////////////////////////////////////////////////////////////
//
//  static finder data for use in ExprFinderMetaData constructor
//
////////////////////////////////////////////////////////////////////////////////
static const int MAX_FINDER_LISTS = 2;
struct StaticFinderMetaData {
  ExprFinderMetaData::FinderType fType;
  const char *title;
  const char *caption;
  int attributes[MAX_FINDER_LISTS];
  const char *listTitle[MAX_FINDER_LISTS];
  const char *selectedTitle;
};

StaticFinderMetaData StaticFinderData[ExprFinderMetaData::NUM_TYPES] =
{
  { ExprFinderMetaData::CALIBRATION, 
    "Calibration Finder", 
    NULL, 
    { ExprFinderMetaData::SINGLE_SELECTION, -1 },
    { "Select a calibration object", NULL },
    NULL
  },
  { ExprFinderMetaData::PATTERN,
    "Pattern and Pattern Label Finder",
    "Choose either a pattern or pattern label from PatternSetup: ",
    { ExprFinderMetaData::SINGLE_SELECTION, ExprFinderMetaData::SINGLE_SELECTION},
    { "Pattern", "Pattern Label" },
    "Selected Pattern or Pattern Label"
  },
  { ExprFinderMetaData::PATTERN_BURST,
    "Pattern Burst Finder",
    "Choose a pattern burst from PatternSetup: ",
    { ExprFinderMetaData::SINGLE_SELECTION, -1 },
    { "Burst Name:", NULL },
    "Selected Pattern Burst:"
  },
  { ExprFinderMetaData::SYNC_REFERENCE,
    "SyncReference Finder",
    "Choose a SyncReference from Sync Table: ",
    { ExprFinderMetaData::SINGLE_SELECTION, -1 },
    { "SyncReference", NULL },
    "Selected SpecReference:"
  },
  { ExprFinderMetaData::SPEC, 
    "Spec Finder",
    NULL,
    { ExprFinderMetaData::MULTIPLE_SELECTION, ExprFinderMetaData::SINGLE_SELECTION },
    { "Type / Unit To Look For:\nSpec Objects", "EXPR_STRING / STRING\nParameter Values" },
    "Spec Value"
  }
};



////////////////////////////////////////////////////////////////////////////////
//
//  class ExprFinderMetaData
//
////////////////////////////////////////////////////////////////////////////////

ExprFinderMetaData::ExprFinderMetaData(FinderType fType)
  : finderType(fType),
    title(),
    caption(),
    attributes(BASE_SHMINFO),
    listTitle(BASE_SHMINFO),
    selectedTitle(),
    listEntries(BASE_SHMINFO)
{
  if (StaticFinderData[fType].title != NULL)
    title.strcpy(StaticFinderData[fType].title,BASE_SHMINFO);
  if (StaticFinderData[fType].caption != NULL)
    caption.strcpy(StaticFinderData[fType].caption,BASE_SHMINFO);
  if (StaticFinderData[fType].selectedTitle != NULL)
    selectedTitle.strcpy(StaticFinderData[fType].selectedTitle,BASE_SHMINFO);

  for (int i = 0; i < MAX_FINDER_LISTS; i++) {
    if (StaticFinderData[fType].attributes[i] != -1)
      attributes[i] = StaticFinderData[fType].attributes[i];
    if (StaticFinderData[fType].listTitle[i] != NULL)
      listTitle.Submit(i, StaticFinderData[fType].listTitle[i]);
  }
}


ExprFinderMetaData::~ExprFinderMetaData()
{
  title.free();
  caption.free();
  selectedTitle.free();

  for (int i = 0; i < GetNumberOfLists(); i++)
    DestroyListEntries(i);
}

void ExprFinderMetaData::DestroyListEntries(int which)
{
  int numLists = GetNumberOfLists();
  if (which >= 0  && which < numLists) {
    ExprFinderListEntryArray &list = listEntries[which];
    int numEntries = list.LargestDefined() + 1;
    for (int j = 0; j < numEntries; j++) {
      ExprFinderListEntryPtr &entryPtr = list[j];
      delete entryPtr.dref();
      list[j].SetNull();
    }
  }
}


const char* ExprFinderMetaData::GetAttributeString(int which) const
{
  static const char *attrStrings[] = 
  { 
    "SINGLE_SELECTION", 
    "MULTIPLE_SELECTION", 
    "MULTI_COLUMN"
  };

  if (which >= 0 && which < 3) {
    int attr = attributes[which];
    EV_String attrStr;
    if (IsFinderAttributeSet(attr, SINGLE_SELECTION))
      attrStr.copy(attrStrings[0]);
    if (IsFinderAttributeSet(attr, MULTIPLE_SELECTION)) {
      if (attrStr.hasString())
        attrStr.concat(", ");
      attrStr.concat(attrStrings[1]);
    }
    if (IsFinderAttributeSet(attr, MULTI_COLUMN)) {
      if (attrStr.hasString())
        attrStr.concat(", ");
      attrStr.concat(attrStrings[2]);
    }

    return EV_Buffer::Submit(attrStr.getStringSafe());       ;
  }

  return NULL;
}

static char** GetObjectNames(ev_type etype)
{
  static char **objNames = NULL;
  static int objNamesLen = 0;

  int numObj = TR_GetNumOfNames(etype);
  if (numObj == 0)
    return NULL;

  // Since I am NULL terminating this array I need to always clean out the last array
  // and make a new one otherwise I end up with NULLs in places and have to new them
  // again anyway.
  if (objNamesLen > 0) {
    for (int i = 0; i < objNamesLen; i++) 
      delete [] objNames[i];
    delete [] objNames;
    objNamesLen = 0;
  }
  if (objNamesLen == 0) {
    objNames = new char*[numObj+1]; // one extra for NULL termination
    objNamesLen = numObj;
    for (int i = 0; i < numObj; i++) 
      objNames[i] = new char[EV_SYMBOL_NAME_LEN];
  }

  TR_GetNameList(objNames, objNamesLen, EV_SYMBOL_NAME_LEN, etype);
  objNames[numObj] = NULL;

  return objNames;
}

static BaseSymbol* GetEntryObjFromTest(EVO_Test *test, ev_type objType)
{
  // For the two present callers of this, the ev_type is either EV_PAT_SETUP or 
  // EV_SYNC_REFERENCE and there can only be one of those in the entry objects list of a
  // given test. So stop looking if we find it.
  BaseSymbol *entryObj = NULL;
  int numEntryObj = test->GetNumOfSetupObjects(EVT_ON_ENTRY);
  for (int i = 0; i < numEntryObj  &&  entryObj == NULL; i++) {
    BaseSymbol *eObj = test->GetSetupObject(EVT_ON_ENTRY, i);
    if (eObj != NULL  &&  eObj->GetType() == objType)
      entryObj = eObj;
  }

  return entryObj;
}


ExprFinderListEntryArray* ExprFinderMetaData::MakeListEntries(char **names, 
                                                              int which, 
                                                              const char *selected,
                                                              DefaultSelected defSel)
{
  // if we don't have any entries, return NULL
  if (names[0] == NULL)
    return NULL;

  bool foundSelected = false;
  for (int i = 0; names[i] != NULL; i++) {
    bool select = false;
    if (selected != NULL)
      select = (strcmp(selected, names[i]) == 0);
    if (select)
      foundSelected = true;
    listEntries[which][i] = 
      new (BASE_SHMINFO) ExprFinderListEntry(names[i], select);
  }
  
  if (!foundSelected) {
    int numEntries = listEntries[which].LargestDefined() + 1;
    if (numEntries > 0) {
      if (defSel == FIRST_ENTRY_IS_DEFAULT)
        listEntries[which][0]->SetSelected(true);
      else if (defSel == LAST_ENTRY_IS_DEFAULT)
        listEntries[which][numEntries - 1]->SetSelected(true);
    }
  }

  return &listEntries[which]; 
}


ExprFinderListEntryArray* ExprFinderMetaData::GetCalibrationListEntries(int which, 
                                                                        Expr *expr)
{
  // there is only 1 list, so which has to be 0
  if (which != 0)
    return NULL;

  char **calObjNames = GetObjectNames(EV_CALIBRATION);
  if (calObjNames == NULL)
    return NULL;

  // if we were passed an expr, get its value
  // if it has one then that entry in the list should be selected
  const char *exprValue = NULL;
  if (expr != NULL)
    exprValue = expr->GetStringValue();

  return MakeListEntries(calObjNames, which, exprValue, NO_DEFAULT_SELECTION); 
}


extern "C"
{
  int StringSort(const void *n1, const void *n2)
  {
    const char *s1 = *(const char **)n1;
    const char *s2 = *(const char **)n2;
    const char *str1 = (s1 == NULL ? "" : s1);
    const char *str2 = (s2 == NULL ? "" : s2);

    int result = strcmp(str1, str2);
    return result;
  }
}

ExprFinderListEntryArray* ExprFinderMetaData::GetPatternListEntries(int which, 
                                                                    Expr *expr, 
                                                                    EVO_Test *test)
{
  static char **objNames = NULL;
  static int objNamesLen = 0;

  // For now if the test is NULL, assume we were called from the
  // editor that was opened out of the context of any test object and issue the error
  // that these finders are only available when the object is opened from the
  // test. Later if somehow there is some other condition where this can happen, then
  // we may want to pass in the object as an argument too.
  if (test == NULL) {
    tr_error_handler(EVERROR, EXPR, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "The Pattern finder is only available in the editor "
                     "if the object is opened from a TestGroup that is using it.\n");

    return NULL;
  }

  EVO_PatSetup *patSetup = NULL;
  BaseSymbol *entObj = GetEntryObjFromTest(test, EV_PAT_SETUP);
  if (entObj != NULL)
    patSetup = (EVO_PatSetup *)entObj;
  else
    return NULL;

  // Since I am NULL terminating this array I need to always clean out the last array
  // and make a new one otherwise I end up with NULLs in places and have to new them
  // again anyway.
  if (objNamesLen > 0) {
    for (int i = 0; i < objNamesLen; i++) 
      delete [] objNames[i];
    delete [] objNames;
    objNamesLen = 0;
  }

  // if we were passed an expr, get it's value and get the respective list entry name
  // from it
  const char *entryName = NULL;
  EV_String patStr;
  if (expr != NULL) {
    const char *exprValue = expr->GetStringValue();

    if (exprValue != NULL) {
      patStr = exprValue;

      // if this is <pat-name>.<label-name> remove the label-name for list 1 and
      // remove the pat-name for list 2
      const char *dotChar = strchr(exprValue, '.');
      if (dotChar != NULL) {
        if (which == 0) {
          int numCharToKeep = dotChar - exprValue;
          patStr.truncate(numCharToKeep);
        }
        else if (which == 1) {
          int numCharToRemove = dotChar - exprValue + 1;
          patStr.removeHead(numCharToRemove);
        }
      }
      entryName = patStr.getString();
    }
  }

  // Now fill out the requested list
  if (which == 0) {
    int numRows = patSetup->GetNumPatternListRows();
    if (numRows <= 0)
      return NULL;

    objNamesLen = numRows + 1; // one extra for NULL termination
    objNames = new char*[objNamesLen];
    int numObjNames = 0;
    for (int i = 0; i < numRows; i++) {
	const EVO_TIPattern *tiPat = static_cast<const EVO_TIPattern*>(patSetup->GetPatternListRowObject(i));
        if (tiPat != NULL) {
	    objNames[numObjNames] = new char[EV_SYMBOL_NAME_LEN];
	    strcpy(objNames[numObjNames++], tiPat->GetName());
        }
    }

    if (numObjNames == 0) {
      delete [] objNames;
      objNames = NULL;
      return NULL;
    }

    objNames[numObjNames] = NULL;

    // need to sort the list
    qsort(objNames, numObjNames, sizeof(char*), StringSort);

    return MakeListEntries(objNames, which, entryName, FIRST_ENTRY_IS_DEFAULT); 
  }
  else if (which == 1) {
    // find selected pattern in the first list
    const char *selectedPatName = NULL;
    int numEntries = listEntries[0].LargestDefined() + 1;
    for (int i = 0; i < numEntries && selectedPatName == NULL; i++)
      if (listEntries[0][i]->IsSelected())
        selectedPatName = listEntries[0][i]->GetEntry();

    // This could be NULL if there are no patterns in the list
    if (selectedPatName == NULL)
      return NULL;

    EVO_TIPattern *tiPat = (EVO_TIPattern*)TR_FindSymbol(selectedPatName, EV_TI_PATTERN);
    if (tiPat != NULL && tiPat->GetGenericPatternFlag() == true) {
      PatternLV *patLV = tiPat->GetGenericPatternLVI();
      if(patLV != NULL) {
        int numLabels = patLV->GetNumLabels();
        if (numLabels == 0)
          return NULL;

        objNamesLen = numLabels + 1; // one extra for NULL termination
        objNames = new char*[objNamesLen];

        int numLabNames = 0;
        for(int ii = 0; ii < numLabels; ++ii) {
          const char *labelName = patLV->GetLabelName(ii);
          if(labelName != NULL) {
            objNames[numLabNames] = new char[EV_SYMBOL_NAME_LEN];
            strcpy(objNames[numLabNames++], labelName);
          }
        }
        objNames[numLabNames] = NULL;
      }

      return MakeListEntries(objNames, which, entryName, NO_DEFAULT_SELECTION); 
    }
  }

  return NULL;
}


ExprFinderListEntryArray* ExprFinderMetaData::GetPatternBurstListEntries(int which, 
                                                                         Expr *expr, 
                                                                         EVO_Test *test)
{
  static char **objNames = NULL;
  static int objNamesLen = 0;

  if (which != 0)
    return NULL;

  // For now if the test is NULL, assume we were called from the 
  // editor that was opened out of the context of any test object and issue the error
  // that these finders are only available when the object is opened from the
  // test. Later if somehow there is some other condition where this can happen, then
  // we may want to pass in the object as an arument too.
  if (test == NULL) {
    tr_error_handler(EVERROR, EXPR, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "The PatternBurst finder is only available in the editor "
                     "if the object is opened from a TestGroup that is using it.\n");

    return NULL;
  }

  EVO_PatSetup *patSetup = NULL;
  BaseSymbol *entObj = GetEntryObjFromTest(test, EV_PAT_SETUP);
  if (entObj != NULL)
    patSetup = (EVO_PatSetup *)entObj;
  else
    return NULL;

  // Since I am NULL terminating this array I need to always clean out the last array
  // and make a new one otherwise I end up with NULLs in places and have to new them
  // again anyway.
  if (objNamesLen > 0) {
    for (int i = 0; i < objNamesLen; i++) 
      delete [] objNames[i];
    delete [] objNames;
    objNamesLen = 0;
  }

  // if we were passed an expr, get it's value and get the respective list entry name
  // from it
  const char *entryName = NULL;
  if (expr != NULL) {
    const char *exprValue = expr->GetStringValue();

    if (exprValue != NULL)
      entryName = exprValue;
  }

  // Now fill out the list
  int numBursts = patSetup->GetNumPatternBursts();
  if (numBursts <= 0)
    return NULL;

  objNamesLen = numBursts + 1; // one extra for NULL termination
  objNames = new char*[objNamesLen];
  int numObjNames = 0;
  for (int i = 0; i < numBursts; i++) {
    const char *burstName = patSetup->GetPatternBurstName(i);
    if (burstName != NULL) {
      objNames[numObjNames] = new char[EV_SYMBOL_NAME_LEN];
      strcpy(objNames[numObjNames++], burstName);
    }
  }

  if (numObjNames == 0) {
    delete [] objNames;
    objNames = NULL;
    return NULL;
  }

  objNames[numObjNames] = NULL;

  // need to sort the list
  qsort(objNames, numObjNames, sizeof(char*), StringSort);

  return MakeListEntries(objNames, which, entryName, FIRST_ENTRY_IS_DEFAULT); 
}


ExprFinderListEntryArray* ExprFinderMetaData::GetSyncReferenceListEntries(int which, 
                                                                          Expr *expr, 
                                                                          EVO_Test *test)
{
  static char **objNames = NULL;
  static int objNamesLen = 0;

  if (which != 0)
    return NULL;

  // For now if the test is NULL, assume we were called from the 
  // editor that was opened out of the context of any test object and issue the error
  // that these finders are only available when the object is opened from the
  // test. Later if somehow there is some other condition where this can happen, then
  // we may want to pass in the object as an arument too.
  if (test == NULL) {
    tr_error_handler(EVERROR, EXPR, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "The SyncReference finder is only available in the editor "
                     "if the object is opened from a TestGroup that is using it.\n");

    return NULL;
  }

  // Ok -- these names are very misleading ...
  // The EVO_SyncReference object is really a table containing rows of "sync references"
  // and each of those rows have names.  When the term SyncReference is used this is
  // normally referring to those rows, NOT to the SyncTable, and it is the row names
  // that this finder is suppose to display.
  EVO_SyncReference *syncTable = NULL;
  BaseSymbol *entObj = GetEntryObjFromTest(test, EV_SYNC_REFERENCE);
  if (entObj != NULL)
    syncTable = (EVO_SyncReference *)entObj;
  else
    return NULL;

  // Since I am NULL terminating this array I need to always clean out the last array
  // and make a new one otherwise I end up with NULLs in places and have to new them
  // again anyway.
  if (objNamesLen > 0) {
    for (int i = 0; i < objNamesLen; i++) 
      delete [] objNames[i];
    delete [] objNames;
    objNamesLen = 0;
  }

  // if we were passed an expr, get it's value and get the respective list entry name
  // from it
  const char *entryName = NULL;
  if (expr != NULL) {
    const char *exprValue = expr->GetStringValue();

    if (exprValue != NULL)
      entryName = exprValue;
  }

  // Now fill out the list
  int numRows = syncTable->NumSyncRefRows();
  if (numRows <= 0)
    return NULL;

  objNamesLen = numRows + 1; // one extra for NULL termination
  objNames = new char*[objNamesLen];
  int numObjNames = 0;
  for (int i = 0; i < numRows; i++) {
    const EV_SyncRefRow *syncRef = syncTable->GetSyncRefRow(i);
    if (syncRef != NULL) {
      objNames[numObjNames] = new char[EV_SYMBOL_NAME_LEN];
      strcpy(objNames[numObjNames++], syncRef->GetName());
    }
  }

  if (numObjNames == 0) {
    delete [] objNames;
    objNames = NULL;
    return NULL;
  }

  objNames[numObjNames] = NULL;

  // need to sort the list
  qsort(objNames, numObjNames, sizeof(char*), StringSort);

  return MakeListEntries(objNames, which, entryName, FIRST_ENTRY_IS_DEFAULT); 
}


ExprFinderListEntryArray* ExprFinderMetaData::GetSpecListEntries(int which, Expr *expr)
{
  // If we were passed an expr, get its string not its value because we want the
  // name of the spec parameter if that is what it is set to, not the value content
  // of the parameter. 
  // Note that I could make sure the string contains only a single word and only
  // do the TR_FindSymbol and the compare to the parameter names if it is, but I
  // don't think this is going to be a performance issue.
  const char *exprStr = NULL;
  if (expr != NULL)
    exprStr = expr->GetString();

  bool haveExprStr = (exprStr != NULL  &&  *exprStr != '\0');

  if (which == 0) {
    char **specObjNames = GetObjectNames(EV_SPEC);
    if (specObjNames == NULL)
      return NULL;

    EVO_Parameter *paramSetInExpr = NULL;
    if (haveExprStr)
      paramSetInExpr = (EVO_Parameter*)TR_FindSymbol(exprStr, EV_PARAM);

    // if we have a parameter, get its spec and pass it's name to MakeListEntries
    const char *specName = NULL;
    if (paramSetInExpr != NULL) {
      EVO_Spec *spec = paramSetInExpr->GetParentSpec();
      if (spec != NULL)
        specName = spec->GetName();
    }

    return MakeListEntries(specObjNames, which, specName, LAST_ENTRY_IS_DEFAULT); 
  }
  else if (which == 1) {

    // find the selected spec entry in list 0
    EVO_Spec *spec = NULL;
    int numEntriesInList0 = listEntries[0].LargestDefined() + 1;
    const char *selectedSpecName = NULL;
    for (int i = 0; i < numEntriesInList0  &&  selectedSpecName == NULL; i++)
      if (listEntries[0][i]->IsSelected())
        selectedSpecName = listEntries[0][i]->GetEntry();

    // the only way we should not have a selection is if there are no specs
    if (selectedSpecName != NULL)
      spec = (EVO_Spec*)TR_FindSymbol(selectedSpecName, EV_SPEC);
      
    //
    // If spec is NULL then there are no specs in the test program, so return NULL.
    // If we have a spec, but it has no parameters, also return NULL.
    //
    if (spec == NULL)
      return NULL;
    
    int numParams = spec->NumberOfParameters();
    if (numParams == 0)
      return NULL;

    //
    // Now get the parameters from the spec and if they are EXPR_STRING add them to
    // the list. If we have a param set in the expr, select it when we find it,
    // otherwise select the first one.
    //
    int numEntries = 0;
    for (int p = 0; p < numParams; p++) {
      EVO_Parameter *param = spec->GetParameter(p);
      if (param != NULL  &&  param->GetParameterType().GetType() == EXPR_STRING) {
        const char *paramName = param->GetName();
        if (paramName != NULL) {
          bool select = false;
          if (haveExprStr) 
            select = (strcmp(exprStr, paramName) == 0);

          Expr *paramVal = param->GetExpr(EVO_Parameter::SELECTED);
          EV_String entryStr(paramName);
          entryStr.concatSprintf("     %s", paramVal->GetValue(NATURAL_FORMAT));

          listEntries[1][numEntries++] = 
            new (BASE_SHMINFO) ExprFinderListEntry(entryStr.getString(), select);
        }
      }
      
      // if we put anything in the list and we don't have exprStr, select the first
      if (listEntries[1].LargestDefined() >= 0  &&  !haveExprStr)
        listEntries[1][0]->SetSelected(true);
    }

    return &listEntries[1]; 
  }
  else
    return NULL;
}


bool ExprFinderMetaData::FinderRequiresTestObject(int which, bool issueError) const
{
  if (which < 0 || which >= GetNumberOfLists()) 
    return true;

  switch (finderType) {
    case CALIBRATION:
    case SPEC:
      return false;
    case PATTERN:
      if (issueError)
        tr_error_handler(EVERROR, EXPR, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "The Pattern finder is only available in the editor "
                     "if the object is opened from a TestGroup that is using it.\n");

      return true;
    case PATTERN_BURST:
      if (issueError)
        tr_error_handler(EVERROR, EXPR, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "The PatternBurst finder is only available in the editor "
                     "if the object is opened from a TestGroup that is using it.\n");

      
      return true;
    case SYNC_REFERENCE:
      if (issueError)
        tr_error_handler(EVERROR, EXPR, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                     "The SyncReference finder is only available in the editor "
                     "if the object is opened from a TestGroup that is using it.\n");

      return true;
    default:
      return true;
  }
}


ExprFinderListEntryArray* ExprFinderMetaData::GetListEntries(int which, Expr *expr, 
                                                             EVO_Test *test)
{ 
  if (which < 0 || which >= GetNumberOfLists()) 
    return NULL;

  // always throw away and fill in the list -- no way to know what has changed since
  // we got it last
  DestroyListEntries(which);

  switch (finderType) {
    case CALIBRATION:
      return GetCalibrationListEntries(which, expr);
    case PATTERN:
      return GetPatternListEntries(which, expr, test);
    case PATTERN_BURST:
      return GetPatternBurstListEntries(which, expr, test);
    case SYNC_REFERENCE:
      return GetSyncReferenceListEntries(which, expr, test);
    case SPEC:
      return GetSpecListEntries(which, expr);
    default:
      return NULL;
  }

}


const char *ExprFinderMetaData::GetCaption(EVO_Test *test)
{
  static EV_String newCaption;
  if ((finderType == PATTERN_BURST || finderType == PATTERN || finderType == SYNC_REFERENCE)  &&  test != NULL) {
    // add the name of the PatSetup or SyncReferenceTable to the caption
    ev_type type;
    switch(finderType) {
    case PATTERN_BURST:
    case PATTERN:
      type = EV_PAT_SETUP; break;
    case SYNC_REFERENCE:
      type = EV_SYNC_REFERENCE; break;
    }
    BaseSymbol *entryObj = 
      GetEntryObjFromTest(test, type);

    if (entryObj != NULL) {
      newCaption = caption.GetString();
      newCaption.concat(entryObj->GetName());
      newCaption.concat(".");
      return newCaption.getString();
    }
  }

  return caption.dref();
}


int ExprFinderMetaData::GetAttributes(int which) const 
{ 
  if (which >= 0 && which < GetNumberOfLists())
    return attributes[which]; 
  else
    return 0;
}


const char* ExprFinderMetaData::GetListTitle(int which) const 
{ 
  if (which >= 0 && which < GetNumberOfLists())
    return listTitle[which]; 
  else
    return NULL;
}


const char* ExprFinderMetaData::GetSelectedString() const
{
  const char *selectedString = NULL;
  static EV_String selStr;

  switch (finderType) {
    case CALIBRATION:
    case SYNC_REFERENCE:
    case PATTERN_BURST:
      if (GetNumberOfLists() == 1) {
        const ExprFinderListEntryArray &list = listEntries[0];
        int numEntries = list.LargestDefined() + 1;
        for (int i = 0; i < numEntries; i++) {
          if (list[i]->IsSelected())
            selectedString = list[i]->GetEntry();
        }
      }
      break;

    case PATTERN:
    {
      selStr.destroy();

      if (GetNumberOfLists() == 1  ||  GetNumberOfLists() == 2) {
        const ExprFinderListEntryArray &list = listEntries[0];
        int numEntries = list.LargestDefined() + 1;
        for (int i = 0; i < numEntries; i++) {
          if (list[i]->IsSelected())
            selStr = list[i]->GetEntry();
        }
      }
      if (GetNumberOfLists() == 2) {
        const ExprFinderListEntryArray &list = listEntries[1];
        int numEntries = list.LargestDefined() + 1;
        for (int i = 0; i < numEntries; i++) {
          if (list[i]->IsSelected())
            selStr.concatSprintf(".%s", list[i]->GetEntry());
        }
      }
      
      selectedString = selStr.getString();
      break;
    }

    case SPEC:
      if (GetNumberOfLists() == 2) {
        const ExprFinderListEntryArray &list = listEntries[1];
        int numEntries = list.LargestDefined() + 1;
        for (int i = 0; i < numEntries; i++) {
          if (list[i]->IsSelected())
            selectedString = list[i]->GetEntry();
        }
      }

    default:
      break;
  }

  return selectedString;
}


void ExprFinderMetaData::SetSelected(int whichList, int whichEntry)
{
  if (whichList >= 0 && whichList < GetNumberOfLists()) {
    ExprFinderListEntryArray &list = listEntries[whichList];
    int numEntries = list.LargestDefined() + 1;
    if (whichEntry < 0 || whichEntry >= numEntries)
      return;

    for (int i = 0; i < numEntries; i++) {
      ExprFinderListEntry *entry = list[i].dref();
      if (entry == NULL) continue;
      if (i == whichEntry)
        entry->SetSelected(true);
      else
        entry->SetSelected(false);
    }
  }
}


void ExprFinderMetaData::SetSelected(int whichList, int *whichEntries, int numEntries)
{
  if (whichEntries == NULL)
    return;

  if (whichList >= 0 && whichList < GetNumberOfLists()) {
    ExprFinderListEntryArray &list = listEntries[whichList];
    int numEntriesInList = list.LargestDefined() + 1;
    
    // first turn everything off
    for (int i = 0; i < numEntriesInList; i++) {
      ExprFinderListEntry *entry = list[i].dref();
      if (entry != NULL)
        entry->SetSelected(false);
    }

    // now turn on the ones in the list
    for (int i = 0; i < numEntries; i++) {
      if (whichEntries[i] >= 0 && whichEntries[i] < numEntriesInList) {
        ExprFinderListEntry *entry = list[whichEntries[i]].dref();
        if (entry != NULL)
          entry->SetSelected(true);
      }
    }
  }
}


bool ExprFinderMetaData::ValueNeedsQuotes() const
{
  // The Spec finder is displaying parameters of type EXPR_STRING and those should
  // not be quoted, i.e. we do not want this expr to contain the name of the
  // parameter as a string, it is a reference to the parameter and its string value
  // will be whatever value that parameter has. 
  // All of the other finders have object names that do need to be quoted.
  if (finderType == SPEC)
    return false;
  else
    return true;
}


const char* ExprFinderMetaData::ConvertSelectedForSetValue() const
{
  static EV_String convertedValue;

  const char* selectedStr = GetSelectedString();
  if (selectedStr == NULL  ||  *selectedStr == '\n')
    return NULL;

  if (finderType == SPEC) {
    // we only want the first word which is the param name
    convertedValue = selectedStr;
    int blankPos = convertedValue.locate(' ');
    convertedValue.truncate(blankPos);
  }
  else {
    // we need to add single quotes
    convertedValue.sprintf("'%s'", selectedStr);
  }

  return convertedValue.getStringSafe();
}


void ExprFinderMetaData::DebugDump(FILE *fout, int indent) const
{
  fprintf(fout, "%sFinderType: %s\n", Indent(indent), FinderTypeToString(finderType));
  fprintf(fout, "%sTitle: %s, Caption: %s, Selected Title: %s\n", Indent(indent+1), 
          (title.IsNull() ? "Not Set" : title.dref()), 
          (caption.IsNull() ? "Not Set" : caption.dref()),
          (selectedTitle.IsNull() ? "Not Set" : selectedTitle.dref()));

  fprintf(fout, "%sThere are %d lists:\n", Indent(indent+1), GetNumberOfLists());
  for (int i = 0; i < GetNumberOfLists(); i++) {
    fprintf(fout, "%sList %d:\n", Indent(indent+2), i);
    fprintf(fout, "%sAttributes: %s\n", Indent(indent+3), GetAttributeString(i));
    fprintf(fout, "%sTitle: %s\n", Indent(indent+3), listTitle[i]);
  }
}



////////////////////////////////////////////////////////////////////////////////
//
//         class ExprFinderMetaObject
//
//

ExprFinderMetaObject::ExprFinderMetaObject() 
  : finders(BASE_SHMINFO),
    menuIndices(BASE_SHMINFO)
{
}


ExprFinderMetaObject::~ExprFinderMetaObject()
{
  int numFinders = NumFinders();
  for (int i = 0; i < numFinders; i++) {
    ExprFinderMetaDataPtr &finderPtr = finders[i];
    delete finderPtr.dref();
  }
}


void ExprFinderMetaObject::PutFinder(ExprFinderMetaData::FinderType fType)
{
  ExprFinderMetaData *newFinder = new(BASE_SHMINFO) ExprFinderMetaData(fType);
  int numFinders = NumFinders();
  finders[numFinders] = newFinder;
  menuIndices[numFinders] = fType;
}



ExprFinderMetaData* 
ExprFinderMetaObject::GetFinder(ExprFinderMetaData::FinderType fType) const
{
  for (int i = 0; i < NumFinders(); i++) {
    ExprFinderMetaData *finder = finders[i].dref();
    if (finder != NULL  &&  finder->GetType() == fType)
      return finder;
  }

  return NULL;
}


ExprFinderMetaData* ExprFinderMetaObject::GetFinderAtIndex(int which) const 
{ 
  if (which >= 0 && which < NumFinders())
    return finders[which].dref(); 
  else 
    return NULL;
}


const char** ExprFinderMetaObject::GetMenuStrings()
{
  static const char *menuStrings[] = 
  { 
    "Find Calibration...", 
    "Find Pattern...", 
    "Find Pattern Burst...", 
    "Find SyncReference...",
    "Find Parameter...",
    NULL
  };

  return menuStrings;
}



void ExprFinderMetaObject::DebugDump(FILE *fout, int indent) const
{
  int numFinders = NumFinders();

  fprintf(fout, "%sThere are %d Expr Meta Finders:\n", Indent(indent), numFinders);

  for (int i = 0; i < numFinders; i++) {
    const ExprFinderMetaDataPtr &finderPtr = finders[i];
    fprintf(fout, "%sFinder %d:\n", Indent(indent+1), i);
    finderPtr.dref()->DebugDump(fout, indent + 2);
  }

  fprintf(fout, "%sThe menu indices for these finders are : ", Indent(indent+1)); 
  for (int i = 0; i < numFinders; i++)
    fprintf(fout, "%d ", menuIndices[i]);
  fprintf(fout, "\n");

}

