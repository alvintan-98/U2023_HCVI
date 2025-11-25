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

#include "StdAfx.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "PinMap.h"
#include "TraceMessage.h"
#include "MultiSite.h"

#define PINMAP_OBJECT_VERSION 2
// Revision history.
// 1 = original.
// 2 = added pin group instrument type.

BOOL StiResource::Valid (void) const
{
    return GetPin() != -1 && GetSlot() != -1 && GetCage() != -1;
}

void StiResource::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        ar << GetAddress();
        ar << GetPin();
	}
	else
	{	// loading
        ar >> m_address;
        ar >> m_pin;
	}
}

StiDpcUnitAssignment::StiDpcUnitAssignment ()
{
    memset(m_unitNumbers,     0, sizeof(m_unitNumbers));
    memset(m_slotAssignments, 0, sizeof(m_slotAssignments));
}

void StiDpcUnitAssignment::Serialize(CArchive& ar)
{
    int i, j;
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
		ar << MAX_DPC_UNIT_SLOTS;
        for (i = 0 ; i < MAX_DPC_UNIT_SLOTS ; i++)
        {
            ar << m_unitNumbers[i];
            for (j = 0 ; j < MAX_TEST_SITES ; j++)
                ar << m_slotAssignments[i][j];
        }
	}
	else
	{	// loading
        int numberOfDpcSlotSupported;
        ar >> numberOfDpcSlotSupported;
        if (numberOfDpcSlotSupported > MAX_DPC_UNIT_SLOTS)
            StiGDataCore::MakeFileError ("Dpc Units", MAX_DPC_UNIT_SLOTS, numberOfDpcSlotSupported);
        for (i = 0 ; i < numberOfDpcSlotSupported ; i++)
        {
            ar >> m_unitNumbers[i];
            for (j = 0 ; j < MAX_TEST_SITES ; j++)
                ar >> m_slotAssignments[i][j];
        }
	}
}

CString StiPinMap::MakeMapList(int numberOfSites)
{
    int i;
    CString mapList;
    CString map;
    int slot, pin;
    for (i = 0 ; i < numberOfSites ; i++)
    {
        slot = GetSlot((SITES)i);
        pin  = GetPin((SITES)i);
        map.Empty();
        if (pin != -1 && slot != -1)
            map.Format(StiGDataCore::LoadCString(IDS_MAPF), slot, pin);
        else if (pin != -1 && slot == -1)
            map.Format(StiGDataCore::LoadCString(IDS_MAPF2), pin);
        if (pin == -1 && slot != -1)
            map.Format(StiGDataCore::LoadCString(IDS_MAPF3), slot);
        if (pin == -1 && slot == -1)
            map = StiGDataCore::LoadCString(IDS_MAPF4);
        mapList += map;
    }
    return mapList;
}

StiPinMap::StiPinMap ()
{
	SetType          (0);   
    SetDutPin		 (1);
}

StiPinMap::StiPinMap (const StiPinMap& source)
{
    *this = source;
}

StiPinMap& StiPinMap::operator = (const StiPinMap& source)
{
    int i;
    SetName   (source.GetName());
    SetType   (source.GetType());
    SetDutPin (source.GetDutPin());
    for (i = 0 ; i < MAX_TEST_SITES ; i++)
        m_pinList[i] = source.m_pinList[i];
    return *this;
}

StiPinMap::~StiPinMap ()
{
}

//IMPLEMENT_SERIAL (StiPinMap, CObject, 0x0001)
void StiPinMap::Serialize(CArchive& ar)
{
    int i;
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
		ar << DATACORE_VERSION + PINMAP_OBJECT_VERSION;
        ar << GetName();
        ar << GetDutPin();
        ar << GetType();
        for (i = 0 ; i < MAX_TEST_SITES ; i++)
            m_pinList[i].Serialize(ar);
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > PINMAP_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Pin Map", DATACORE_VERSION + PINMAP_OBJECT_VERSION, version); 
        ar >> m_name;
        ar >> m_dutPin;
        ar >> (int&) m_type;
        for (i = 0 ; i < MAX_TEST_SITES ; i++)
            m_pinList[i].Serialize(ar);
	}
}

CString StiPinMap::CreateIncludeLine()
{
    CString line;
    if (GetType() == 9) // TH_SLOT_DPC
    {
        CString vLine;
        char buf[32];
        int dutPin = GetDutPin();
        vLine += _itoa(dutPin, buf, 10);
        line.Format(StiGDataCore::LoadCString(IDS_CHMAP), GetName(), vLine);
    }
    return line;
}

StiPinGroup::StiPinGroup ()
{
	SetType (0);   
}

