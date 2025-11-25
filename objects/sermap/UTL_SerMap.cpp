
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen
// Module:      /vobs/objects/sermap/UTL_SerMap.cpp
// Created:     Friday June 11, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/11/10       Initial implementation, dnguyen_RF32_130315
//
////////////////////////////////////////////////////////////////////////////////

#include <UTL_SerMap.h>
#include "PinSupport.h"
#include <TestProg.hxx>
#include <Device.hxx>

using namespace std;
//------------------------------------------------------------------------------
// SPR129585 Serial Map support
const char *DefaultSerMapName = "SerializationMap";
const char *DefaultUserExprName = "UserExpression";

namespace {
    inline bool emptyStr(const char *str) { return (!str || str[0] == '\0'); }
};


UTL_UserExpression::UTL_UserExpression(const char *name) :
    BaseSharedObject(),
    exprName(name, BASE_SHARED_SHMINFO),
    expr()
{
}


UTL_UserExpression::UTL_UserExpression(const char *name, const char *exprStr) :
    BaseSharedObject(),
    exprName(name, BASE_SHARED_SHMINFO),
    expr()
{
        SetExpression(exprStr);
}


UTL_UserExpression::UTL_UserExpression(const UTL_UserExpression &uexpr)
  : BaseSharedObject(),
    exprName(uexpr.exprName, BASE_SHARED_SHMINFO)
{
    expr = new (BASE_SHARED_SHMINFO) Expr(*(uexpr.GetExpression()));        
}


UTL_UserExpression::~UTL_UserExpression()
{
    exprName.free();
    if (!expr.IsNull())
        delete (expr.dref());
}

void UTL_UserExpression::SetName(const char *name)
{
    if (name && *name != '\0')
        exprName.strcpy(name, BASE_SHARED_SHMINFO);
}


void UTL_UserExpression::SetExpression(const char *exprStr)
{
    if (exprStr) {
        if (expr.IsNull())
        {
            expr = new (BASE_SHARED_SHMINFO) Expr();
            expr->JamType(EXPR_INTEGER);
            expr->SetOutputExpr();
        }
        expr->Change(exprStr);
    }
}

const char* UTL_UserExpression::GetExpressionStr(ev_ExprDisplayMode displayMode) const
{
    const char *retVal = NULL;
    Expr *ePtr = expr.dref();
    if (ePtr != NULL)
        retVal = ePtr->DisplayCell(displayMode);
    return retVal;
}


void UTL_UserExpression::DebugDump(FILE *the_file, int indent) const
{
    if (!the_file) return;
   
    fprintf( the_file, "%sName       = %s;\n", Indent(indent+1), GetName() );
    fprintf( the_file, "%sExpression = ", Indent(indent+1) ); 
    if (!expr.IsNull())
        expr.dref()->DebugDump(the_file, 0);
    else
        fprintf( the_file, "NULL;\n" );
    fprintf( the_file, "%s}\n", Indent(indent) );

}
/*********************************************************************************************/

UTL_MapRowSite::UTL_MapRowSite() :
    BaseSharedObject(),
    value(BASE_SHARED_SHMINFO, INVALID_LOOP_VALUE)
{
}

UTL_MapRowSite::UTL_MapRowSite(const UTL_MapRowSite& mrs)
  : BaseSharedObject(),
    value(BASE_SHARED_SHMINFO, INVALID_LOOP_VALUE )
{
    int *data = mrs.value.GetArray();
    int size = mrs.NumOfInts();
    SetValues(data, size);
}

UTL_MapRowSite::UTL_MapRowSite(const int *data, int size) :
    BaseSharedObject(),
    value(BASE_SHARED_SHMINFO, INVALID_LOOP_VALUE)
{
    SetValues(data, size);
}


UTL_MapRowSite::~UTL_MapRowSite()
{
    int data[1] = {INVALID_LOOP_VALUE};
    SetValues(data, 1);
}


void UTL_MapRowSite::SetValues(const int *val, int size)
{
    if ((val != NULL) && (size > 0)) {
        value.PreSize(size-1);
        for (int i = 0; i < size; i++) 
            value[i] = val[i];
    }
}


int UTL_MapRowSite::GetValueAt(int which) const
{
    if (which >= 0 && which < NumOfInts()) 
        return value[which];
    return -1;
}


int UTL_MapRowSite::NumOfInts() const
{
    return value.LargestDefined() + 1;
}


void UTL_MapRowSite::DebugDump(FILE *the_file, int indent) const
{
    int i;
    for (i = 0; i < NumOfInts()-1; i++) 
        fprintf( the_file, "%d, ", value[i] );
    fprintf( the_file, "%d;\n", value[i] );
}

/*********************************************************************************************/

UTL_MapRow::UTL_MapRow() :
    BaseSharedObject(),
    mapRowSites(BASE_SHARED_SHMINFO)
{
}

UTL_MapRow::UTL_MapRow(const UTL_MapRow &mr)
  : BaseSharedObject(),
    mapRowSites(BASE_SHARED_SHMINFO, 1, mr.NumMapRowSites())
{
    int numMRS = mr.NumMapRowSites();
    for (int i = 0; i < numMRS; i++) {
        mapRowSites[i] = new (BASE_SHARED_SHMINFO)UTL_MapRowSite(*(mr.mapRowSites[i].dref()));
    }
}


UTL_MapRow::~UTL_MapRow()
{
    int size = NumMapRowSites();
    for (int i = 0; i < size; i++) {
        UTL_MapRowSite *mrs = mapRowSites[i].dref();
        if (mrs != NULL)
            delete mrs;
    }
    mapRowSites.Zap();
}


const UTL_MapRowSite *UTL_MapRow::GetMapRowSite(int zbSite) const
{
    if (ValidMapRowSiteIndex(zbSite)) 
        return mapRowSites[zbSite].dref();
    return NULL;
}

const IntArray *UTL_MapRow::GetMapRowSiteValues(int zbSite) const
{
    if (ValidMapRowSiteIndex(zbSite)) {
        UTL_MapRowSite *MRS = mapRowSites[zbSite].dref();
        if (MRS)
            return (MRS->GetValues());
    }
    return NULL;
}


bool UTL_MapRow::AddMapRowSite(int zbSite, const int *data, int size)
{
    int index = zbSite;
    if (!ValidMapRowSiteIndex(index)) //  || (data == NULL) || (size <= 0)) 
        return false;

    // create a new MapRowSite
    UTL_MapRowSite *newMRS = new(BASE_SHARED_SHMINFO) UTL_MapRowSite(data, size);
    if (index < NumMapRowSites())
    {
        UTL_MapRowSite *oldMapRow = mapRowSites[index].dref();
        if (oldMapRow) {
            delete oldMapRow;
            oldMapRow = NULL;
            //Notify(EV_INTERTOOL, STRUCTURE_CHANGED);
        }
    }        
    mapRowSites[index] = newMRS;
    return true;
}

