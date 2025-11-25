//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_TestProg.cxx
// Created: Jan 18, 2000
// Description:
//
//   This file contains the Stand Alone Pattern compile test program
//   class. This class contains the global information that is required
//   to compile a pattern.

#include <unistd.h>
#include <PatternGroup.hxx>

SAC_SymbolTable* SAC_TestProg::SymbolTable = NULL;
VirtVPtrArray* SAC_TestProg::HeaderIds = NULL;
VirtVPtrArray* SAC_TestProg::PinList = NULL;
VirtVPtrArray* SAC_TestProg::PinGroupList = NULL;
VirtVPtrArray* SAC_TestProg::PinGroupDataList = NULL;
std::vector<EVP_PatternGroup*> SAC_TestProg::SAPatternGroupList;
const ev_ShmDebugInfo ev_ShmDebugInfo::NIL;
EVD_SymbolLookup* SAC_TestProg::WFTRefTable = NULL;
EVD_SymbolLookup* SAC_TestProg::TriggerRefTable = NULL;
EVD_SymbolLookup* SAC_TestProg::PinReferenceTable = NULL;
std::vector<VirtVPtr2dArray*> SAC_TestProg::PatRefReqList;
VirtVPtrArray* SAC_TestProg::VectorIdTable = NULL;
VirtVPtrArray* SAC_TestProg::VectorIdUsages = NULL;
EVP_IDLookupTable* SAC_TestProg::IdGWIDTable = NULL;
EVP_IDLookupTable* SAC_TestProg::PSelIdTable = NULL;
EVP_IDLookupTable* SAC_TestProg::IdPatDirTable = NULL;
EVP_IDLookupTable* SAC_TestProg::AliasGroupIdTable = NULL;
EVP_IDLookupTable* SAC_TestProg::DomainGWIDTable = NULL;
EVP_IDLookupTable* SAC_TestProg::DomainPSelIdTable = NULL;
EVP_IDLookupTable* SAC_TestProg::DomainDirIdTable = NULL;
EVD_SymbolLookup* SAC_TestProg::DigitalIdTable = NULL;
VirtPtr        SAC_TestProg::TIPattern = NULL;
VirtVPtrArray* SAC_TestProg::PatternLVs = NULL;
VirtVPtrArray* SAC_TestProg::TranslationObjs = NULL;
VirtVPtrArray* SAC_TestProg::AliasMaps = NULL;

#define WFTREF_ALPHABET_SIZE 7
#define TRIGGER_REF_ALPHABET_SIZE 7
#define PIN_REF_ALPHABET_SIZE 7
#define DIGITAL_ID_ALPHABET_SIZE 7

SAC_TestProg::
SAC_TestProg()
{
  SymbolTable = new SAC_SymbolTable();
  HeaderIds = new VirtVPtrArray(BASE_SHMINFO);
  PinList = new VirtVPtrArray(BASE_SHMINFO);
  PinGroupList = new VirtVPtrArray(BASE_SHMINFO);
  PinGroupDataList = new VirtVPtrArray(BASE_SHMINFO);
  WFTRefTable = new EVD_SymbolLookup(WFTREF_ALPHABET_SIZE, 100);
  TriggerRefTable = new EVD_SymbolLookup(TRIGGER_REF_ALPHABET_SIZE, 100);
  PinReferenceTable = new EVD_SymbolLookup(PIN_REF_ALPHABET_SIZE, 100);

 // default num domains to 1 to start
  SAPatternGroupList.resize(1);
  SAPatternGroupList[0] = new EVP_PatternGroup("__patgrp__D0__");
  EV_Cpgid cpgid(0);
  SAPatternGroupList[0]->SetCpgid(cpgid);

 // default num domains to 1 to start
  PatRefReqList.resize(1);
  PatRefReqList[0] = new VirtVPtr2dArray(BASE_SHMINFO);
  VectorIdTable = new VirtVPtrArray(BASE_SHMINFO);

  IdGWIDTable = new EVP_IDLookupTable(EVP_ID_GWID);
  EVP_IdGWID::SetIdGWIDTable(IdGWIDTable);

  PSelIdTable = new EVP_IDLookupTable(EVP_ID_PSelID);
  EVP_PSELId::SetPSelIdTable(PSelIdTable);

  IdPatDirTable = new EVP_IDLookupTable(EVP_ID_PDIR);
  EVP_IdDir::SetIdDirTable(IdPatDirTable);

  AliasGroupIdTable = new EVP_IDLookupTable(EVP_ID_AliasGroupID);
  EVP_AliasGroupID::SetAliasGroupIdTable(AliasGroupIdTable);

  DomainGWIDTable = new EVP_IDLookupTable(EVP_ID_DOMAIN_GWID);
  EVP_DomainGWID::SetIdLookupTable(DomainGWIDTable);

  DomainPSelIdTable = new EVP_IDLookupTable(EVP_ID_DOMAIN_PSELID);
  EVP_DomainPSelId::SetIdLookupTable(DomainPSelIdTable);

  DomainDirIdTable = new EVP_IDLookupTable(EVP_ID_DOMAIN_DIRID);
  EVP_DomainDirId::SetIdLookupTable(DomainDirIdTable);

  VectorIdUsages = new VirtVPtrArray(BASE_SHMINFO);

  VectorIdTable->PreSize(EVP_END_EXECUTE_MODE);

  PatternLVs = new VirtVPtrArray(BASE_SHMINFO);
  TranslationObjs = new VirtVPtrArray(BASE_SHMINFO);
  AliasMaps = new VirtVPtrArray(BASE_SHMINFO);
}