StiPinGroup::StiPinGroup (const StiPinGroup& source)
{
    *this = source;
}

StiPinGroup& StiPinGroup::operator = (const StiPinGroup& source)
{
    SetName (source.GetName());
    SetType (source.GetType());
    m_posList.RemoveAll();
    m_nameList.RemoveAll();
    POSITION position;

    position = source.m_nameList.GetHeadPosition();
    while (position)
        m_nameList.AddTail(CString(source.m_nameList.GetNext(position)));

    position = source.m_posList.GetHeadPosition();
    while (position)
        m_posList.AddTail(source.m_posList.GetNext(position));
    return *this;
}

StiPinGroup::~StiPinGroup ()
{
}

void StiPinGroup::CreatePosFromName(class StiPinMapList & pinMapList)
{   // At test program run, optimize pin map access.       
    m_posList.RemoveAll();
    POSITION pos = m_nameList.GetHeadPosition();
    POSITION pinMap;
    CString name;
    while (pos)
    {
        name = m_nameList.GetNext(pos);
        pinMap = pinMapList.FindPinMap(name);
        if (pinMap)
            m_posList.AddTail(pinMap);
    }
}

//IMPLEMENT_SERIAL (StiPinMap, CObject, 0x0001)
void StiPinGroup::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
    int spare = 0;
	if (ar.IsStoring())
	{	// Store
		ar << DATACORE_VERSION + PINMAP_OBJECT_VERSION;
        ar << GetName();
        ar << GetType();
        ar << spare;
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > PINMAP_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Channel Map", DATACORE_VERSION + PINMAP_OBJECT_VERSION, version); 
        ar >> m_name;
        m_type = 9; // TH_SLOT_DPC
        if ((version & 0x0000FFFF) > 1)
        {
            ar >> m_type;
            ar >> spare;
        }
        m_posList.RemoveAll();
        m_nameList.RemoveAll();
	}
    m_nameList.Serialize(ar);
}

void StiPinGroup::AddPinMap (CString& pin)
{
    m_nameList.AddTail(pin);
}

void StiPinGroup::AddPinMap (POSITION pinMap)
{
    m_posList.AddTail(pinMap);
}

POSITION StiPinGroup::FindPinMap (const char* name)
{
    POSITION pos = m_nameList.GetHeadPosition();
    while (pos)
    {
        if (m_nameList.GetAt(pos) == name)
            return pos;
        m_nameList.GetNext(pos);
    }
    return pos;
}

CString StiPinGroup::CreateIncludeLine(StiPinMapList& pinMapList)
{
    CString line;
    CString vLine;
    char buf[32];

    if (GetType() == 9) // TH_SLOT_DPC
    {
        POSITION pinPos = m_nameList.GetHeadPosition();
        while (pinPos)
        {
            int dutPin = -1;
            POSITION pos = pinMapList.FindPinMap(m_nameList.GetNext(pinPos));
            if (pos)
                dutPin = pinMapList.GetPinMap(pos).GetDutPin();
            if (dutPin >= 0)
            {
                vLine += _itoa(dutPin, buf, 10);
                vLine += ',';
            }
        }
        if (vLine.GetLength())
            vLine = vLine.Left(vLine.GetLength() - 1);

        line.Format(StiGDataCore::LoadCString(IDS_CHMAP), GetName(), vLine);
    }
    return line;
}

BOOL StiPinMapList::DoSite(SITES site) const
{
    UINT siteMask = (1 << site);
    BOOL doSite = (m_availableSiteMask & siteMask) & (m_activeSiteMask & siteMask);
    return doSite;
}

BOOL StiPinMapList::AnySiteStillActive() const
{
    UINT siteMask = 1;
    for (UINT i = 1 ; i < m_numberOfSites ; i++)
    {
        siteMask <<= 1;
        siteMask++;
    }
    BOOL siteStillActive = (m_availableSiteMask & siteMask) & (m_activeSiteMask & siteMask);
    return siteStillActive;
}

StiPinMapList::StiPinMapList ()
{
    m_activeSiteMask    = 0xFFFFFFFF;
    m_availableSiteMask = 0xFFFFFFFF;
    SetNumberOfSites (1);
	SetSiteActive    (SITE1);
	SetSiteAvailable (SITE1);
    m_badPinMap.SetName  ("Not Found");
    m_badPinGroup.SetName("Not Found");
    m_messageList = NULL;
}

StiPinMapList::StiPinMapList (const StiPinMapList& source)
{
    *this = source;
}

