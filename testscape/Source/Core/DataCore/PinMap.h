/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// PinMap
// 
// A PinMap object is used to translate between a symbol and a set of pins.  
// A Device Test Object contains a set of PinMaps, which are organized by site.  
//---------------------------------------------------------------------------

#ifndef PinMap_H
#define PinMap_H

#include "CoreEntry.h"
#include "GDataCore.h"
#include "MultiSite.h"

#define CONFIG_DRIVEN       0xFFFFFFFF  // Used when an address or pin is a one of a kind
                                        // must have thing.  The instrument config can then
                                        // map the resource.
class StiResource
{
    public:										
    int  GetAddress (void) const {return m_address;}
    void SetAddress (int in) {m_address = in;}
    int  GetBox  (void) const {return (char) (m_address >> 24);}
    void SetBox  (int in) {m_address = (in << 24);}
    int  GetCage (void) const {return (char) ((m_address & 0x00FF0000) >> 16);}
    void SetCage (int in) {m_address = ((in & 0x00FF0000) << 16);}
    int  GetSlot (void) const {return (short) (m_address & 0x0000FFFF);}
    void SetSlot (int in) {m_address = in & 0x0000FFFF;}
    int  GetPin  (void) const {return m_pin;}
    void SetPin  (int  in) {m_pin = in;}
    BOOL Valid   (void) const;
    StiResource () 
    {
        SetAddress(-1);
        SetPin(-1);
    }
	void Serialize(CArchive& ar);

    private:
    int  m_address;
    int  m_pin;
};

#define MAX_DPC_UNIT_SLOTS 32    // Can be made bigger without problem.  Making smaller will cause file format error.
class DATACORE_API StiDpcUnitAssignment : public CObject
{
    public:										
    int  GetUnitNumber (int index) const {return m_unitNumbers[index];}
    void SetUnitNumber (int index, int in) {m_unitNumbers[index] = in;}
    int  GetSlotAssignment  (int index, SITES site) const {return m_slotAssignments[index][site];}
    void SetSlotAssignment  (int index, SITES site, int in) {m_slotAssignments[index][site] = in;}

    StiDpcUnitAssignment ();
	void Serialize(CArchive& ar);

    private:
    int  m_unitNumbers     [MAX_DPC_UNIT_SLOTS];
    UINT m_slotAssignments [MAX_DPC_UNIT_SLOTS][MAX_TEST_SITES];
};

class DATACORE_API StiPinMap : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    const CString& GetName (void) const {return m_name;}
    void SetName (const char*    in) {m_name = in;}
    void SetName (const CString& in) {m_name = in;}
    UINT GetType (void) const {return m_type;}
    void SetType (UINT in) {m_type = in;}
    UINT GetAddress (SITES site = SITE1) const {return m_pinList[site].GetAddress();}
    void SetAddress (UINT in, SITES site = SITE1) {m_pinList[site].SetAddress(in);}
    UINT GetBox  (SITES site = SITE1) const {return m_pinList[site].GetBox();}
    void SetBox  (UINT in, SITES site = SITE1) {m_pinList[site].SetBox(in);}
    UINT GetCage (SITES site = SITE1) const {return m_pinList[site].GetCage();}
    void SetCage (UINT in, SITES site = SITE1) {m_pinList[site].SetCage(in);}
    UINT GetSlot (SITES site = SITE1) const {return m_pinList[site].GetSlot();}
    void SetSlot (UINT in, SITES site = SITE1) {m_pinList[site].SetSlot(in);}
    UINT GetPin  (SITES site = SITE1) const {return m_pinList[site].GetPin();}
    void SetPin  (UINT in, SITES site = SITE1) {m_pinList[site].SetPin(in);}
    UINT GetDutPin (void) const {return m_dutPin;}
    void SetDutPin (UINT in) {m_dutPin = in;}
    CString CreateIncludeLine(void);

    CString MakeMapList (int numberOfSites);

    StiPinMap ();
    StiPinMap (const StiPinMap&);
    StiPinMap& operator = (const StiPinMap&);
    virtual ~StiPinMap ();

	// Serialization support items
//	DECLARE_SERIAL(StiPinMap)
	void Serialize(CArchive& ar);
    private:
    CString m_name;
    UINT m_type;    //  TESTHEAD_SLOT_TYPE
    UINT m_dutPin;
    StiResource m_pinList[MAX_TEST_SITES];
};
 