SAC_TestProg::
~SAC_TestProg()
{
  int num_domains = SAPatternGroupList.size();
  for (int domain_index = 0; domain_index < num_domains; domain_index++) {
      SAPatternGroupList[domain_index]->Destruct();
  }
  SAPatternGroupList.clear();

  int numPinGroups = PinGroupList->LargestDefined() +1;
  for (int pgli = 0; pgli < numPinGroups; pgli++) {
      SAC_PinGroup* pinGroup = (SAC_PinGroup*)(*PinGroupList)[pgli].dref();
      delete pinGroup;
  }
  delete PinGroupList; PinGroupList = NULL;



  delete SymbolTable; SymbolTable = NULL;
  delete HeaderIds; HeaderIds = NULL;
  delete PinList; PinList = NULL;
  delete WFTRefTable; WFTRefTable = NULL;
  delete TriggerRefTable; TriggerRefTable = NULL;
  delete PinReferenceTable; PinReferenceTable = NULL;
  delete PatternLVs; PatternLVs = NULL;
  delete TranslationObjs; TranslationObjs = NULL;
  delete AliasMaps; AliasMaps = NULL;

  // remove the pat refreq and VectorIdTable objects created in by pattern compile for all the
  // ExecMode.

  for (int domain_index = 0; domain_index < PatRefReqList.size(); domain_index++) {
      int num_exec_modes = PatRefReqList[domain_index]->LargestDefined() +1;
      int exec_mode = 0;
      VirtVPtr2dArray* PerDomainPatRefReqs = PatRefReqList[domain_index];

      for (exec_mode = 0; exec_mode < num_exec_modes; exec_mode++)  {
	  VirtVPtrArray& patrefreqs = (*PatRefReqList[domain_index])[exec_mode];
	  int num_pat_ref_reqs = patrefreqs.LargestDefined() +1;
	  SAC_PatRefReqTable** pat_ref_reqs = (SAC_PatRefReqTable**)patrefreqs.GetArray();
	  for (int index = 0; index < num_pat_ref_reqs; index++)  {
	      SAC_PatRefReqTable* refreq = pat_ref_reqs[index];
	      delete refreq;
	      pat_ref_reqs[index] = NULL;
	  }
      }
      delete PerDomainPatRefReqs;
  }
  PatRefReqList.clear();

  // remove the VectorIdTable objects created in by pattern compile for all the
  // ExecMode.

  int num_exec_modes = VectorIdTable->LargestDefined() +1;
  for (int exec_mode = 0; exec_mode < num_exec_modes; exec_mode++)
    {
      EVP_IDLookupTable* vectorid_table  = (EVP_IDLookupTable*)(*VectorIdTable)[exec_mode].dref();
      delete vectorid_table;

      VInt2dArray* vectorid_usages = (VInt2dArray*)(*VectorIdUsages)[exec_mode].dref();      
      delete vectorid_usages;
    }

  int numPinGroupDataLists = PinGroupDataList->LargestDefined() +1;
  for (int pgdli = 0; pgdli < numPinGroupDataLists; pgdli++) {
      SAC_PinGroupData* pinGroupData = (SAC_PinGroupData*)(*PinGroupDataList)[pgdli].dref();
      delete pinGroupData;
  }
  delete PinGroupDataList; PinGroupDataList = NULL;

  delete VectorIdTable; VectorIdTable = NULL;
  delete VectorIdUsages; VectorIdUsages = NULL;
  delete IdGWIDTable; IdGWIDTable = NULL;
  delete PSelIdTable; PSelIdTable = NULL;
  delete IdPatDirTable; IdPatDirTable = NULL;
  delete AliasGroupIdTable; AliasGroupIdTable = NULL;
  delete DomainGWIDTable; DomainGWIDTable = NULL;
  delete DomainPSelIdTable; DomainPSelIdTable = NULL;
  delete DomainDirIdTable; DomainDirIdTable = NULL;
}

