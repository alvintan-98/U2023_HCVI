/*
 * UTLConnectionManager.cpp
 *
 *  Created on: Nov 2, 2009
 *      Author: mpopov
 */

#include <vector>

#include "UnisonDriver.h"
#include "dev/UTLConnectionManager.h"

using namespace std;

UTL_SYS_CONNECTION_MANAGER *UTL_SYS_CONNECTION_MANAGER::m_instance = 0;

UTL_SYS_CONNECTION_MANAGER::~UTL_SYS_CONNECTION_MANAGER()
{
	if (m_instance != 0)
	{
		delete m_instance;
		m_instance = 0;
	}
}

UTL_SYS_CONNECTION_MANAGER *UTL_SYS_CONNECTION_MANAGER::GetInstance()
{
	if (m_instance == 0)
	{
		m_instance = new UTL_SYS_CONNECTION_MANAGER;
	}
	return m_instance;
}

void UTL_SYS_CONNECTION_MANAGER::AddConnection(const PinML &pins1, const PinML &pins2, const SYSConnectPathS &path1,
	const SYSConnectPathS &path2, const SYSConnectModeS &mode1, const SYSConnectModeS &mode2, const UnsignedM1D &connection_id1,
	const UnsignedM1D &connection_id2, const UnsignedM1D &connection_points1,
	const UnsignedM1D &connection_points2, const Sites &active_sites, const BoolS cpmu_connection, const PinML &refPins1, const PinML &refPins2)
{
	Connections.push_back(UTL_SYS_CONNECTION(pins1, pins2, path1, path2,
                                                                mode1, mode2, connection_id1,
                                                                connection_id2, connection_points1,
                                                                connection_points2, active_sites,
                                                                cpmu_connection, refPins1, refPins2));
}

int UTL_SYS_CONNECTION_MANAGER::GetConnectionNum()
{
	return Connections.size();
}

int UTL_SYS_CONNECTION_MANAGER::GetPinConnectionNum(const PinML &Pins)
    {
    UTL_SYS_CONNECTION *connection;	
    list<UTL_SYS_CONNECTION>::iterator i = Connections.begin();
    
    int ret_count = 0;
    
    for (  ; i != Connections.end(); i++)
        {
        if ((i->GetPin1() == Pins) || (i->GetPin2() == Pins))
            ret_count++;
	}
    return(ret_count);
    }


PinML UTL_SYS_CONNECTION_MANAGER::GetDMMConnectionPin(const PinML &Pins, const SYSConnectModeS mode)
    {
    list<UTL_SYS_CONNECTION>::reverse_iterator i = Connections.rbegin();
    
    for (  ; i != Connections.rend(); i++)
        {
        if ((*i).GetPin1() == Pins)
            {
            if (mode != UTL_VOID)
                (*i).SetMode1(mode);
            return ((*i).GetPin2());
            }
        if ((*i).GetPin2() == Pins)
            {
            if (mode != UTL_VOID)
                (*i).SetMode2(mode);
            return ((*i).GetPin1());
            }
	}
    return(UTL_VOID);
    }


int UTL_SYS_CONNECTION_MANAGER::GetSlotConnectionNum(const int slot)
    {
    if (Connections.size() == 0)
        return(0);

    int cntr = 0;
   
    UTL_SYS_CONNECTION *connection;
    utl_IPinMLIter piter1, piter2;
    list<UTL_SYS_CONNECTION>::iterator i = Connections.begin();
    
    for ( ; i != Connections.end(); i++)
	{
        connection = &(*i);
        
        utl_IPinML ipin1(UTL_GetInternalPinML(connection->GetPin1()));
        utl_IPinML ipin2(UTL_GetInternalPinML(connection->GetPin2()));
        for (piter1 = ipin1.Begin(), piter2 = ipin2.Begin();
             !(piter1.End() || piter2.End());
             piter1++, piter2++)
            {
            if (((connection->GetConnectionPoints1() & UTL_ABUS_LOCAL) == UTL_ABUS_LOCAL) &&
                (connection->GetConnectionID1() == slot))
                cntr++;
            }
	}
    return(cntr);
    }


