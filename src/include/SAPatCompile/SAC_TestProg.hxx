//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_TestProg.hxx
// Created: Jan 17, 2000
// Description:
//
//   This file contains the definition for the stand alone pattern 
//   compiler test program object. This object contains all the global
//   information that is required for pattern compile. 

#ifndef SAC_TESTPROG_HXX
#define SAC_TESTPROG_HXX

#if !defined(SAC_SYMBOLTABLE_HXX)
#include <SAPatCompile/SAC_SymbolTable.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#if !defined(VIRTPTR_HXX)
#include <VirtPtr.h>
#include <stdio.h>
#endif

#if !defined(EV_ATTR_HXX)
#include <EV_Attr.hxx>
#endif

#include <vector>

class SAC_PatternGroup;
class SAC_PatRefReqTable;
class EVP_IDLookupTable;
class EVO_TIPattern;

class SAC_TestProg {
public:
  SAC_TestProg();
  ~SAC_TestProg();

  //-------------------------------------------------------------------
  // Returns a pointer to the symbol table object.
  //-------------------------------------------------------------------
  static SAC_SymbolTable* GetSymbolTable();

  //-------------------------------------------------------------------
  // Returns a pointer to the HeaderIds array.
  //-------------------------------------------------------------------
  static VirtVPtrArray* GetHeaderIds();

  //-------------------------------------------------------------------
  // Returns a pointer to the PinList array.
  //-------------------------------------------------------------------
  static VirtVPtrArray* GetPinList();

  //-------------------------------------------------------------------
  // returns a pointer to the SAC_Pin object with the
  // specified pgid.
  //-------------------------------------------------------------------
  static SAC_Pin* GetPin(int pgid);

  //-------------------------------------------------------------------
  // Returns a pointer to the PinGroupDataList array.
  //-------------------------------------------------------------------
  static VirtVPtrArray* GetPinGroupDataList();

  //-------------------------------------------------------------------
  // Returns a pointer to the PinGroupList array.
  //-------------------------------------------------------------------
  static VirtVPtrArray* GetPinGroupList();

  //-------------------------------------------------------------------
  // Returns the number of pin groups in the pin group list
  //-------------------------------------------------------------------
  static int GetNumPinGroups();

  //-------------------------------------------------------------------
  // returns a pointer to the SAC_Pin object with the
  // specified pgid.
  //-------------------------------------------------------------------
  static SAC_PinGroup* GetPinGroup(int group_index);

  //-------------------------------------------------------------------
  // Returns a pointer to the PatternGroup object
  //-------------------------------------------------------------------
  static SAC_PatternGroup* GetPatternGroup(int cpgid);

  //-------------------------------------------------------------------
  // Returns pointer to the WFTRef name lookup table
  //-------------------------------------------------------------------
  static EVD_SymbolLookup* GetWFTRefLookup();

  //-------------------------------------------------------------------
  // Returns pointer to the TriggerRef name lookup table
  //-------------------------------------------------------------------
  static EVD_SymbolLookup* GetTriggerRefLookup();

  //-------------------------------------------------------------------
  // Returns pointer to the PinReference name lookup table
  //-------------------------------------------------------------------
  static EVD_SymbolLookup* GetPinReferenceLookup();

  //-------------------------------------------------------------------
  // Returns pointer to the PinReference name lookup table
  //-------------------------------------------------------------------
  static EVD_SymbolLookup* GetDigitalIdLookup();

  //-------------------------------------------------------------------
  // Returns pointers to all the PatRefReqTables used by the program.
  //-------------------------------------------------------------------
    static VirtVPtr2dArray*   GetPatRefReqs(int domainIndex) { return (domainIndex < PatRefReqList.size()) ? PatRefReqList[domainIndex] : NULL; }

  
  //-------------------------------------------------------------------
  // Returns the number of DataRatios used
  //-------------------------------------------------------------------
  static int GetNumPatRefReqDataRatios(int domainIndex);

  //-------------------------------------------------------------------
  // Returns array of pointers to the PatRefReqTables used by the program.
  //-------------------------------------------------------------------
  static VirtVPtrArray* GetPatRefReqList(int domainIndex, EVP_ExecutionMode exec_mode = EVP_ExecuteNormal);

  //-------------------------------------------------------------------
  // Returns the PatRefReqTable for the spedified wftrefid.
  //-------------------------------------------------------------------
  static SAC_PatRefReqTable* GetPatRefReq(int wftrefid, int domainIndex,
					  EVP_ExecutionMode exec_mode = EVP_ExecuteNormal);

    

  //-------------------------------------------------------------------
  // Returns the PatRefReqTable for the spedified wftrefid.
  //-------------------------------------------------------------------
  static void SetPatRefReq( SAC_PatRefReqTable* refreq, int wftrefid, int domainIndex,
			    EVP_ExecutionMode exec_mode = EVP_ExecuteNormal);

