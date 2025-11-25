// ***************************************************************************** 
// fx2_digital_connect.cpp
// This is the physical driver for the connect syntax of the FX2 digital. 
// ***************************************************************************** 
#include <UnisonDriver.h>
#include "fx2_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include <FX1_tester_specific.hxx>

#include "XS_Utilities.h"
#include "dev/UTLConnectionManager.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;
static  unsigned FX2_ConnID = 0;
#define DEBUG_FLAG false


// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool RND)
{
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 
// Properties classes

class FX2_DCL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    FX2_DCL () : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_DCL_PATH,
                        GetUsageFlags(true, true, false, true, false),
                        XS_NUM_DIGITAL_CHANNELS,
                        CONNECT_OFF)
    {
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value);
    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
};

void FX2_DCL::Write(const utl_IPinML& pins, const ConnectStateM1D& value)
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter viter (value, piter);
	piter = pins.Begin();

	if (piter.End()) {
	  return; // there is a pin filter which includes all these pins, so there is nothing to do
	}
	
    switch( *viter )
    {
    case CONNECT_ON:
    	evWrite(PERLY, pins, (IntS)0x3);
    	break;
    case CONNECT_OFF:
    	evWrite(PERLY, pins, (IntS)0x2);
    	break;
    default:
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"Incorrect Connect state passed to FX2_DIGITAL/FX2_DCL",
						NO_SITES, ConnectStateS(*viter), __FILE__, __LINE__);
    	break;
    }

	evDelay(500e-6);
}

void FX2_DCL::Read(const utl_IPinML& pins, ConnectStateM1D& value)
{
    IntM1D perly_data(pins.GetNumPins());
    evRead(PERLY, pins, perly_data);
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (value, piter);
    utl_IRIntM1DIter periter (perly_data, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
	  {
		//if (((*periter) & 0x1) == 0x1)
	  if (((*periter) & 0x1000000) == 0x1000000) // SHN - 7/17/11 - the fpga keeps track of what the user has written.  in order to go into VI_MODE_VM, bit the DCL relay (0x1) is disconnected.  Since the PPMU relay is connected and they are actually the same relay, everything still works
            (*viter) = CONNECT_ON;
        else
            (*viter) = CONNECT_OFF;
    }
}

class FX2_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    FX2_ABUS () : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_ABUS_PATH,
                        GetUsageFlags(true, false, false, true, false),
                        XS_NUM_DIGITAL_CHANNELS,
                        CONNECT_OFF)
    {
    }

    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
};

void FX2_ABUS::Read(const utl_IPinML& pins, ConnectStateM1D& value)
{
    IntM1D perly_data(pins.GetNumPins());
    IntM1D pecal_data(pins.GetNumPins());
    evRead(PERLY, pins, perly_data);
    evRead(PECAL, pins, pecal_data);
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (value, piter);
    utl_IRIntM1DIter periter (perly_data, piter);
    utl_IRIntM1DIter peciter (pecal_data, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        if (((*periter) & 0x10) == 0x10) // PERLY ON
        {
            if ( (((*peciter) & 0x1) == 0x1) || (((*peciter) & 0x4) == 0x4)) // PECAL ON (ABUS1 or ABUS3)
                (*viter) = CONNECT_ON;
            else  // PECAL OFF
                (*viter) = CONNECT_OFF;
        }
        else // PERLY OFF
        {
        	(*viter) = CONNECT_OFF;
        }
    }
}

class FX2_ALL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    FX2_ALL () : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_ALL_PATH,
                        GetUsageFlags(false, true, false, true, false),
                        XS_NUM_DIGITAL_CHANNELS,
                        CONNECT_OFF)
    {
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value);
};

void FX2_ALL::Write(const utl_IPinML& pins, const ConnectStateM1D& value)
{
    utl_IPinMLIter piter = pins.Begin();
    if (piter.End())
        return;

    utl_IREnumM1DIter viter (value, piter);

    switch( *viter )
    {
    case CONNECT_OFF:
        //Disconnect DCL
        evWrite(PERLY, pins, (IntS)0x2);
    	break;
    default:
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"Incorrect Connect state passed to FX2_DIGITAL/FX2_ALL",
						NO_SITES, ConnectStateS(*viter), __FILE__, __LINE__);
    	break;
    }

    evDelay(500e-6);
}