StiPinMapList& StiPinMapList::operator = (const StiPinMapList& source)
{
    SetMessageList(source.m_messageList);

    m_mapList.RemoveAll();
    POSITION position;
    position = source.m_mapList.GetHeadPosition();
    while (position)
        m_mapList.AddTail(StiPinMap(source.m_mapList.GetNext(position)));

    m_groupList.RemoveAll();
    position = source.m_groupList.GetHeadPosition();
    while (position)
        m_groupList.AddTail(StiPinGroup(source.m_groupList.GetNext(position)));

    return *this;
}

StiPinMapList::~StiPinMapList ()
{
}

void StiPinMapList::CreateGroupPoses()
{   // At test program run, optimize pin map access.       
    POSITION pos = GetGroupHeadPos();
    while (pos)
        GetNextPinGroup(pos).CreatePosFromName(*this);
}

//IMPLEMENT_SERIAL (StiPinMapList, CObject, 0x0001)
void StiPinMapList::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
	}
	else
	{	// loading
        m_mapList.RemoveAll();
	}
    m_mapList.Serialize(ar);
}

void StiPinMapList::SerializePinGroups(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
	}
	else
	{	// loading
        m_groupList.RemoveAll();
	}
    m_groupList.Serialize(ar);
}

template <> void AFXAPI SerializeElements <StiPinMap> ( CArchive& ar, StiPinMap* pPinMaps, int nCount )
{
    for ( int i = 0; i < nCount; i++, pPinMaps++ )
        pPinMaps->Serialize( ar );
}

template <> void AFXAPI SerializeElements <StiPinGroup> ( CArchive& ar, StiPinGroup* pPinGroups, int nCount )
{
    for ( int i = 0; i < nCount; i++, pPinGroups++ )
        pPinGroups->Serialize( ar );
}

void StiPinMapList::Empty (void)
{
    m_mapList.RemoveAll();
    m_groupList.RemoveAll();
}

int  StiPinMapList::AddPinMap (CString& name, UINT type)
{
    StiPinMap newPinMap;
    newPinMap.SetName (name);
    newPinMap.SetType(type);

    return AddPinMap (newPinMap);
}

int  StiPinMapList::AddPinMap (StiPinMap& newPM)
{
    BOOL found = FALSE;
    POSITION pos = m_mapList.GetHeadPosition();
    int count = -1;
    while (pos && ! found)
    {
        StiPinMap& pm = m_mapList.GetNext(pos);
        count++;
        if (pm.GetName() == newPM.GetName())
        {
            found = TRUE;
            pm = newPM;
        }
    }
    if (! found)
    {
        m_mapList.AddTail(newPM);
        count = m_mapList.GetCount();
    }
    return count;
}

int  StiPinMapList::AddPinGroup (CString& name)
{
    StiPinGroup newChannelMap;
    newChannelMap.SetName (name);

    return AddPinGroup (newChannelMap);
}

int  StiPinMapList::AddPinGroup (StiPinGroup& newPM)
{
    BOOL found = FALSE;
    POSITION pos = m_groupList.GetHeadPosition();
    int count = -1;
    while (pos && ! found)
    {
        StiPinGroup& pm = m_groupList.GetNext(pos);
        count++;
        if (pm.GetName() == newPM.GetName())
        {
            found = TRUE;
            pm = newPM;
        }
    }
    if (! found)
    {
        m_groupList.AddTail(newPM);
        count = m_groupList.GetCount();
    }
    return count;
}

StiPinMap& StiPinMapList::GetPinMap (const char* name)
{
    POSITION position;
    position = m_mapList.GetHeadPosition();
    while (position)
    {
        if (m_mapList.GetAt(position).GetName() == name)
            return m_mapList.GetAt(position);
        m_mapList.GetNext(position);
    }

    CString message;
    message.Format(StiGDataCore::LoadCString(IDS_PM_ERROR2), name);
    MakeTraceMessage(message);
    return m_badPinMap;
}

StiPinMap& StiPinMapList::GetPinMap (int index)
{
    if (index >= m_mapList.GetCount())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_PM_ERRORS), index, m_mapList.GetCount());
        MakeTraceMessage(message);
        return m_badPinMap;
    }
    return m_mapList.GetAt(m_mapList.FindIndex (index));
}

StiPinGroup& StiPinMapList::GetPinMapGroup (const char* name)
{   // Either returns a pin group, 
    // or creates a pin group from a single pin map.
    POSITION position;
    position = m_mapList.GetHeadPosition();
    while (position)
    {
        if (m_mapList.GetAt(position).GetName() == name)
        {
            m_dynamicPinGroup.SetName(name);
            m_dynamicPinGroup.AddPinMap(position);
            m_dynamicPinGroup.SetType(m_mapList.GetAt(position).GetType());
            return m_dynamicPinGroup;
        }
        m_mapList.GetNext(position);
    }

    position = m_groupList.GetHeadPosition();
    while (position)
    {
        if (m_groupList.GetAt(position).GetName() == name)
            return m_groupList.GetAt(position);
        m_groupList.GetNext(position);
    }

    CString message;
    message.Format(StiGDataCore::LoadCString(IDS_PM_ERROR2), name);
    MakeTraceMessage(message);
    return m_badPinGroup;
}