ConnectStateM1D UTL_SYS_CONNECTION_MANAGER::GetConnectState(const PinML &Pins)
{
    ConnectStateM1D 					state (Pins.GetNumPins());
  	utl_IPinMLIter 						piter;
    utl_IRWEnumM1DIter  				siter (state, piter);
    list<UTL_SYS_CONNECTION>::iterator 	citer;
    PinML								pin;

    utl_IPinML ipins(UTL_GetInternalPinML(Pins));
    for (piter = ipins.Begin(); !piter.End(); ++piter)
    {
    	pin = Pins[(*piter).GetPinIndex()];
    	for (citer = Connections.begin(); citer != Connections.end(); ++citer)
            {
            *siter = CONNECT_OFF;
            const PinML& refPin1 = (*citer).GetRefPin1();
            const PinML& refPin2 = (*citer).GetRefPin2();
                if (((*citer).GetPin1() >= pin || (*citer).GetPin2() >= pin || (refPin1 != UTL_VOID && refPin1 >= pin) || (refPin2 != UTL_VOID && refPin2 >= pin)) &&
                (*citer).GetActiveSites() >= (*piter).GetSite())
                {
                *siter = CONNECT_ON;
                break;
                }
            }
    }        

    return state;
}


const UTL_SYS_CONNECTION &UTL_SYS_CONNECTION_MANAGER::GetConnection(int index)
{
	if (index > Connections.size())
	{
		// TODO: throw an error
	}
	list<UTL_SYS_CONNECTION>::iterator i = Connections.begin();
	while (i != Connections.end() && index > 0)
	{
		i++;
		index--;
	}
	return *i;
}

void UTL_SYS_CONNECTION_MANAGER::DumpConnection(int index)
    {
    int csize = Connections.size();
    
    if (index > csize)
	{
        printf ("Connection index %d larger number of connections %d\n", index, csize);
        return;
	}
    
    if (csize == 0)
	{
        printf ("Connection Manager has no connections\n");
        return;
	}

    int cntr = 0;
   
    UTL_SYS_CONNECTION *connection;
    utl_IPinMLIter piter1, piter2;
    list<UTL_SYS_CONNECTION>::iterator i = Connections.begin();
    
    while (i != Connections.end())
	{
        if ((index == -1) || (cntr == index))
            {
            connection = &(*i);
            printf ("Connection entry %d\n", cntr);
            printf ("\tPaths[%d][%d], Modes[%d][%d]\n", (int)connection->GetPath1(), (int)connection->GetPath2(),
                    (int)connection->GetMode1(), (int)connection->GetMode2());

            utl_IPinML ipin1(UTL_GetInternalPinML(connection->GetPin1()));
            utl_IPinML ipin2(UTL_GetInternalPinML(connection->GetPin2()));
            for (piter1 = ipin1.Begin(), piter2 = ipin2.Begin();
                 !(piter1.End() || piter2.End());
                 piter1++, piter2++)
                {
                
                // A lot of these are just to support print statements.
                SITE s1 = (*piter1).GetSite();
                int instance1 = (*piter1).GetInstance();
                int channel1 = (*piter1).GetBoardChannel();
                int slot1 = (*piter1).GetBoardSlot();
                int cage1 = slot1/32;
                int pin_index1 = (*piter1).GetPinIndex();
                UnsignedM1D lp1 = connection->GetConnectionPoints1();
                UnsignedM1D id1 = connection->GetConnectionID1();
                
                SITE s2 = (*piter2).GetSite();
                int instance2 = (*piter2).GetInstance();
                int channel2 = (*piter2).GetBoardChannel();
                int slot2 = (*piter2).GetBoardSlot();
                int cage2 = slot2/32;
                int pin_index2 = (*piter2).GetPinIndex();
                UnsignedM1D lp2 = connection->GetConnectionPoints2();
                UnsignedM1D id2 = connection->GetConnectionID2();

                printf ("\tSite %d(%d), Instance[%d][%d], Channel[%d][%d], Slot[%d][%d], Cage[%d][%d], PinIndex[%d][%d]\n",
                        s1, s2, instance1, instance2, channel1, channel2, slot1, slot2, cage1, cage2, pin_index1, pin_index2);
                printf ("\tIDs[%d][%d]   Points[0x%0x][0x%0x]    %s\n", id1[s1][pin_index1], id2[s2][pin_index2],
                        lp1[s1][pin_index1], lp2[s2][pin_index2], connection->GetCpmuConnection() ? "CPMU" : "    ");
                }
            }
        i++;
        cntr++;
	}
    }