//-------------------------------------------------------------------
// Returns a pointer to the symbol table object.
//-------------------------------------------------------------------
SAC_SymbolTable* SAC_TestProg::
GetSymbolTable()
  
{
  return SymbolTable;
}

//-------------------------------------------------------------------
// Returns a pointer to the HeaderIds array.
//-------------------------------------------------------------------
VirtVPtrArray* SAC_TestProg::
GetHeaderIds()

{
  return HeaderIds;
}

//-------------------------------------------------------------------
// Returns a pointer to the PinList array.
//-------------------------------------------------------------------
VirtVPtrArray* SAC_TestProg::
GetPinList()
{
  return PinList;
}

//-------------------------------------------------------------------
// Returns a pointer to the PinGroupList array.
//-------------------------------------------------------------------
VirtVPtrArray* SAC_TestProg::
GetPinGroupList()
{
  return PinGroupList;
}

//-------------------------------------------------------------------
// Returns a pointer to the PinGroupDataList array.
//-------------------------------------------------------------------
VirtVPtrArray* SAC_TestProg::
GetPinGroupDataList()
{
  return PinGroupDataList;
}


//-------------------------------------------------------------------
// Returns a pointer to the PatternGroup object
//-------------------------------------------------------------------
SAC_PatternGroup* SAC_TestProg::
GetPatternGroup(int cpgid)
{
{ return (cpgid < SAPatternGroupList.size()) ? SAPatternGroupList[cpgid] : NULL; }
}

  
//-------------------------------------------------------------------
// Returns the WFTRef name given the wftrefid
//-------------------------------------------------------------------
EVD_SymbolLookup* SAC_TestProg::
GetWFTRefLookup()
{
  return WFTRefTable;
}

//-------------------------------------------------------------------
// Returns the WFTRef name given the wftrefid
//-------------------------------------------------------------------
EVD_SymbolLookup* SAC_TestProg::
GetTriggerRefLookup()
{
  return TriggerRefTable;
}

//-------------------------------------------------------------------
// Returns the PinReference lookup table
//-------------------------------------------------------------------
EVD_SymbolLookup* SAC_TestProg::
GetPinReferenceLookup()
{
  return PinReferenceTable;
}

//-------------------------------------------------------------------
// Returns the EVP_DigtialId lookup table
//-------------------------------------------------------------------
EVD_SymbolLookup* SAC_TestProg::
GetDigitalIdLookup()
{
    if (DigitalIdTable == NULL)
	DigitalIdTable = new EVD_SymbolLookup(DIGITAL_ID_ALPHABET_SIZE, 100);
    
    return DigitalIdTable;
}

//-------------------------------------------------------------------
// Returns the number of DataRatios used
//-------------------------------------------------------------------
int SAC_TestProg::
GetNumPatRefReqDataRatios(int domain_index)

{
    return (domain_index < PatRefReqList.size()) ? PatRefReqList[domain_index]->LargestDefined() +1 : 0;
}


//-------------------------------------------------------------------
// Returns the PatRefReqTable for the specified wftrefid.
//-------------------------------------------------------------------
SAC_PatRefReqTable* SAC_TestProg::
GetPatRefReq(int wftrefid, int domain_index, EVP_ExecutionMode exec_mode)
{
    if (domain_index >= PatRefReqList.size()) return NULL;
    return (SAC_PatRefReqTable*) (*PatRefReqList[domain_index])[exec_mode][wftrefid].dref();
}