void StiPinMapList::ClearDynamicPinGroup ()
{
    m_dynamicPinGroup.EmptyPoses();
}

StiPinGroup& StiPinMapList::GetPinGroup (const char* name)
{
    POSITION position;
    position = m_groupList.GetHeadPosition();
    while (position)
    {
        if (m_groupList.GetAt(position).GetName() == name)
            return m_groupList.GetAt(position);
        m_groupList.GetNext(position);
    }

    CString message;
    message.Format(StiGDataCore::LoadCString(IDS_PM_ERROR2), name);
    MakeTraceMessage(message);
    return m_badPinGroup;
}

StiPinGroup& StiPinMapList::GetPinGroup (int index)
{
    if (index >= m_groupList.GetCount())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_PM_ERRORS), index, m_groupList.GetCount());
        MakeTraceMessage(message);
        return m_badPinGroup;
    }
    return m_groupList.GetAt(m_groupList.FindIndex (index));
}

POSITION StiPinMapList::FindPinMap (const char* name)
{
    POSITION pos = m_mapList.GetHeadPosition();
    while (pos)
        {
        if (m_mapList.GetAt(pos).GetName() == name)
            return pos;
        m_mapList.GetNext(pos);
        }
    return pos;
}

POSITION StiPinMapList::FindPinGroup (const char* name)
{
    POSITION pos = m_groupList.GetHeadPosition();
    while (pos)
        {
        if (m_groupList.GetAt(pos).GetName() == name)
            return pos;
        m_groupList.GetNext(pos);
        }
    return pos;
}

void StiPinMapList::SwapPinMaps (int index1, int index2)
{   // General purpose swap, used to move up/down.
    if (index1 >= 0 && index1 < m_mapList.GetCount() && 
        index2 >= 0 && index2 < m_mapList.GetCount())
    {
        POSITION pos1 = m_mapList.FindIndex(index1);
        POSITION pos2 = m_mapList.FindIndex(index2);
        if (pos1 && pos2)
        {
            StiPinMap temp = m_mapList.GetAt(pos1);
            m_mapList.GetAt(pos1) = m_mapList.GetAt(pos2);
            m_mapList.GetAt(pos2) = temp;
        }
    }
}

void StiPinMapList::SwapPinGroups (int index1, int index2)
{   // General purpose swap, used to move up/down.
    if (index1 >= 0 && index1 < m_groupList.GetCount() && 
        index2 >= 0 && index2 < m_groupList.GetCount())
    {
        POSITION pos1 = m_groupList.FindIndex(index1);
        POSITION pos2 = m_groupList.FindIndex(index2);
        if (pos1 && pos2)
        {
            StiPinGroup temp = m_groupList.GetAt(pos1);
            m_groupList.GetAt(pos1) = m_groupList.GetAt(pos2);
            m_groupList.GetAt(pos2) = temp;
        }
    }
}

CString StiPinMapList::CreatePatternInclude (StiPinMapList& pinMapList)
{
    CString chmapInclude;
    POSITION pos = m_groupList.GetHeadPosition();
    while (pos)
        chmapInclude += m_groupList.GetNext(pos).CreateIncludeLine(pinMapList);
    pos = pinMapList.GetPinHeadPos();
    while (pos)
        chmapInclude += pinMapList.GetNextPinMap(pos).CreateIncludeLine();
    return chmapInclude;
}

BOOL StiPinMapList::IsSiteActive (SITES site) const
{
    BOOL active = m_activeSiteMask & (1 << site);
    active >>= site;
    return active;
}

void StiPinMapList::SetSiteActive (SITES site)
{
    m_activeSiteMask |= (1 << site);
}

void StiPinMapList::SetSiteInActive (SITES site)
{
    m_activeSiteMask &= ~(1 << site);
}

BOOL StiPinMapList::IsSiteAvailable (SITES site) const
{
    BOOL available = m_availableSiteMask & (1 << site);
    available >>= site;
    return available;
}

void StiPinMapList::SetSiteAvailable (SITES site)
{
    m_availableSiteMask |= (1 << site);
}

void StiPinMapList::SetSiteUnAvailable (SITES site)
{
    m_availableSiteMask &= ~(1 << site);
}

void StiPinMapList::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("PinMap List");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}