void UTL_MapRow::DebugDump(FILE *the_file, int indent) const
{
    if (!the_file) return;

    fprintf( the_file, "%sMapRow {\n", Indent(indent) );
    int size = NumMapRowSites();
    int i, j;
    for (i = 0; i < size; i++) {
        UTL_MapRowSite *mrs = mapRowSites[i].dref();
        if (mrs) {
             fprintf( the_file, "%sSite[%d] = ", Indent(indent+1), i+1 );
             mrs->DebugDump(the_file, indent);
        }
    }
    fprintf( the_file, "%s}\n", Indent(indent));
}


/*********************************************************************************************/

UTL_PinMapRow::UTL_PinMapRow(const char *name) :
    BaseSharedObject(),
    mapRow()
{
    if (name && *name != '\0') 
        pin = EV_Pgid::NameToPin(name);
}


UTL_PinMapRow::UTL_PinMapRow(const UTL_PinMapRow& pmr)
  : BaseSharedObject(),
    pin(pmr.pin),
    mapRow()
{
    if (pmr.mapRow.dref())
        mapRow = new (BASE_SHARED_SHMINFO) UTL_MapRow(*(pmr.mapRow.dref()));
}


UTL_PinMapRow::~UTL_PinMapRow()
{
    if (!mapRow.IsNull())
        delete mapRow.dref();
}

const char *UTL_PinMapRow::GetPinName() const
{
    return EV_Pgid::PgidToName(pin);
}

bool UTL_PinMapRow::AddMapRowSite(int zbSite, const int *data, int size)
{
    if (mapRow.IsNull())
        mapRow = new (BASE_SHARED_SHMINFO) UTL_MapRow();
    return mapRow.dref()->AddMapRowSite(zbSite, data, size);
}


const UTL_MapRowSite *UTL_PinMapRow::GetMapRowSite(int zbSite) const
{
    if (mapRow.IsNull())
        return NULL;
    return mapRow.dref()->GetMapRowSite(zbSite);
}

const IntArray *UTL_PinMapRow::GetMapRowSiteValues(int zbSite) const
{
    if (mapRow.IsNull())
        return NULL;
    return mapRow.dref()->GetMapRowSiteValues(zbSite);
}


void UTL_PinMapRow::DebugDump(FILE *the_file, int indent) const
{
    if (!the_file) return;
    fprintf( the_file, "%sName = %s;\n", Indent(indent), GetPinName() );
    if (!mapRow.IsNull())
        mapRow.dref()->DebugDump(the_file, indent);
    
}
/*********************************************************************************************/

UTL_PinGroupMap::UTL_PinGroupMap(const Expr *ee, Loadboard &parentLoadbrd, bool autoCreatePins) :
    BaseSharedObject(),
    pinGrp(),
    parent(parentLoadbrd),
    pinMapRows(BASE_SHARED_SHMINFO)

{
    EV_Pgid pgid = ee->GetPgid ();
    pinGrp = new (BASE_SHARED_SHMINFO) Expr(*ee);
    if (autoCreatePins)
    {
        int size = 0;
        // Query list of all pgid in the group
        int *pgidList = ev_PG_Get_Pin_List(pgid, size);
        for (int pin = 0; pin < size; pin++)
        {
            const char *pinName = ev_PG_GetPinName(pgidList[pin]);
            if (pinName && pinName[0] != '\0')
                InsertPinMapRow(pin, pinName);
        }
    }
}                                                 


UTL_PinGroupMap::UTL_PinGroupMap(const UTL_PinGroupMap& pgm, Loadboard &parentLoadbrd)
  : BaseSharedObject(),
    pinGrp(),
    parent(parentLoadbrd),
    pinMapRows(BASE_SHARED_SHMINFO, 1, pgm.NumPinMapRows())
{
    pinGrp = new (BASE_SHARED_SHMINFO) Expr(*(pgm.GetPinGroupExpr()));
    int numPMR = pgm.NumPinMapRows();
    for (int i = 0; i < numPMR; i++) {
        pinMapRows[i] = new (BASE_SHARED_SHMINFO) UTL_PinMapRow(*pgm.pinMapRows[i].dref());
    }
}


UTL_PinGroupMap::~UTL_PinGroupMap()
{

    if (!pinGrp.IsNull())
        delete (pinGrp.dref());
    int numPMR = NumPinMapRows();
    for (int i = 0; i < numPMR; i++)
    {
        delete pinMapRows[i].dref();
        pinMapRows[i].SetNull();
    }
    pinMapRows.Zap();
}

bool UTL_PinGroupMap::IsPinInLoadboard(EV_Pgid &pin) const
{
    if (!parent.IsNull()) {
        // Get EV_Pgid for allpins in defined loadboard
        EV_Pgid grp = parent.dref()->GetGroupID();
        if (ev_PG_Element_Of(grp, pin) == TRUE) {
            return true;
        }
    }
    return false;
}

bool UTL_PinGroupMap::IsPinInGroup(EV_Pgid &pin) const
{
    // Get group pgid
    int pgID = GetPgid();
    if (ev_PG_Element_Of(pgID, pin) == TRUE) 
        return true;
    return false;
}

bool UTL_PinGroupMap::ValidPin(const char *pinName)
{
    EV_Pgid pin = EV_Pgid::NameToPin(pinName);
    EV_String msg("Error in ValidPin()\n");
    // does this pin belong to the group?
    if (IsPinInGroup(pin)) {
        // does this pin belong to this adapterboard?
        if (IsPinInLoadboard(pin)) {
            return true;
        } else {
            // Pin name not in active loadboard
            msg.concatSprintf("Pin %s is not defined in the current Adapterboard\n", pinName);
            tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());
        }
    } else {
        // pin is not part of group
        msg.concatSprintf("Pin %s is not part of the group %s\n", pinName, pinGrp.dref()->GetString());
        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                          "ERROR_1_STR",
                          0, __FILE__, __LINE__, msg.getString());
    }
    return false;
}


void UTL_PinGroupMap::ReLoadingPinGroup()
{
    // Get Number of pins in this pingroupMap then validate one by one
    int numPins = NumPinMapRows();
    for (int pin = numPins-1; pin >= 0; pin--)
    {
        const char *pinName = GetPinMapName(pin);
        if (!ValidPin(pinName))
            DeletePinMapRow(pin);
    }
}