void UTL_SYS_CONNECTION_MANAGER::DeleteConnection(const PinML &Pins1, const PinML &Pins2)
{
	list<UTL_SYS_CONNECTION>::iterator i = Connections.begin();

	while (i != Connections.end())
	{
		if (((*i).GetPin1() == Pins1 && (*i).GetPin2() == Pins2) ||
			((*i).GetPin1() == Pins2 && (*i).GetPin2() == Pins1))
		{
			i = Connections.erase(i);
			continue;
		}
		i++;
	}
}


bool UTL_SYS_CONNECTION_MANAGER::IsConnected(const PinML &Pins1, const PinML &Pins2, 
                                             const SYSConnectPathS &path1, const SYSConnectPathS &path2, 
                                             const SYSConnectModeS &mode1, const SYSConnectModeS &mode2)
    {
    UTL_SYS_CONNECTION *connection;	list<UTL_SYS_CONNECTION>::iterator i = Connections.begin();
    
    while (i != Connections.end())
	{
        if ((*i).GetPin1() == Pins1 && (*i).GetPin2() == Pins2)
            {
            if (((*i).GetPath1() == path1) &&
                ((*i).GetPath2() == path2) &&
                ((*i).GetMode1() == mode1) &&
                ((*i).GetMode2() == mode2))
                return (true);
            }
        else if ((*i).GetPin1() == Pins2 && (*i).GetPin2() == Pins1)
            {
            if (((*i).GetPath1() == path2) &&
                ((*i).GetPath2() == path1) &&
                ((*i).GetMode1() == mode2) &&
                ((*i).GetMode2() == mode1))
                return (true);
            }
        i++;
	}
    return (false);
    }


void UTL_SYS_CONNECTION_MANAGER::DeleteConnection(int index)
    {
    if (index > Connections.size())
	{
        // TODO: throw an error
	}
    int cntr = 0;
    UTL_SYS_CONNECTION *connection;
    list<UTL_SYS_CONNECTION>::iterator i = Connections.begin();
    
    while (i != Connections.end())
	{
        if (cntr == index)  // We found the right one
            {
            connection = &(*i);
            i = Connections.erase(i);
            return;
            }
        i++;
        cntr++;
	}
    }

void UTL_SYS_CONNECTION_MANAGER::ClearConnections()
    {
    Connections.clear();
    for (int id = 0; id < UTL_SYS_BUS_NUM; ++id)
        ABUSUsage[id] = 0;
    }


void UTL_SYS_CONNECTION_MANAGER::SetBusUsage(UTL_SYS_BUS bus_id, unsigned  usage)
{
	ABUSUsage[bus_id] = usage;
}


void UTL_SYS_CONNECTION_MANAGER::AddBusUsage(UTL_SYS_BUS bus_id, unsigned  usage)
{
	ABUSUsage[bus_id] |= usage;
}

void UTL_SYS_CONNECTION_MANAGER::RemoveBusUsage(UTL_SYS_BUS bus_id, unsigned  usage)
{
	ABUSUsage[bus_id] &= ~usage;
}

unsigned UTL_SYS_CONNECTION_MANAGER::GetBusUsage(UTL_SYS_BUS bus_id)
{
	return ABUSUsage[bus_id];
}