  //-------------------------------------------------------------------
  // Returns a pointer to the VectorIDTable object.
  //-------------------------------------------------------------------
  static EVP_IDLookupTable* GetVectorIdTable(EVP_ExecutionMode exec_mode = 0);

  //-------------------------------------------------------------------
  // Returns a pointer to the CellIdGroupTable object.
  //-------------------------------------------------------------------
  static EVP_IDLookupTable* GetCellIdGroupTable();

  //-------------------------------------------------------------------
  // Returns a pointer to the AliasGroupIdTable object.
  //-------------------------------------------------------------------
  static EVP_IDLookupTable* GetAliasGroupIdTable();

  //-------------------------------------------------------------------
  // Returns a pointer to the IdGWIDTable object.
  //-------------------------------------------------------------------
  static EVP_IDLookupTable* GetIdGWIDTable();


  //-------------------------------------------------------------------
  // Prepare to start compiling the next Domain.  Need to clear and recreate
  // PatternGroup, WFTIds, VectorIds ... etc. This is a partial reset
  // of the SAC_TestProg object.
  //-------------------------------------------------------------------
  static void StartDomainCompile(int domain_index, int num_domains);



  static PatternLV *GetDestPatternLV(int /*index*/) { return NULL; }
  static PatternLV *GetSourcePatternLV(int /*index*/) { return NULL; }

  static int AllocateTIPatternID(EVO_TIPattern* tipat) { TIPattern = tipat; return 0; }
  static EVO_TIPattern* GetTIPattern(int) { return (EVO_TIPattern*)TIPattern.dref(); }

  static int AllocatePatternLVID(PatternLV* patlv);
  static PatternLV* GetPatternLV(int patlvid);
    //  static void DellocatePatternLVs();

  static int AllocateTranslationObjID(TranslationObj* patlv);
  static TranslationObj* GetTranslationObj(int tansobjid);
    //  static void DellocateTranslationObjs();

  static int AllocateAliasMapID(UNO_AliasMap* aliasMap);
  static UNO_AliasMap* GetAliasMap(int aliasMapID);



private:
  static SAC_SymbolTable* SymbolTable;
  static VirtVPtrArray*   HeaderIds;
  static VirtVPtrArray*   PinList;
  static VirtVPtrArray*   PinGroupList;
  static VirtVPtrArray*   PinGroupDataList;
  static EVD_SymbolLookup*  WFTRefTable;
  static EVD_SymbolLookup*  TriggerRefTable;
  static EVD_SymbolLookup*  PinReferenceTable;
  static std::vector<EVP_PatternGroup*>  SAPatternGroupList;
  static std::vector<VirtVPtr2dArray*>   PatRefReqList;
  static VirtVPtrArray*     VectorIdTable;
  static EVP_IDLookupTable* X2GCellTable;
  static EVP_IDLookupTable* AliasGroupIdTable;
  static EVP_IDLookupTable* IdGWIDTable;
  static EVP_IDLookupTable* PSelIdTable;
  static EVP_IDLookupTable* IdPatDirTable;
  static EVP_IDLookupTable* DomainGWIDTable;
  static EVP_IDLookupTable* DomainPSelIdTable;
  static EVP_IDLookupTable* DomainDirIdTable;
  static VirtVPtrArray*     VectorIdUsages;
  static EVD_SymbolLookup*  DigitalIdTable;
  static VirtPtr            TIPattern;
  static VirtVPtrArray*     PatternLVs;
  static VirtVPtrArray*     TranslationObjs;
  static VirtVPtrArray*     AliasMaps;

};


class SAC_BaseSymbol;

//-------------------------------------------------------------------
// Returns pointer to the SAC_BaseObject with the specified name and type.
//-------------------------------------------------------------------
SAC_BaseObject* SAC_Find(const char* name, sac_type type = SAC_ANY_TYPE);


//-------------------------------------------------------------------
// Replacement for TR_FindSymbol method, returns pointer to the
// symbol with the specified name and type.
//-------------------------------------------------------------------
SAC_BaseSymbol* SAC_FindSymbol(const char* name, sac_type type = SAC_ANY_TYPE);

// -----------------------------------------------------------
// Replacement for TR_GetNumOfNames, Returns the number of symblols 
// that macth the type specified
// -----------------------------------------------------------
int SAC_GetNumOfNames(sac_type type);

// -----------------------------------------------------------
// Replacement for TR_GetNameList, Returns a list of names for 
// the symbols which match the type of the symbol that is specicied.
// -----------------------------------------------------------
int SAC_GetNameList(char **names, int list_len, int stringlen, sac_type type);


// -----------------------------------------------------------
// Returns the path of the directory where the compile was started.
// -----------------------------------------------------------
const char* SAC_GetDefaultPath();

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