bool UTL_PinGroupMap::InsertPinMapRow(int index, const char *pinName, bool validatePins)
{
    if (!ValidPinMapRowIndex(index))
        return false;

    UTL_PinMapRow *newPMR = NULL;
    EV_String msg("Error in InsertPinMapRow()\n");
    // Does the pins already exist in this groupMap?
    if (!GetPinMapRow(pinName)) {
        // Do we need to validate the pins?
        bool createIt = true;
        if (validatePins) {
            if (!ValidPin(pinName))
                createIt = false;
        }
        if (createIt)
        {
            newPMR = new(BASE_SHARED_SHMINFO) UTL_PinMapRow(pinName);
            if (index < NumPinMapRows())
                pinMapRows.Skootch(index);
            pinMapRows[index] = newPMR;
            return true;
        }
    } else { // pin already exist in pin group map
        msg.concatSprintf("Pin %s map information is already defined in group map %s\n", pinName, pinGrp.dref()->GetString());
        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                        "ERROR_1_STR",
                        0, __FILE__, __LINE__, msg.getString());

    }
    return false;
}


bool UTL_PinGroupMap::DeletePinMapRow(int index)
{
    int numPMR = NumPinMapRows();
    if (index >= 0 && index < numPMR)
    {
        UTL_PinMapRow *PMR = pinMapRows[index].dref();
        if (PMR) {
            pinMapRows.Squeeze(index);
            delete PMR;
            return true;
        }
    }
    return false;
}


Expr *UTL_PinGroupMap::GetPinGroupExpr() const {
    return pinGrp.dref();
}


const char *UTL_PinGroupMap::GetPinGroupName() const {
    const Expr * ee = GetPinGroupExpr();
    const char *name = ee ? ee->DisplayCell(ev_ShowValue): "";
    return name;
}



EV_Pgid UTL_PinGroupMap::GetPgid() const {
    const Expr *ee = GetPinGroupExpr ();
    if (ee != NULL) {
        return (ee -> GetPgid ());
    }
    return (EV_Pgid::NIL);
}

UTL_PinMapRow *UTL_PinGroupMap::GetPinMapRow(int index)
{
    int numPMR = NumPinMapRows();
    if (index >= 0 && index < numPMR)
    {
        return pinMapRows[index].dref();
    }
    return NULL;
}

const char *UTL_PinGroupMap::GetPinMapName(int index) const
{
    if (index >= 0 && index < NumPinMapRows())
        return pinMapRows[index].dref()->GetPinName();
    return NULL;
}

const UTL_PinMapRow *UTL_PinGroupMap::GetPinMapRow(const char *pinName) const
{
    int numPMR = NumPinMapRows();
    EV_Pgid pin = EV_Pgid::NameToPin(pinName);
    for (int i = 0; i < numPMR; i++)
    {
        UTL_PinMapRow *PMR = pinMapRows[i].dref();
        if (PMR) {
            if (PMR->GetPin() == pin)
                return PMR;
        }
    }
    return NULL;
}

bool UTL_PinGroupMap::InsertPinMapRowSite(int pinIndex, int zbSite, const int *data, int size)
{
    int numPMR = NumPinMapRows();
    if (pinIndex >= 0 && pinIndex < numPMR)
    {
        UTL_PinMapRow *PMR = pinMapRows[pinIndex].dref();
        if (PMR)
            return PMR->AddMapRowSite(zbSite, data, size);
    }
    return false;
}




const IntArray *UTL_PinGroupMap::GetPinMapRowSiteValues(int pinIndex, int zbSite) const
{
    int numPMR = NumPinMapRows();
    if (pinIndex >= 0 && pinIndex < numPMR)
    {
        UTL_PinMapRow *PMR = pinMapRows[pinIndex].dref();
        if (PMR) 
            return PMR->GetMapRowSiteValues(zbSite);
    }
    return NULL;
}


void UTL_PinGroupMap::DebugDump(FILE *the_file, int indent) const
{
    if (!the_file) return;

    Expr *pinGrpExpr = GetPinGroupExpr();
    if (pinGrpExpr) {
        fprintf( the_file, "%s;\n", pinGrpExpr->GetString());
        int numPinsMapRows = NumPinMapRows();
        for (int j = 0; j < numPinsMapRows; j++) {
            UTL_PinMapRow *PMR = pinMapRows[j].dref();
            if (PMR) {
                fprintf( the_file, "%sPin[%d] { \n", Indent(indent), j);
                PMR->DebugDump( the_file, indent+1 );
                fprintf( the_file, "%s}\n", Indent(indent));      // end pin blk
            }
        }
    }
    
}


IntArray *UTL_PinGroupMap::GetValuesForGroup(int zbSite) const
{
    set<int> loopVal;

    int numPMR = NumPinMapRows();
    for (int pinIndex = 0; pinIndex < numPMR; pinIndex++)
    {
        const IntArray *value = GetPinMapRowSiteValues(pinIndex, zbSite);
        if (value) {
            for (int i = 0; i < value->GetSize(); i++)
                loopVal.insert((*value)[i]);
        }
    }   
    IntArray *ret = new (BASE_SHARED_SHMINFO)IntArray(BASE_SHMINFO);
    set<int>::iterator loopIter;
    int i = 0;
    for (loopIter = loopVal.begin(); loopIter != loopVal.end(); loopIter++) {
        (*ret)[i++] = *loopIter;
    }
    return ret;
}

////////////////////////////////////////////////////////////////////

using namespace UTL;
int UTL_SerMap::currentSMIterIndex = -1;
int UTL_SerMap::currentSMIterMaxIndex = -1;
char *UTL_SerMap::currentSMIterName = NULL;
SerMapIter *UTL_SerMap::pCurrentSMIter = NULL;

void UTL_SerMap::SetSerMapIter(SerMapIter *it)
{
    pCurrentSMIter = it;
}


void UTL_SerMap::SetSerMapIterName(const char *name)
{
    if (currentSMIterName) {
        delete []currentSMIterName;
        currentSMIterName = NULL;
    }
    if (name && *name != '\0') {
        currentSMIterName = new char[strlen(name)+1];
        strcpy(currentSMIterName, name);
    } 
}


void UTL_SerMap::SetSerMapIterCurrentLoopIndex(int index)
{
    currentSMIterIndex = index;
}


void UTL_SerMap::SetSerMapIterMaxLoopIndex(int max)
{
    currentSMIterMaxIndex = max;
}


UTL_SerMap::UTL_SerMap(Loadboard &parentLoadbrd) 
  : BaseSharedObject (),
    parent(parentLoadbrd),
    dirty(true),
    serMapName(),
    serMapType(SERMAP_UNDEFINED),
    referenceExpr(),
    serMapRow(), 
    userExpr(BASE_SHARED_SHMINFO),
    pinGrpMap(BASE_SHARED_SHMINFO),
    loopSet(),
    iteratorData()
{
    numSites = parentLoadbrd.GetMaxSite();
}