//-------------------------------------------------------------------
// Returns the PatRefReqTable for the specified wftrefid.
//-------------------------------------------------------------------
void SAC_TestProg::
SetPatRefReq( SAC_PatRefReqTable* refreq, int wftrefid, int domain_index, EVP_ExecutionMode exec_mode)
{
    if (domain_index >= PatRefReqList.size()) return;
    (*PatRefReqList[domain_index])[exec_mode][wftrefid] = refreq;

}

//-------------------------------------------------------------------
// Returns array of pointers to the PatRefReqTables used by the program.
//-------------------------------------------------------------------
VirtVPtrArray* SAC_TestProg::
GetPatRefReqList(int domain_index, EVP_ExecutionMode exec_mode)
{
    if (domain_index >= PatRefReqList.size()) return NULL;
    return &(*PatRefReqList[domain_index])[exec_mode];
}

//-------------------------------------------------------------------
// Returns a pointer to the VectorIDTable object.
//-------------------------------------------------------------------
EVP_IDLookupTable* SAC_TestProg::
GetVectorIdTable(EVP_ExecutionMode execmode)
{
  EVP_IDLookupTable* vectorid_table = (EVP_IDLookupTable*)(*VectorIdTable)[execmode].dref();
  if (vectorid_table == NULL)
    {
      vectorid_table = new EVP_IDLookupTable(EVP_ID_VectorID);
      (*VectorIdTable)[execmode] = vectorid_table;
    }

  return vectorid_table;
}



//-------------------------------------------------------------------
// Returns a pointer to the IdGWIDTable object.
//-------------------------------------------------------------------
EVP_IDLookupTable* SAC_TestProg::
GetIdGWIDTable()
{
  return IdGWIDTable;
}


//-------------------------------------------------------------------
// Returns a pointer to the AliasGroupIdTable object.
//-------------------------------------------------------------------
EVP_IDLookupTable* SAC_TestProg::
GetAliasGroupIdTable()
{
  return AliasGroupIdTable;
}


//-------------------------------------------------------------------
//-------------------------------------------------------------------
int SAC_TestProg::AllocatePatternLVID(PatternLV* patlv)
{
    int patlvid = PatternLVs->LargestDefined() +1;
    (*PatternLVs)[patlvid] = patlv;
    return patlvid;
}

PatternLV* SAC_TestProg::GetPatternLV(int patlvid)
{
    return (PatternLV*)((*PatternLVs)[patlvid]).dref();
}

//-------------------------------------------------------------------
//-------------------------------------------------------------------
int SAC_TestProg::AllocateTranslationObjID(TranslationObj* transobj)
{
    int transobjid = TranslationObjs->LargestDefined() +1;
    (*TranslationObjs)[transobjid] = transobj;
    return transobjid;
}

TranslationObj* SAC_TestProg::GetTranslationObj(int transobjid)
{
    return (TranslationObj*)((*TranslationObjs)[transobjid]).dref();
}

//-------------------------------------------------------------------
// UDIG: Lookup mechanism for Unison Digital AliasMaps
//-------------------------------------------------------------------
int SAC_TestProg::AllocateAliasMapID(UNO_AliasMap* aliasMap)
{
    int aliasMapID = AliasMaps->LargestDefined() +1;
    (*AliasMaps)[aliasMapID] = aliasMap;
    return aliasMapID;
}

UNO_AliasMap* SAC_TestProg::GetAliasMap(int aliasMapID)
{
    if (aliasMapID >= 0)
        return (UNO_AliasMap*)((*AliasMaps)[aliasMapID]).dref();
    else
        return NULL;
}