class StiPinMapList;
class DATACORE_API StiPinGroup : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    const CString& GetName (void) const {return m_name;}
    void SetName (const char*    in) {m_name = in;}
    void SetName (const CString& in) {m_name = in;}
    UINT GetType (void) const {return m_type;}
    void SetType (UINT in) {m_type = in;}
    POSITION FindPinMap (const char* name); // returns position from m_nameList.
    POSITION GetPinMapNameHeadPos (void) {return m_nameList.GetHeadPosition();}
    POSITION GetPinMapPosHeadPos  (void) {return m_posList.GetHeadPosition();}
    POSITION& GetNextPinMapPos (POSITION& pos) {return m_posList.GetNext(pos);}
    CString& GetNextPinMap (POSITION& pos) {return m_nameList.GetNext(pos);}
    void Empty      (void) {m_nameList.RemoveAll();}
    void EmptyPoses (void) {m_posList.RemoveAll();}
	int  GetNumberOfPinMapsInGroup (void) const {return m_nameList.GetCount();}

    void AddPinMap (CString&);
    void AddPinMap (POSITION pinMap);
    CString CreateIncludeLine (StiPinMapList&);
    void CreatePosFromName(StiPinMapList&);

    StiPinGroup ();
    StiPinGroup (const StiPinGroup&);
    StiPinGroup& operator = (const StiPinGroup&);
    virtual ~StiPinGroup ();

	// Serialization support items
//	DECLARE_SERIAL(StiPinGroup)
	void Serialize(CArchive& ar);
    private:
    CString m_name;
    UINT    m_type;     //  TESTHEAD_SLOT_TYPE
    CList<CString, CString&> m_nameList;
    CList<POSITION, POSITION> m_posList;
};
 
class StiMessageList;
class DATACORE_API StiPinMapList : public CObject
{
    public:
    POSITION GetPinHeadPos (void) {return m_mapList.GetHeadPosition();}
    POSITION FindPinMap    (const char* name);
    StiPinMap& GetNextPinMap (POSITION& pos){return m_mapList.GetNext(pos);}
    StiPinMap& GetPinMap (const char*);
    StiPinMap& GetPinMap (int index);
    StiPinMap& GetPinMap (POSITION pos)  	{return m_mapList.GetAt(pos);}
    void EmptyMaps (void) {m_mapList.RemoveAll();}
    void RemovePinMap (POSITION pos) {m_mapList.RemoveAt(pos);}
    int  GetNumberOfPinMaps (void) const {return m_mapList.GetCount();}

    StiPinGroup& GetPinMapGroup (const char*);
    void ClearDynamicPinGroup (void);

    POSITION GetGroupHeadPos (void) {return m_groupList.GetHeadPosition();}
    POSITION FindPinGroup    (const char* name);
    StiPinGroup& GetNextPinGroup (POSITION& pos){return m_groupList.GetNext(pos);}
    StiPinGroup& GetPinGroup (const char*);
    StiPinGroup& GetPinGroup (int index);
    StiPinGroup& GetPinGroup (POSITION pos)  	{return m_groupList.GetAt(pos);}
    void EmptyGroups (void) {m_groupList.RemoveAll();}
    void RemovePinGroup   (POSITION pos) {m_groupList.RemoveAt(pos);}
    int  GetNumberOfPinGroups (void) const {return m_groupList.GetCount();}

    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList (void) {return m_messageList;}
    void Empty (void);
    BOOL DoSite (SITES site) const;
    BOOL IsSiteAvailable (SITES site) const;
    BOOL IsSiteActive    (SITES site) const;
    void SetSiteAvailableMask (UINT mask) {m_availableSiteMask = mask;}
    UINT GetSiteAvailableMask (void) const {return m_availableSiteMask;}
    void SetNumberOfSites (UINT in) {m_numberOfSites = in;}
    UINT GetNumberOfSites (void) const {return m_numberOfSites;}

    StiPinMapList ();
    StiPinMapList (const StiPinMapList&);
    StiPinMapList& operator = (const StiPinMapList&);
    virtual ~StiPinMapList ();

    void MakeTraceMessage (const CString&);
	// Serialization support items
//	DECLARE_SERIAL(StiPinMapList)
	void Serialize(CArchive& ar);
	void SerializePinGroups(CArchive& ar);

    void SetSiteActive      (SITES site);
    void SetSiteInActive    (SITES site);
    void SetAllSitesActive  (void) {m_activeSiteMask = 0xFFFFFFFF;}
    void SetSiteAvailable   (SITES site);
    void SetSiteUnAvailable (SITES site);
    void SetAllSitesAvailable(void) {m_availableSiteMask = 0xFFFFFFFF;}
    BOOL AnySiteStillActive (void) const;

    int  AddPinMap (StiPinMap&);
    int  AddPinMap (CString&, UINT type = 0);
    void SwapPinMaps (int index1, int index2);

    int  AddPinGroup (StiPinGroup&);
    int  AddPinGroup (CString&);
    void SwapPinGroups (int index1, int index2);
    CString CreatePatternInclude (StiPinMapList&);

    void CreateGroupPoses(void);

    private:
    CList<StiPinMap, StiPinMap&>     m_mapList;
    CList<StiPinGroup, StiPinGroup&> m_groupList;
    StiMessageList* m_messageList;
    UINT m_numberOfSites;
    UINT m_availableSiteMask;
    UINT m_activeSiteMask;
    StiPinGroup m_dynamicPinGroup;
    StiPinMap   m_badPinMap;
    StiPinGroup m_badPinGroup;
};
 
#endif