UTL_SerMap::UTL_SerMap(const char *name, Loadboard &parentLoadbrd) 
  : BaseSharedObject(), 
    parent(parentLoadbrd),
    dirty(true),
    serMapType(SERMAP_UNDEFINED), 
    referenceExpr(),
    serMapRow(), 
    userExpr(BASE_SHARED_SHMINFO), 
    pinGrpMap(BASE_SHARED_SHMINFO),
    loopSet(),
    iteratorData()
{
    // To avoid duplicate name
    SetName(name);
    numSites = parentLoadbrd.GetMaxSite();
}


UTL_SerMap::UTL_SerMap(const UTL_SerMap& ot, const char *newName)
  : BaseSharedObject (),
    parent(ot.parent),
    dirty(true),
    serMapType(ot.serMapType),
    userExpr(BASE_SHARED_SHMINFO),
    pinGrpMap(BASE_SHARED_SHMINFO),
    loopSet(),
    iteratorData()
{
    numSites = parent.dref()->GetMaxSite();
    if (ot.referenceExpr.dref())
        referenceExpr = new (BASE_SHARED_SHMINFO) Expr(*(ot.referenceExpr.dref()));
    if (ot.serMapRow.dref())
        serMapRow = new (BASE_SHARED_SHMINFO) UTL_MapRow(*(ot.serMapRow.dref()));
    int i;
    if (ot.NumOfUserExpressions() != 0) {
        userExpr.PreSize(ot.NumOfUserExpressions());
        for (i = 0; i < ot.NumOfUserExpressions(); i++) {
            const UTL_UserExpression *uexpr = ot.GetUserExpression(i);
            if (uexpr)
                userExpr[i] = new (BASE_SHARED_SHMINFO)UTL_UserExpression(*uexpr);
        }
    }
    if (ot.NumOfPinGroupMaps() != 0) {
        pinGrpMap.PreSize(ot.NumOfPinGroupMaps());
        for (i = 0; i < ot.NumOfPinGroupMaps(); i++) {
            const UTL_PinGroupMap *pgm = ot.GetPinGroupMap(i);
            if (pgm)
                pinGrpMap[i] = new (BASE_SHARED_SHMINFO)UTL_PinGroupMap(*pgm, *(parent.dref()));
        }
    }

    if (newName && *newName) 
        SetName(newName);
    else
        SetName(ot.serMapName);
}

UTL_SerMap::UTL_SerMap(const UTL_SerMap& ot, Loadboard &parentLoadbrd, const char *newName)
  : BaseSharedObject (),
    parent(parentLoadbrd),
    dirty(true),
    serMapType(ot.serMapType),
    userExpr(BASE_SHARED_SHMINFO),
    pinGrpMap(BASE_SHARED_SHMINFO),
    loopSet(),
    iteratorData()
{
    numSites = parentLoadbrd.GetMaxSite();
    if (ot.referenceExpr.dref())
        referenceExpr = new (BASE_SHARED_SHMINFO) Expr(*(ot.referenceExpr.dref()));
    if (ot.serMapRow.dref())
        serMapRow = new (BASE_SHARED_SHMINFO) UTL_MapRow(*(ot.serMapRow.dref()));
    int i;
    if (ot.NumOfUserExpressions() != 0) {
        userExpr.PreSize(ot.NumOfUserExpressions());
        for (i = 0; i < ot.NumOfUserExpressions(); i++) {
            const UTL_UserExpression *uexpr = ot.GetUserExpression(i);
            if (uexpr)
                userExpr[i] = new (BASE_SHARED_SHMINFO)UTL_UserExpression(*uexpr);
        }
    }
    if (ot.NumOfPinGroupMaps() != 0) {
        pinGrpMap.PreSize(ot.NumOfPinGroupMaps());
        for (i = 0; i < ot.NumOfPinGroupMaps(); i++) {
            const UTL_PinGroupMap *pgm = ot.GetPinGroupMap(i);
            if (pgm)
                pinGrpMap[i] = new (BASE_SHARED_SHMINFO)UTL_PinGroupMap(*pgm, *(parent.dref()));
        }
    }

    if (newName && *newName) 
        SetName(newName);
    else
        SetName(ot.serMapName);
}


UTL_SerMap::~UTL_SerMap()
{
    serMapName.free();
    if (!referenceExpr.IsNull())
        delete referenceExpr.dref();

    int size = NumOfUserExpressions();
    for (int i = 0; i < size; i++) {
        delete userExpr[i].dref();
        userExpr[i].SetNull();
    }
    if (!serMapRow.IsNull())
        delete serMapRow.dref();

    size = NumOfPinGroupMaps();
    for (int i = 0; i < size; i++) {
        delete pinGrpMap[i].dref();
        pinGrpMap[i].SetNull();
    }
}