//-------------------------------------------------------------------
// Prepare to start compiling the next Domain.  Need to clear and recreate
// PatternGroup, WFTIds, VectorIds ... etc. This is a partial reset
// of the SAC_TestProg object.
//-------------------------------------------------------------------
void SAC_TestProg::
StartDomainCompile(int domain_index, int num_domains)
{

  // add PatRefReqList data for the additional domains
    if (num_domains > PatRefReqList.size()) {
	int start_index = PatRefReqList.size();
	PatRefReqList.resize(num_domains);
	for (int domain_index = start_index; domain_index < num_domains; domain_index++)
	    PatRefReqList[domain_index] = new VirtVPtr2dArray(BASE_SHMINFO);
    }

    if (num_domains > SAPatternGroupList.size()) {
        int startIndex = SAPatternGroupList.size();
        SAPatternGroupList.resize(num_domains);
	for (int domain_index = startIndex; domain_index < num_domains; domain_index++) {
            char pgName[32];
            sprintf(pgName, "__patgrp__D%d__", domain_index);
            SAPatternGroupList[domain_index] = new EVP_PatternGroup(pgName);
            EV_Cpgid cpgid(domain_index);
            SAPatternGroupList[domain_index]->SetCpgid(cpgid);
        }
    }

  delete IdGWIDTable;
  delete PSelIdTable;
  delete IdPatDirTable;
  delete AliasGroupIdTable;
  delete DomainGWIDTable;
  delete DomainPSelIdTable;
  delete DomainDirIdTable;


  IdGWIDTable = new EVP_IDLookupTable(EVP_ID_GWID);
  EVP_IdGWID::SetIdGWIDTable(IdGWIDTable);

  PSelIdTable = new EVP_IDLookupTable(EVP_ID_PSelID);
  EVP_PSELId::SetPSelIdTable(PSelIdTable);

  IdPatDirTable = new EVP_IDLookupTable(EVP_ID_PDIR);
  EVP_IdDir::SetIdDirTable(IdPatDirTable);

  AliasGroupIdTable = new EVP_IDLookupTable(EVP_ID_AliasGroupID);
  EVP_AliasGroupID::SetAliasGroupIdTable(AliasGroupIdTable);

  DomainGWIDTable = new EVP_IDLookupTable(EVP_ID_DOMAIN_GWID);
  EVP_DomainGWID::SetIdLookupTable(DomainGWIDTable);

  DomainPSelIdTable = new EVP_IDLookupTable(EVP_ID_DOMAIN_PSELID);
  EVP_DomainPSelId::SetIdLookupTable(DomainPSelIdTable);

  DomainDirIdTable = new EVP_IDLookupTable(EVP_ID_DOMAIN_DIRID);
  EVP_DomainDirId::SetIdLookupTable(DomainDirIdTable);
}



//================================================================================
//================================================================================
//================================================================================
//================================================================================

//-------------------------------------------------------------------
// Returns pointer to the SAC_BaseObject with the specified name and type.
//-------------------------------------------------------------------
SAC_BaseObject* SAC_Find(const char* name, sac_type type)
{
    SAC_SymbolTable* symbol_table = SAC_TestProg::GetSymbolTable();
    return symbol_table->Find(name, type);
}

//-------------------------------------------------------------------
// Replacement for TR_FindSymbol method, returns pointer to the
// symbol with the specified name and type.
//-------------------------------------------------------------------
SAC_BaseSymbol* SAC_FindSymbol(const char* name, sac_type type)
{
    SAC_SymbolTable* symbol_table = SAC_TestProg::GetSymbolTable();
    return symbol_table->FindBaseSymbol(name, type);
}

// -----------------------------------------------------------
// Replacement for TR_GetNumOfNames, Returns the number of symblols 
// that macth the type specified
// -----------------------------------------------------------
int SAC_GetNumOfNames(sac_type type)
{
    SAC_SymbolTable* symbol_table = SAC_TestProg::GetSymbolTable();
    return symbol_table->GetNumOfNames(type);
}

// -----------------------------------------------------------
// Replacement for TR_GetNameList, Returns a list of names for 
// the symbols which match the type of the symbol that is specicied.
// -----------------------------------------------------------
int SAC_GetNameList(char **names, int list_len, int stringlen, sac_type type)
{
    SAC_SymbolTable* symbol_table = SAC_TestProg::GetSymbolTable();
    return symbol_table->GetNameList(names, list_len, stringlen, type);
}


// -----------------------------------------------------------
// Returns the path of the directory where the compile was started.
// -----------------------------------------------------------
const char* SAC_GetDefaultPath()
{
  static char temp_cwd[PATH_MAX + 1];
  const char *rval = getcwd((char *)temp_cwd, PATH_MAX);

return rval;
}



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:






