/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "REDDRAGONCommonFunctions.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

using namespace LTXC;
using namespace REDDRAGON;
using namespace REDDRAGONFunctions;

namespace {

    typedef std::map<StringS, Cosmos::BitMask> SlotsMap; // map<hwtype, BitMask of slots>
    SlotsMap digSlots; // Call GetDigSlots() to access this map
    
}

Cosmos::BitMask const &REDDRAGONFunctions::GetDigSlots(StringS const &hwType)
{
    bool isTrace(false);
    if (digSlots.empty()) {
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        for (int sdx(0), sLen(RFDIAG.GetNumDIGs()); sdx < sLen; ++sdx) {
            IntS const &digSlot(RFDIAG.GetDIGSlot(sdx));
            BoolS slotValid(false);
            StringS1D const &htInfo(SYS.GetHardwareType(digSlot, slotValid));
            if (slotValid) {
                // Iterate and add all hwtypes of each slot if applicable
                for (RStringS1DIter htr(htInfo.Begin()); !htr.End(); ++htr)
                    digSlots[*htr] += digSlot;
            }
        }
        if (digSlots.empty()) // no hwtypes found
            ERR.ReportError(ERR_INTERNAL, "At least one DSP DIG instrument type is required", UTL_VOID, NO_SITES, UTL_VOID);
        else if (isTrace)
            for (auto const &entry : digSlots)
                std::cout << "digSlots[\"" << entry.first << "\"] = " << entry.second << std::endl;
    }

    SlotsMap::const_iterator str(digSlots.find(hwType));
    if (str == digSlots.end())
        return Cosmos::BitMask::emptyMask(); // If no slot data found, return empty BitMask
    return str->second;
}

//--------------------------------------------------------------------------------------------------------
fffMap REDDRAGONFunctions::MapFFFToFirst16Ports(fffMap origMap)
{
    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "REDDRAGONBase::MapFFFToFirst16Ports " << std::endl;

    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);

    //get max gen freq
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    
    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[16];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
        switch( portNum )
        {
        case 1:
        case 17:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 2:
        case 18:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        case 3:
        case 19:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 2" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[2].insert(*origFreqListIter);
                }
                break;
            }
        case 4:
        case 20:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 3" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[3].insert(*origFreqListIter);
                }
                break;
            }
        case 5:
        case 21:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 4" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[4].insert(*origFreqListIter);
                }
                break;
            }
        case 6:
        case 22:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 5" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[5].insert(*origFreqListIter);
                }
                break;
            }
        case 7:
        case 23:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 6" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[6].insert(*origFreqListIter);
                }
                break;
            }
        case 8:
        case 24:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 7" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[7].insert(*origFreqListIter);
                }
                break;
            }
        case 9:
        case 25:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[8].insert(*origFreqListIter);
                }
                break;
            }
        case 10:
        case 26:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[9].insert(*origFreqListIter);
                }
                break;
            }
        case 11:
        case 27:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 2" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[10].insert(*origFreqListIter);
                }
                break;
            }
        case 12:
        case 28:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 3" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[11].insert(*origFreqListIter);
                }
                break;
            }
        case 13:
        case 29:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 4" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[12].insert(*origFreqListIter);
                }
                break;
            }
        case 14:
        case 30:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 5" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[13].insert(*origFreqListIter);
                }
                break;
            }
        case 15:
        case 31:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 6" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[14].insert(*origFreqListIter);
                }
                break;
            }
        case 16:
        case 32:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 7" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[15].insert(*origFreqListIter);
                }
                break;
            } 
        default:
            if(mapFFFTrace)	std::cout << " failure" << std::endl;
            // do nothing
        } //switch
    } //mapiter
    
    // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;
    for( int i = 1; i <= 16; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[std::pair<int, int>(i, 0)] = newFreqList; //ports 1-8 correspond to the first port on each of the port modules
    }

    return newMap;
} // end MapFFFToFirst16Ports

//--------------------------------------------------------------------------------------------------------
fffMap REDDRAGONFunctions::MapFFFToOnePortPerModule(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerModule " << std::endl;
  
    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);
    
    //get max gen freq
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
        switch( portNum )
        {
        case 1:
        case 9:
        case 17:
        case 25:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 2:
        case 10:
        case 18:
        case 26:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        case 3:
        case 11:
        case 19:
        case 27:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 2" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[2].insert(*origFreqListIter);
                }
                break;
            }
        case 4:
        case 12:
        case 20:
        case 28:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 3" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[3].insert(*origFreqListIter);
                }
                break;
            }
        case 5:
        case 13:
        case 21:
        case 29:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 4" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[4].insert(*origFreqListIter);
                }
                break;
            }
        case 6:
        case 14:
        case 22:
        case 30:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 5" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[5].insert(*origFreqListIter);
                }
                break;
            }
        case 7:
        case 15:
        case 23:
        case 31:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 6" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[6].insert(*origFreqListIter);
                }
                break;
            }
        case 8:
        case 16:
        case 24:
        case 32:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 7" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[7].insert(*origFreqListIter);
                }
                break;
            }
        default:
            if(mapFFFTrace)	std::cout << " failure" << std::endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 8; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[std::pair<int, int>(i, 0)] = newFreqList; //ports 1-8 correspond to the first port on each of the port modules
    }

    return newMap;
} // end MapFFFToOnePortPerModule



//--------------------------------------------------------------------------------------------------------
fffMap REDDRAGONFunctions::MapFFFToOnePortPerBrick(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerBrick " << std::endl;
     
    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);
    
    //get max gen freq
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        //keep track of the frequencies for the port associated with this brick
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each brick.  Sets do not allow duplicates
        switch( portNum )
        {
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
        case 17:
        case 19:
        case 21:
        case 23:
        case 25:
        case 27:
        case 29:
        case 31:
            {    //loop through all the frequencies for this port and add it to the set in brick1(ODD ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
        case 18:
        case 20:
        case 22:
        case 24:
        case 26:
        case 28:
        case 30:
        case 32:
            {    //loop through all the frequencies for this port and add it to the set in brick2(EVEN ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        default:
            if(mapFFFTrace)	std::cout << " failure" << std::endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 2; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[std::pair<int, int>(i, 0)] = newFreqList; //ports 1-2 correspond to the first port on each brick
    }

    return newMap;
} // end MapFFFToOnePortPerBrick


//--------------------------------------------------------------------------------------------------------
fffMap REDDRAGONFunctions::MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz " << std::endl;
    
    //get max gen freq, fix to 8.5GHz if not 6GHz 
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;
    
    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        //keep track of the frequencies for the port associated with this brick
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each brick.  Sets do not allow duplicates
        switch( portNum )
        {
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
        case 17:
        case 19:
        case 21:
        case 23:
        case 25:
        case 27:
        case 29:
        case 31:
            {    //loop through all the frequencies for this port and add it to the set in brick1(ODD ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;

                    // skip frequencies <10MHz and >8.5GHz
                    if ((*origFreqListIter >= 10e6) && (*origFreqListIter <= maxFreq))
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
        case 18:
        case 20:
        case 22:
        case 24:
        case 26:
        case 28:
        case 30:
        case 32:
            {    //loop through all the frequencies for this port and add it to the set in brick2(EVEN ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;

                    // skip frequencies <10MHz and >8.5GHz
                    if ((*origFreqListIter >= 10e6) && (*origFreqListIter <= maxFreq))
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        default:
            if(mapFFFTrace)	std::cout << " failure" << std::endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 2; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[std::pair<int, int>(i, 0)] = newFreqList; //ports 1-2 correspond to the first port on each brick
    }

    return newMap;
} // end MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz

//--------------------------------------------------------------------------------------------------------
fffMap REDDRAGONFunctions::MapFFFToOnePortPerSystemRemoveBelow600MHzAbove10600MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerSystemRemoveBelow600MHzAbove10600MHz " << std::endl;
       
    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);

    bool foundPort1 = false;
    
    //get max gen freq, fix to 10.6GHz if not 6GHz 
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = REDDRAGON_FREQUENCY_MAX;

    doubleSet origFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSet;  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        //the first element is the port number
        unsigned short portNum = (*mapIter).first.first; 

        //the second element is the port Frequency List
        origFreqList = (*mapIter).second; 
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        // determine if port 1 is in the list
        if( portNum==1)
            foundPort1 = true;

        //keep track of the frequencies for the port
        doubleSet::iterator origFreqListIter;

        //iterate through the map and populate the sets corresponding the system.  Sets do not allow duplicates.
        //loop through all the frequencies for this port and add it to the set
        for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
        {
            if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;

            // skip frequencies <10MHz and >8.5GHz
            if ((*origFreqListIter >= 10e6) && (*origFreqListIter <= maxFreq))
                portFreqSet.insert(*origFreqListIter);
        }
    } //mapiter
      
    // make a new frequency list
    doubleSet newFreqList;
    newFreqList.clear();
    doubleSet::iterator portFreqSetIter;
    for( portFreqSetIter = portFreqSet.begin(); portFreqSetIter != portFreqSet.end(); portFreqSetIter++ ) 
        newFreqList.insert(*portFreqSetIter);

    // first port in the system
    int firstPort = 0;
    if(foundPort1)
    {
        firstPort=1;
    }
    else
    {
        firstPort=2;
    }

    // create an fffmap to pass back to the calObj
    fffMap newMap;
    if(!newFreqList.empty()) 
        newMap[std::pair<int, int>(firstPort, 0)] = newFreqList; // firstPort in the system ( 1-2 correspond to the first port in the system)


    return newMap;
} // end MapFFFToOnePortPerSystemRemoveBelow600MHzAbove10600MHz


//--------------------------------------------------------------------------------------------------------
fffMap REDDRAGONFunctions::MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz " << std::endl;
       
    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);

    bool foundPort1 = false;
    
    //get max gen freq, fix to 8.5GHz if not 6GHz 
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;

    doubleSet origFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSet;  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        //the first element is the port number
        unsigned short portNum = (*mapIter).first.first; 

        //the second element is the port Frequency List
        origFreqList = (*mapIter).second; 
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        // determine if port 1 is in the list
        if( portNum==1)
            foundPort1 = true;

        //keep track of the frequencies for the port
        doubleSet::iterator origFreqListIter;

        //iterate through the map and populate the sets corresponding the system.  Sets do not allow duplicates.
        //loop through all the frequencies for this port and add it to the set
        for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
        {
            if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;

            // skip frequencies <10MHz and >8.5GHz
            if ((*origFreqListIter >= 10e6) && (*origFreqListIter <= maxFreq))
                portFreqSet.insert(*origFreqListIter);
        }
    } //mapiter
      
    // make a new frequency list
    doubleSet newFreqList;
    newFreqList.clear();
    doubleSet::iterator portFreqSetIter;
    for( portFreqSetIter = portFreqSet.begin(); portFreqSetIter != portFreqSet.end(); portFreqSetIter++ ) 
        newFreqList.insert(*portFreqSetIter);

    // first port in the system
    int firstPort = 0;
    if(foundPort1)
    {
        firstPort=1;
    }
    else
    {
        firstPort=2;
    }

    // create an fffmap to pass back to the calObj
    fffMap newMap;
    if(!newFreqList.empty()) 
        newMap[std::pair<int, int>(firstPort, 0)] = newFreqList; // firstPort in the system ( 1-2 correspond to the first port in the system)


    return newMap;
} // end MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz

fffMap REDDRAGONFunctions::MapFFFRemoveAboveMaxSourceFreq(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) std::cout << "Executing -> " << "MapFFFRemoveAboveMaxSourceFreq " << std::endl;

    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);
    
    doubleSet* pOrigFreqList;
    fffMapIter mapIter;
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
        {
            if ((*myFreqIter > maxFreq))
            {
                pOrigFreqList->erase(*myFreqIter);   
            }
        }
    }//mapiter

    return origMap;
}


fffMap REDDRAGONFunctions::MapFFFRemoveNonRD6Ports(fffMap origMap)
{
    std::cout << "Executing -> " << "MapFFFRemoveNonRD6Ports " << std::endl;

    fffMapIter mapIter;
    
     int numPorts = RF_PORT_NUM - 1;
    
    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        const std::pair<int, int>* ports = &(*mapIter).first; //the first element is the port pair
        
        //otherwise only half the ports are available
        bool isValidRD6Port = (ports->first <= numPorts/2 && ports->second <= numPorts/2);
        
        if (!isValidRD6Port)
            origMap.erase(mapIter);
        
    }//mapiter

    return origMap;
}