//------- Use to create sermap name or user expression name --------------------
//------------------------------------------------------------------------------
// This function will create a unique name by appending defaultName with its
// order number if fromName is empty.
// It first start out with current order, then check if this name already
// exist, if so, it will increment index# and check again till nothing is found
// If fromName is not NULL, uses that instead of defaultName
EV_String UTL_SerMap::CreateUniqueName(const char *defaultName, const char *fromName, bool displayError)
{
  EV_String tempName(defaultName);
  bool isSerMapName = (strcmp(defaultName, DefaultSerMapName) == 0) ? true : false;
  bool found = false;
  int numToAppend = 1; 

  bool goodName = true;
  bool duplicateName = false;
  if (fromName != NULL  &&  *fromName != '\0') {

    tempName = fromName;

    // see if the name is already exists
    if (isSerMapName) {
        if (parent->GetSerMap(fromName))
            duplicateName = true;
    } else {
        if (this->GetUserExpression(fromName))
            duplicateName = true;
    }
    if (!duplicateName)
    {
      // Make sure the name conforms to the rule that it must consist of only letters,
      // digits and underscores, and it must begin with a letter. Remove any leading
      // invalid characters, and replace any internal or trailing invalid characters
      // with underscores. 
      int len = strlen(fromName);
      int firstGoodChar = -1;
      for (int i = 0; i < len; i++) {
        bool goodChar = false;
        if (i == 0) {
          if (isalpha(fromName[i]))
            goodChar = true;
        }
        else if (isalnum(fromName[i])  ||  fromName[i] == '_')
          goodChar = true;
        
        if (!goodChar) {
          goodName = false;
          if (i > 0)
            tempName.replace(i, '_');
        }
        else if (firstGoodChar == -1) 
          firstGoodChar = i;
      }
      if (firstGoodChar != 0)
        tempName.removeHead(firstGoodChar + 1);
      
      // see if the name is already unique
      if (isSerMapName) {
          if (parent->GetSerMap(tempName.getString()) == NULL)
              found = true;
      } else {
          if (this->GetUserExpression(tempName.getString()) == NULL)
              found = true;
      }
    }
  }

  int tempLen = tempName.length();
  
  while (!found) {
    EV_String digit;
    digit.sprintf("_%d", numToAppend++);
    if (tempName.length() == tempLen)
      tempName.concat(digit);
    else 
      tempName.replace(tempLen, digit);
    

    if (isSerMapName) {
        if (parent->GetSerMap(tempName.getString()) == NULL)
            found = true;
    } else {
        if (this->GetUserExpression(tempName.getString()) == NULL)
            found = true;
    }
  }

  // if we were given a bad name or a duplicate name, inform the user
  if (duplicateName || !goodName) {
    EV_String msg("Error in CreateUniqueName:\n");
    if (duplicateName) {
      msg.concatSprintf("There is already a %s named %s in the %s named %s.\n",
                        (isSerMapName) ? "serialization map" : "user expression", 
                        fromName, (isSerMapName) ? "adapterboard" : "serialization map", 
                        (isSerMapName) ? parent->GetName() : GetName());
      if (isSerMapName) {
          msg.concatSprintf("There is already a serialization map named %s in the adapterboard named %s.\n",
                        fromName, parent->GetName());
          msg.concatSprintf("Serialization map names within the adapterboard must be unique.\n");
      } else {
          msg.concatSprintf("There is already a user expression named %s in the serialization map named %s.\n",
                        fromName, this->GetName());
          msg.concatSprintf("UserExpression names within the serialization map must be unique.\n");
      }
    }
    else { // bad name
        if (isSerMapName) 
            msg.concatSprintf("%s is an invalid serialization map name. \n%s\n%s\n", fromName,
                        "Serialization map names must contain only letters, digits",
                        "and underscores, and must begin with a letter.");
        else
            msg.concatSprintf("%s is an invalid user expression name. \n%s\n%s\n", fromName,
                        "User expression names must contain only letters, digits",
                        "and underscores, and must begin with a letter.");
    }
    
    msg.concatSprintf("%s %s has been named %s.", (isSerMapName) ? "Serialization map" : "User expression", fromName, tempName.getString());
    if (displayError)
        tr_error_handler(EVERROR, DEVICE_SUPPORT, ERR_TR, "ERROR_1_STR", 0,
                     __FILE__, __LINE__, msg.getString());
  }

  return tempName;
}


void UTL_SerMap::SetName(const char *name)
{
    // if name is empty, return and don't do anything
    if (!name || (name && *name == '\0'))
        return;
    // if the name is the same as what we already have, there's nothing to do
    const char *curName = GetName();
    if (name != NULL  &&  curName != NULL && strcmp(name, curName) == 0) 
        return; 


    std::string oldName;
    if (serMapName.dref())
        oldName = serMapName.dref();

    EV_String tempName;
    // This will make sure the name conforms to the rules, modify it so it does if
    // needed, and create a unique name based on that if there is already a sermap
    // with that name.
    tempName = CreateUniqueName(DefaultSerMapName, name);
    serMapName.strcpy(tempName.getString(), BASE_SHARED_SHMINFO);

    if (emptyStr(oldName.c_str()))
        AddToActiveList(tempName.getString());
    else
        UpdateActiveList(oldName.c_str(), tempName);
    NotifyChange();
}


const char *UTL_SerMap::GetTypeStr() const
{
    switch (serMapType) {
    case SITES_ONLY:
        return "SerMapSitesOnly";
    case PINS_AND_SITES:
        return "SerMapPinsAndSites";
    case REFERENCE:
        return "SerMapRef";
    default:
        return "Unknown";
    }
}



UTL_SerMap::SerMapType UTL_SerMap::GetType() const
{
    return serMapType;
}

UTL_SerMap::SerMapType UTL_SerMap::GetTypeForStr(const char *type) const
{
    static const char *SerMapTypeStrArr[] = {
        "SerMapSitesOnly",
        "SerMapPinsAndSites",
        "SerMapRef"
    };

    for (int i = 0; i < EV_DIM(SerMapTypeStrArr); i++) {
        if (strcmp(SerMapTypeStrArr[i], type) == 0)
           return (SerMapType)i;
    }
    return SERMAP_UNDEFINED;
}

        

void UTL_SerMap::SetTypeStr(const char *type)
{
    SerMapType tt = GetTypeForStr (type);
    if (tt >= SITES_ONLY);
	serMapType = tt;
}

void UTL_SerMap::SetType(UTL_SerMap::SerMapType type)
{
    // Check if sermap has been switch from pinSite base to site based or via versa
    if (serMapType != SERMAP_UNDEFINED && serMapType != type)
    {
        // taken care of switching type
        if (serMapType == SITES_ONLY) {
            if (!serMapRow.IsNull()) {
                delete serMapRow.dref();
                serMapRow.SetNull();
            }
        } else if (serMapType == PINS_AND_SITES) {
            int size = NumOfPinGroupMaps();
            for (int i = 0; i < size; i++) {
                delete pinGrpMap[i].dref();
                pinGrpMap[i].SetNull();
            }
        } else if (serMapType == REFERENCE) {
            delete referenceExpr.dref();
            referenceExpr.SetNull();
        }
    }
    serMapType = type;
    if (strcmp(GetTypeStr(), "Unknown") == 0)
        serMapType = SERMAP_UNDEFINED;
    NotifyChange();
}


void UTL_SerMap::SetReferenceExpr(const char *refStr)
{
    EV_String msg("Error in SetReferenceExpr()\n");
    if ((NumOfUserExpressions() > 0) || (NumOfPinGroupMaps() > 0) || (GetMapRow() != NULL))
    {
        msg.concatSprintf("SetReferenceExpr() is not valid for %s %s\n", GetTypeStr(), GetName());

        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                            "ERROR_1_STR",
                            0, __FILE__, __LINE__, msg.getString());
    } else {
        if (refStr)  {
            if (referenceExpr.IsNull()) {
                referenceExpr = new (BASE_SHARED_SHMINFO) Expr();
                referenceExpr->FixType(EXPR_STRING);
            }
            referenceExpr.dref()->Change(refStr);
        }
    }
    NotifyChange();
}

const char* UTL_SerMap::GetReferenceStr(ev_ExprDisplayMode displayMode) const
{
    const char *str = NULL;
    if (!referenceExpr.IsNull())
        str = referenceExpr.dref()->DisplayCell(displayMode);
    return str;
}

const char* UTL_SerMap::GetReferenceValue() const
{
    const char *str = NULL;
    if (!referenceExpr.IsNull())
        str = referenceExpr.dref()->GetValue(NATURAL_FORMAT);
    return str;
}