class FX2_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML 
{
public:
    FX2_CONNECT_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) 
    {
        // Intentionally left blank
    }
    bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
    {
        return true;
    }  
};

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_QUERY
////////////////////////////////////////////////////////////////////////////////

class FX2_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FX2_PR_ABUS_CONNECT_QUERY (DIGITAL_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
        {}
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};

void dump_connect_query(UTL_ABUS_CONNECT_QUERY_STRUCT &qs, const char* note)
    {
    printf ("Connect query struct: %s\n", note);
    printf ("Path: , Mode: \n");
    int s = qs.ConnectionNum.GetSize();
    
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
        for (int c = 0; c < s; c++)
            {
            int s2 = qs.ConnectionPoints.GetSize(2);
            printf ("ConnectionNum[Site %d][%d] = %d\n",int(*siter), c, qs.ConnectionNum[*siter][c]);
            for (int c2 = 0; c2 < s2; c2++)
                {
                printf ("\tConnectionID[Site %d][%d][%d] = %d   ",int(*siter), c, c2,
                        qs.ConnectionID[*siter][c][c2]);
                printf ("ConnectionPoints[Site %d][%d][%d] = 0X%0X\n",int(*siter), c, c2,
                        qs.ConnectionPoints[*siter][c][c2]);
                
                }
            }
        }
    }
    

void FX2_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
    {
    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    int num_pins = pins.GetNumPins();

    if(DEBUG_FLAG)
        printf( " FX2_PR_ABUS_CONNECT_QUERY::Read  num_pins = %d\n", num_pins );

    utl_IPinMLIter   piter;
    

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();
        int channel = (*piter).GetBoardChannel();
        int slot = (*piter).GetBoardSlot();

        SITE site = (*piter).GetSite();
        int  pin_index = (*piter).GetPinIndex();

        if (DEBUG_FLAG) 
            {
            printf("Abus FX2 query pinloop.  Instance = %d, channel = %d, slot = %d, Path = %d, mode = %d, site = %d, pin_index = %d\n",
                   instance, channel, slot, (int)query.Path, (int)query.Mode, site, pin_index);
            }

        // Instrument Path

        if (query.Path == SYS_PATH_DUT)  // No DUT path, call DUT-AB1
            {
            // Since Abus - Abus is preferred.  Abus connections listed first.
            if (query.Mode == SYS_DIGITAL_MODE_SE_SHORTED)
                {
                query.ConnectionNum[site][pin_index] = 2;
                query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_12;
		query.ConnectionID[site][pin_index][0] = ++FX2_ConnID;
                query.ConnectionPoints[site][pin_index][1] = UTL_ABUS_34;
                query.ConnectionID[site][pin_index][1] = ++FX2_ConnID;
                }
            else if (query.Mode == SYS_DIGITAL_MODE_LOCAL) 
	    	{
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] = UTL_ANY_CALBUS;
		query.ConnectionID[site][pin_index][0] = ++FX2_ConnID;
	    	}
	    else
                {
    				UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"Invalid ABUS connect mode",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return;
                }
            }
        else
            {
    			UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
					"Invalid ABUS connect path",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
            }
        }
    }

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class FX2_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    FX2_PR_ABUS_CONNECT_SETUP (DIGITAL_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML (propertyId, usageFlags)
        {}
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};