bool UTL_SerMap::InsertUserExpression(int index, const char *exprName, const char *expr)
{
    if (!ValidUserExpressionIndex(index))
        return false;
    UTL_UserExpression *uexpr = NULL;
    EV_String msg("Error in InsertUserExpression()\n");
    if (GetReferenceExpr() != NULL)
    {
        msg.concatSprintf("InsertUserExpression is not valid for Serialization Map Reference %s\n", GetName());
        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                            "ERROR_1_STR",
                            0, __FILE__, __LINE__, msg.getString());
        return false;
    }
    if (exprName && *exprName != '\0')
    {
        // Search if exprName already existed?
        EV_String tempName(exprName);
        if (GetUserExpression(exprName) != NULL) // if so, rename it
            tempName = CreateUniqueName(DefaultUserExprName, exprName);
        // create a new userexpression
        if (expr)
            uexpr = new(BASE_SHARED_SHMINFO) UTL_UserExpression(tempName.getString(), expr);
        else
            uexpr = new(BASE_SHARED_SHMINFO) UTL_UserExpression(tempName.getString());
        if (index < NumOfUserExpressions())
            userExpr.Skootch(index);
        userExpr[index] = uexpr;
        NotifyChange(STRUCTURE_CHANGED);
        return true;
    }
    return false;

}


bool UTL_SerMap::AppendUserExpression(const char *exprName, const char *expr)
{
    return InsertUserExpression(NumOfUserExpressions(), exprName, expr);

}

bool UTL_SerMap::DeleteUserExpression(int index)
{
    if (ValidUserExpressionIndex(index))
    {
        UTL_UserExpression *uexpr = userExpr[index].dref();
        if (uexpr) {
            userExpr.Squeeze(index);
            delete uexpr;
            NotifyChange(STRUCTURE_CHANGED);
            return true;
        }
    }
    return false;
}



UTL_UserExpression *UTL_SerMap::GetUserExpression(int idx)
{
    UTL_UserExpression *uexpr = NULL;
    if (ValidUserExpressionIndex(idx)) 
        uexpr = userExpr[idx].dref();
    return uexpr;

}


const UTL_UserExpression *UTL_SerMap::GetUserExpression(int idx) const
{
    UTL_UserExpression *uexpr = NULL;
    if (ValidUserExpressionIndex(idx)) 
        uexpr = userExpr[idx].dref();
    return uexpr;

}


const UTL_UserExpression *UTL_SerMap::GetUserExpression(const char *exprName) const
{
    UTL_UserExpression *uexpr = NULL;
    int numUExpr = NumOfUserExpressions();
    for (int i = 0; i < numUExpr; i++)
    {
        uexpr = userExpr[i].dref();
        if (strcmp(uexpr->GetName(), exprName) == 0)
            return uexpr;
    }
    return NULL;

}

void UTL_SerMap::SetUserExprName(int which, const char *name)
{
    if (ValidUserExpressionIndex(which) && (name && name[0] != '\0') )
    {
        UTL_UserExpression *uexpr = userExpr[which].dref();
        if (uexpr) {
            if (strcmp(uexpr->GetName(), name) != 0) {
                EV_String tempName = CreateUniqueName(DefaultUserExprName, name);
                uexpr->SetName(tempName.getString());
                NotifyChange();
            }
        }
    }

}
const char *UTL_SerMap::GetUserExprName(int which) const
{
    if (ValidUserExpressionIndex(which)) 
        return (userExpr[which].dref()->GetName());
    return NULL;
}


const Expr *UTL_SerMap::GetUserExprExpression(const char *exprName) const
{
    const UTL_UserExpression *uexpr = GetUserExpression(exprName);
    if (uexpr != NULL) 
        return (uexpr->GetExpression());
    return NULL;
}


UTL_MapRow *UTL_SerMap::AddMapRow()
{
    EV_String msg("Error in AddMapRow()\n");
     if ((GetReferenceExpr() != NULL) || (NumOfPinGroupMaps() > 0))
     {
         msg.concatSprintf("AddMapRowSite() is not valid for %s %s\n", GetTypeStr(), GetName());
         tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());
         return NULL;
     }
     if (serMapRow.IsNull()) {
         serMapRow = new(BASE_SHARED_SHMINFO) UTL_MapRow();
         SetDirty(true);
     }
     NotifyChange();
     return serMapRow.dref();
}

bool UTL_SerMap::AddMapRowSite(int zbSite, const int *data, int size)
{
    EV_String msg("Error in AddMapRowSite()\n");
    if ((GetReferenceExpr() != NULL) || (NumOfPinGroupMaps() > 0))
    {
        msg.concatSprintf("AddMapRowSite() is not valid for %s %s\n", GetTypeStr(), GetName());
        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                             "ERROR_1_STR",
                             0, __FILE__, __LINE__, msg.getString());
        return false;
    }
    if (serMapRow.IsNull()) 
        serMapRow = new(BASE_SHARED_SHMINFO) UTL_MapRow();
    if (serMapRow.dref()->AddMapRowSite(zbSite, data, size) == true) {
        SetDirty(true);
        return true;
    }
    return false;
}

const UTL_MapRowSite *UTL_SerMap::GetMapRowSite(int zbSite) const
{
    if (serMapRow.IsNull())
        return NULL;
    return serMapRow.dref()->GetMapRowSite(zbSite);
}

const IntArray *UTL_SerMap::GetMapRowSiteValues(int zbSite) const
{
    if (serMapRow.IsNull())
         return NULL;
    return serMapRow.dref()->GetMapRowSiteValues(zbSite);
}


bool UTL_SerMap::InsertPinGroupMap(int index, const Expr *ee, bool autoCreatePins)
{
    if (!ValidPinGroupMapIndex(index))
        return false;
    // Make sure this pinGroup does not exist yet
    EV_String msg("Error in InsertPinGroupMap\n");
    if ((GetReferenceExpr() != NULL) || (GetMapRow() != NULL))
    {
        msg.concatSprintf("InsertPinGroupMap() is not valid for %s %s\n", GetTypeStr(), GetName());
        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());
        return false;
    }
    EV_Pgid pg = ee->GetPgid();
    const UTL_PinGroupMap *pgm = GetPinGroupMapForGroupID(pg);
    if ( pgm == NULL) {
        UTL_PinGroupMap *newPGMap = new (BASE_SHARED_SHMINFO) UTL_PinGroupMap(ee, *(parent.dref()), autoCreatePins);
        // Validate if newPGMap is ok
        int size = 0;
        int *pgidList = ev_PG_Get_Pin_List(pg, size);
        if (autoCreatePins && newPGMap && newPGMap->NumPinMapRows() != size)
        {
            delete newPGMap;
            return false;
        }
        if (index < NumOfPinGroupMaps())
            pinGrpMap.Skootch(index);
        pinGrpMap[index] = newPGMap;
        SetDirty(true);
        NotifyChange(STRUCTURE_CHANGED);
        return true;
    } else { // this pin group map is already existed
        const char *tmpName = pgm->GetPinGroupName();
        msg.concatSprintf("PinGroupMap %s is already defined in the Serialization Map %s\n", tmpName, GetName());
        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());
    }
    return false;
 }

bool UTL_SerMap::DeletePinGroupMap(int index)
{
    if (ValidPinGroupMapIndex(index))
    {
        UTL_PinGroupMap *PGM = pinGrpMap[index].dref();
        if (PGM) {
            pinGrpMap.Squeeze(index);
            delete PGM;
            SetDirty(true);
            NotifyChange(STRUCTURE_CHANGED);
            return true;
        }
    }
    return false;   
}


UTL_PinGroupMap *UTL_SerMap::GetPinGroupMap(int idx)
{
    UTL_PinGroupMap *pgm = NULL;
    if (ValidPinGroupMapIndex(idx))
        pgm = pinGrpMap[idx].dref();
    return pgm;
}

const UTL_PinGroupMap *UTL_SerMap::GetPinGroupMap(int idx) const
{
    UTL_PinGroupMap *pgm = NULL;
    if (ValidPinGroupMapIndex(idx))
        pgm = pinGrpMap[idx].dref();
    return pgm;
}

const char *UTL_SerMap::GetPinGroupName(int grpIndex) const
{
    const char *name = NULL;
    if (ValidPinGroupMapIndex(grpIndex))
        if (pinGrpMap[grpIndex].dref())
            name = pinGrpMap[grpIndex].dref()->GetPinGroupName();
    return name;
}


const char *UTL_SerMap::GetPinGroupName(int grpIndex, int pinIndex) const
{
    const char *name = NULL;
    if (ValidPinGroupMapIndex(grpIndex)) {
        if (pinIndex < 0) {
            if (pinGrpMap[grpIndex].dref())
                name = pinGrpMap[grpIndex].dref()->GetPinGroupName();
        } else {
            const UTL_PinMapRow *pmr = GetPinMapRow(grpIndex, pinIndex);
            name = pmr ? pmr->GetPinName() : NULL;
        }
    }
    return name;
}

const UTL_PinGroupMap *UTL_SerMap::GetPinGroupMapForGroupID(EV_Pgid &PID) const
{
    int numPGM = NumOfPinGroupMaps();
    for (int i = 0; i < numPGM; i++) {
        EV_Pgid pgid = GetPinGroupPgid(i);
        if ((pgid != EV_Pgid::NIL) && (pgid == PID)) {
            return pinGrpMap[i].dref();
        }
    }
    return NULL;
}



Expr *UTL_SerMap::GetPinGroupExpr(int idx) const
{
    if (ValidPinGroupMapIndex(idx)) {
        UTL_PinGroupMap *pgm = pinGrpMap[idx].dref();
        if (pgm != NULL)
            return pgm->GetPinGroupExpr();
    }
    return NULL;
}

EV_Pgid UTL_SerMap::GetPinGroupPgid(int idx) const
{

    if (ValidPinGroupMapIndex(idx)) {
        UTL_PinGroupMap *pgm = pinGrpMap[idx].dref();
        if (pgm != NULL)
            return pgm->GetPgid();
    }
    return (EV_Pgid::NIL);
}

int UTL_SerMap::NumMapRowSites() const
{
    if (!serMapRow.IsNull())
        return serMapRow.dref()->NumMapRowSites(); 
    return 0;
}


bool UTL_SerMap::InsertPinMapRow(int grpIndex, int pinIndex, const char *pinName, bool validatePins)
{
    if (ValidPinGroupMapIndex(grpIndex)) {
        UTL_PinGroupMap *PGM = pinGrpMap[grpIndex].dref();
        if (PGM) { 
            if (PGM->InsertPinMapRow(pinIndex, pinName, validatePins))
            {
                SetDirty(true);
                return true;
            }
        }
    }
    return false;


}


const UTL_PinMapRow *UTL_SerMap::GetPinMapRow(int grpIndex, int pinIndex) const
{
    if (ValidPinGroupMapIndex(grpIndex)) {
        UTL_PinGroupMap *PGM = pinGrpMap[grpIndex].dref();
        if (PGM) 
            return PGM->GetPinMapRow(pinIndex);
    }
    return NULL;
}


bool UTL_SerMap::InsertPinMapRowSite(int grpIndex, int pinIndex, int zbSite, const int *data, int size)
{
    if (ValidPinGroupMapIndex(grpIndex)) {
        UTL_PinGroupMap *PGM = pinGrpMap[grpIndex].dref();
        if (PGM) {
            if ( PGM->InsertPinMapRowSite(pinIndex, zbSite, data, size) ) {
                SetDirty(true);
                return true;
            }
        }
    }
    return false;

}

const IntArray *UTL_SerMap::GetPinMapRowSiteValues(int grpIndex, int pinIndex, int zbSite) const
{
    if (ValidPinGroupMapIndex(grpIndex)) {
        UTL_PinGroupMap *PGM = pinGrpMap[grpIndex].dref();
        if (PGM) 
            return PGM->GetPinMapRowSiteValues(pinIndex, zbSite);
    }
    return NULL;

}

IntArray *UTL_SerMap::GetMapRowSiteValuesForGroup(int grpIndex, int zbSite) const
{

    if (ValidPinGroupMapIndex(grpIndex)) {
        UTL_PinGroupMap *PGM = pinGrpMap[grpIndex].dref();
        if (PGM) 
            return PGM->GetValuesForGroup(zbSite);
    }
    return NULL;
}


void UTL_SerMap::DebugDump(FILE* the_file, int indent) const
{
    fprintf( the_file, "%sDebugDump SerializationMap {\n", Indent(indent) );
    fprintf( the_file, "%sName = %s;\n", Indent(indent+1),  EV_NS(GetName()) );
    fprintf( the_file, "%sType = %s;\n", Indent(indent+1),  EV_NS(GetTypeStr()));

    if ((GetType() == REFERENCE) && (GetReferenceExpr() != NULL)){
        fprintf( the_file, "%sReference = ", Indent(indent+1)); 
        referenceExpr.dref()->DebugDump(the_file, 0);
    } else {
        for (int i = 0; i < NumOfUserExpressions(); i++)
        {
            fprintf( the_file, "%sUserExpresssion[%d] {\n", Indent(indent+1), i);
            UTL_UserExpression *uexpr = userExpr[i].dref();
            uexpr->DebugDump(the_file, indent+1);
        }
        if ((GetType() == SITES_ONLY) && (GetMapRow() != NULL))
            serMapRow.dref()->DebugDump(the_file, indent+1);
        else { 
            int numPGM = NumOfPinGroupMaps();
            for (int i = 0; i < numPGM; i++) {
                UTL_PinGroupMap *pgm = pinGrpMap[i].dref();
                if (pgm) {
                    fprintf( the_file, "%sPinGroupMap[%d] {\n", Indent(indent+1), i);
                    fprintf( the_file, "%sPinGroup = ", Indent(indent+2) ); 
                    pgm->DebugDump( the_file, indent+2 );
                    fprintf( the_file, "%s}\n", Indent(indent+1)); // end grp blk
                }
            }
        }
    }
    fprintf( the_file, "%s}\n", Indent(indent));
}