void FX2_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
    //    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

    int index = 0;

    int num_pins = pins.GetNumPins();
    utl_IPinMLIter   piter;
    int pin_idx = 0;
    //    int pin_ary[UTL_OVI_MAX_CHANNELS];
    //    int slot_ary[UTL_OVI_MAX_CHANNELS];

    int instance = (*piter).GetInstance();
    SITE site;
    int  pin_index = 0;
    int channel = 0;
    int slot = 0;
    int points = 0;

    int status;

    //VI_CONNECTION_MODE connectMode;

    if(DEBUG_FLAG)
        {
        printf( "FX2_PR_ABUS_CONNECT_SETUP::Write");
        if (setup.Task == UTL_ABUS_CONNECT_TASK)
            printf ("  Connect %d pins " , num_pins);
        else if (setup.Task == UTL_ABUS_DISCONNECT_TASK)
            printf ("  Disconnect %d pins " , num_pins);
        else if (setup.Task == UTL_ABUS_CONNECT_LOCAL_TASK)
            printf ("  Connect local %d pins " , num_pins);
        else if (setup.Task == UTL_ABUS_DISCONNECT_LOCAL_TASK)
            printf ("  Disconnect local %d pins " , num_pins);
        printf (" Path: 0x%x, Mode: 0x%x\n", (int)setup.Path, (int)setup.Mode);
        
        for (piter = pins.Begin(); !piter.End(); piter++)
            {
            instance = (*piter).GetInstance();
            channel = (*piter).GetBoardChannel();
            slot = (*piter).GetBoardSlot();
            pin_index = (*piter).GetPinIndex();
            site = (*piter).GetSite();
            printf ("ConnectionID[Site %d][%d] = %d  instance = %d, channel = %d, slot = %d\n",site, pin_index,
                    setup.ConnectionID[site][pin_index], instance, channel, slot);
            }
        }

    if ((setup.Task == UTL_ABUS_CONNECT_TASK)|| (setup.Task == UTL_ABUS_CONNECT_LOCAL_TASK))
        {
        for (piter = pins.Begin(); !piter.End(); piter++)
            {
            instance = (*piter).GetInstance();
            site = (*piter).GetSite();
            pin_index = (*piter).GetPinIndex();
            points = setup.ConnectionPoints[site][pin_index];
            
            if (points == UTL_ABUS_LOCAL)
                {
                evWrite(PERLY, *piter, (IntS)0x3C); 
                }
            else if (points == UTL_ABUS_12)
                {
                evWrite(PERLY, *piter, (IntS)0x3C); 
                evWrite(PECAL, *piter, (IntS)0x3);
                }
            else  if (points == UTL_ABUS_34)
                {
                evWrite(PERLY, *piter, (IntS)0x3C); 
                evWrite(PECAL, *piter, (IntS)0xC);
                }
	    else if (points & UTL_ANY_CALBUS)
                {
                evWrite(PERLY, *piter, (IntS)0x3C); 
                evWrite(PECAL, *piter, (IntS)0xf0);
                }
            }
        evDelay(500e-6);
        }
    else  //UTL_ABUS_DISCONNECT_TASK
        {
        for (piter = pins.Begin(); !piter.End(); piter++)
            {
            instance = (*piter).GetInstance();
            site = (*piter).GetSite();
            pin_index = (*piter).GetPinIndex();
            points = setup.ConnectionPoints[site][pin_index];
            
            if (points == UTL_ABUS_LOCAL)
                {
                evWrite(PERLY, *piter, (IntS)0x20); 
                }
            else if (points == UTL_ABUS_12)
                {
                evWrite(PERLY, *piter, (IntS)0x20); 
                evWrite(PECAL, *piter, (IntS)0x2);
                }
            else  if (points == UTL_ABUS_34)
                {
                evWrite(PERLY, *piter, (IntS)0x20); 
                evWrite(PECAL, *piter, (IntS)0x8);
                }
	    else if (points & UTL_ANY_CALBUS) 
                {
                evWrite(PERLY, *piter, (IntS)0x20); 
                evWrite(PECAL, *piter, (IntS)0xa0);
                }
            }
        
        evDelay(500e-6);
        }
    }
// ***************************************************************************** 

void FX2_DRIVER::InitializeConnect()
{
    pMan = GetPropertyManager();
		// RegisterProperty calls should start here.
    RegisterProperty (new FX2_DCL ());
    RegisterProperty (new FX2_ABUS ());
    RegisterProperty (new FX2_ALL ());
    RegisterProperty (new FX2_CONNECT_SETUP ());    
    RegisterProperty (new FX2_PR_ABUS_CONNECT_QUERY (DIGITAL_PR_ABUS_CONNECT_QUERY,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new FX2_PR_ABUS_CONNECT_SETUP (DIGITAL_PR_ABUS_CONNECT_SETUP,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));

}