bool UTL_SerMap::IsEmpty()
{
    if (serMapType == UTL_SerMap::PINS_AND_SITES) {
        if (NumOfPinGroupMaps() > 0)
            return false;
    } else if (serMapType == UTL_SerMap::SITES_ONLY) {
        if (NumMapRowSites() > 0)
            return false;
    } 
    if ((NumOfUserExpressions() > 0) || (!referenceExpr.IsNull()))
        return false;
    return true;
}

void UTL_SerMap::ReLoadingSerMap()
{
    // Resolve unsolve pin group 
    int numPGM = NumOfPinGroupMaps();
    for (int i = 0; i < numPGM; i++) {
        UTL_PinGroupMap *pgm = pinGrpMap[i].dref();
        if (pgm) 
            pgm->ReLoadingPinGroup();
    }
}

//------------------------------------------------------------------------------
void UTL_SerMap::AddToActiveList(const char *name) const
{
    if (emptyStr(name))
        return;

    UTL_SerMapBaseSymbol *obj =
        static_cast<UTL_SerMapBaseSymbol *>(TR_FindSymbol(name, EV_SERMAP));

    // create new symbol for the sermap name if not found
    if (!obj) {
        obj = new(BASE_SHMINFO) UTL_SerMapBaseSymbol(name);
        if (!obj)
            return;
    }

    obj->add();
}

//------------------------------------------------------------------------------
void UTL_SerMap::RemoveFromActiveList(const char *name, UTL_SerMapBaseSymbol *obj) const
{
    if (!obj && !emptyStr(name))
        obj = static_cast<UTL_SerMapBaseSymbol *>(TR_FindSymbol(name, EV_SERMAP));

    // remove from the list and if the list is empty destroy it
    if (obj && obj->remove())
        obj->Destruct();
}


//------------------------------------------------------------------------------
void UTL_SerMap::UpdateActiveList(const char *oldName, const char *newName)
{
    if (!emptyStr(oldName)) {
        UTL_SerMapBaseSymbol *obj =
            static_cast<UTL_SerMapBaseSymbol *>(TR_FindSymbol(oldName, EV_SERMAP));

        if (obj) {
            // rename BaseSymbol if oldName is used only once and newName is not used
            if (obj->refCount() == 1 && !emptyStr(newName) && !TR_FindSymbol(newName)) {
                obj->Rename(newName);
                return;
            }

            // remove old one
            RemoveFromActiveList(0, obj);
        }
    }

    // add new one
    if (!emptyStr(newName))
        AddToActiveList(newName);
}


bool UTL_SerMap::ValidUserExpressionIndex(int index) const
{
    return (index >= 0 && index <= NumOfUserExpressions()); 
}

bool UTL_SerMap::ValidPinGroupMapIndex(int index) const
{
    return (index >= 0 && index <= NumOfPinGroupMaps()); 
}

int UTL_SerMap::NumOfUserExpressions() const 
{
    return userExpr.LargestDefined() + 1; 
}

int UTL_SerMap::NumOfPinGroupMaps() const       
{
    return pinGrpMap.LargestDefined() + 1; 
}

int UTL_SerMap::NumOfPinMapRowsForGroup( int grpIndex ) const
{
    if (ValidPinGroupMapIndex( grpIndex)) {
        UTL_PinGroupMap *pgm = pinGrpMap[grpIndex].dref();
        if (pgm)
            return pgm->NumPinMapRows();
    }
    return 0;
}

void UTL_SerMap::NotifyChange(UIEvent event)
{
    parent.dref()->Notify(EV_INTERTOOL, event); 
}

//==============================================================================
// UTL_SerMapClipboard
//
UTL_SerMapClipboard::UTL_SerMapClipboard() : BaseSharedObject(), lbPtr()
{
}


UTL_SerMapClipboard::~UTL_SerMapClipboard()
{
    if (!(lbPtr.IsNull())){
        lbPtr.dref()->Destruct();
        lbPtr.SetNull();
    }
}

void UTL_SerMapClipboard::Initialize()
{
  // if we have a lbPtr, then just return because we already initialized
  if (!(lbPtr.IsNull())) return;
  
  // make the testPtr object
  Loadboard *lb = new(BASE_SHARED_SHMINFO) Loadboard();
  lbPtr = lb;
}


Loadboard *UTL_SerMapClipboard::GetLoadboard()
{
    UTL_SerMapClipboard *smClipboard = EV_CURTP->GetSerMapClipboard();
    smClipboard->Initialize();

    return smClipboard->lbPtr.dref();

}


void UTL_SerMapClipboard::Copy(const UTL_SerMap *srcSM)
{
    if (srcSM != NULL)  {
        Loadboard *lb = GetLoadboard();
        // Keep a copy of srcSM with its parent is lbPtr: need to do this so InsertSerMap knows
        // srcSM come from Copy/Cut command
        UTL_SerMap *mySM = new(BASE_SHARED_SHMINFO) UTL_SerMap(*srcSM, *lb); 
        lb->AppendSerMap(mySM);
    }
}



void UTL_SerMapClipboard::Paste(Loadboard *lbObj, int index)
{
    if (lbObj != NULL) {
        Loadboard *lb = GetLoadboard();
        for (int smIdx = 0; smIdx < lb->NumOfSerMaps(); smIdx++) {
            UTL_SerMap *sm = lb->GetSerMap(smIdx);
            // InsertSerMap will copy this sm with a new name before insert to the lbObj
            lbObj->InsertSerMap(index + smIdx, sm);
        }
    }
}                                                             

void UTL_SerMapClipboard::Clear()
{
    Loadboard *lb = GetLoadboard();

    int numSMs = lb->NumOfSerMaps();
    for (int smIdx = numSMs - 1; smIdx >= 0; smIdx--) {
        lb->DeleteSerMap(smIdx);
    }
}

bool UTL_SerMapClipboard::IsEmpty(bool ignoreRefType)
{
    Loadboard *lb = GetLoadboard();
    if (lb->NumOfSerMaps() > 0) {
        if (ignoreRefType)
            return ((lb->GetSerMap(0)->GetType() == UTL_SerMap::REFERENCE) ? true : false);
        else 
            return ((lb->GetSerMap(0)->GetType() != UTL_SerMap::REFERENCE) ? true : false);
    }
    return true;
}











