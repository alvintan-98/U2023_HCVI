#include "Ddp/Ddp.h"
#include "extm_common.h"
#include "evx_include/tester_resource.h"
#include "Ddp/DdpPinList.h"

short ExtmMapPinSet ( unsigned short pins[], unsigned short n_sites, bool HVDP );

// Conventions:
//
// - One to one mapping (each resource can be mapped only once)
// - No unit mapping if card spead across sites
// - If pin for site 1 cannot be mapped, the whole set is ignored.

void LogMessage ( char * message )
{
  char buffer[2048];

  StiTraceForEnvision ( message, STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
  sprintf (buffer, "%s\n", message);
  tcLog(EXTM_P_FILE|EXTM_P_PRT, buffer);
}

void ResetDigitalMap ( void )
{
    ExtmDdpMapped = false;
    ExtmHvdpMapped = false;
}

bool ExtmMapDigitalPins ( PINMAP_STRUCT * pinmap_ptr, unsigned long n_pins, unsigned long n_instrs, unsigned long n_sites, bool HVDP )
{
  unsigned short mappedPins = 0;
  bool mapTry = false;

  char buf [256];

  unsigned short chan[16];
  unsigned long ipin;

  StiDdp ddp;

  if ( ( HVDP && !ExtmHvdpMapped ) || ( !HVDP && !ExtmDdpMapped) )
  {
    if ( !ExtmDdpMapped && !ExtmHvdpMapped )
      ddp.UnMap ( false );

    if ( HVDP )
      ExtmHvdpMapped = true;
    else
      ExtmDdpMapped = true;

    for (int pin=0; pin<n_pins; pin++)
    {
      if ( HVDP )
        ipin = (pinmap_ptr->pin_instr_to_ipin_array + (n_instrs * pin))[evCXHVDP];
      else
        ipin = (pinmap_ptr->pin_instr_to_ipin_array + (n_instrs * pin))[evDDP];

      if(ipin < PINMAP_BOUND_ERR)  ///If this is a DDP pin
      {
        chan[0] = ipin_to_chan(ipin,1); //Get chan for site 1

        if(chan[0]>0 && chan[0] <=DDP_MAX_CHANS) //If valid channel
        {
          for(int s=2; s<=n_sites; s++)   
          {
            chan[s-1]=ipin_to_chan(ipin,s);   //Get channels for other sites
          }

          mapTry = true;

          mappedPins += ExtmMapPinSet (chan, n_sites, HVDP);
        }
      }
    }

    if ( !mappedPins )
    {
      if ( HVDP )
      {
	if ( ExtmDdpMapFail )
	  ddp.UnMap ( true );
      }
      else
      {
	ExtmDdpMapFail = true;
      }

      if ( mapTry )
      {
        sprintf ( buf,"No Digital Pins were mapped. Reinitializing default mapping.");
        LogMessage(buf);
        return (false);
      }
       
      return true;
    }
    else
    {
      if ( !HVDP )
	ExtmDdpMapFail = false;
      else
	for ( int s = 2; s <= VPinMap::NumberOfSites(); s++ )
	  ddp.DisableSite ( s );	
    }
  }

  return true;
}

short ExtmMapPinSet ( unsigned short pins[], unsigned short n_sites, bool HVDP )
{
  char buf[256], buf2[256];

  short DDSlot, DDChan, DDPin, DDUnit, DDSite, DDMPin, DDMUnit;
  short mappedPins = 0;
  BOOL shared = FALSE;

  StiDdp ddp;

  for ( unsigned short pin = 0; pin < n_sites; pin++ ) {
    for ( unsigned short spin = 0; spin < n_sites; spin++ ) {
      if ( (pins[pin] == pins[spin]) && (pin != spin) )
        shared = TRUE;   
    } 
  }
  
  for ( unsigned short pin = 0; pin < n_sites; pin++ )
  {
    if ( !pin ) DDPin = pins[pin];

    ddp.GetDefaultPin (pins[pin], &DDSlot, &DDChan);

    if ( DDSlot == -1 || DDChan == -1 )
    {
      sprintf ( buf, "Mapping of DDP%d FAILED. Not a digital pin.", pins[pin] );
      LogMessage(buf);
      if ( !pin ) DDPin = -1;
    }
    else if ( DDSlot == 0 || DDChan == 0 )
    {
      sprintf ( buf, "Mapping of DDP%d FAILED. Hardware not found.", pins[pin] );
      LogMessage(buf);
      if ( !pin ) DDPin = -1;
    }
    else
    {
      ddp.DutPin (&DDSite, DDSlot, DDChan, &DDMPin, shared);

      if ( DDMPin != 0 )
      {
        if ( DDMPin == -1 ) {
	  sprintf ( buf, "Mapping of DDP%d FAILED. Mapping Error.", pins[pin] );
	  LogMessage(buf);
          if ( !pin ) DDPin = -1;
	} else if (shared == FALSE) {
          //SPR 92694 print message not necessary
          //User would get notification in Package tool that DDP chan used more than once,
          //so no need to tell him mapping twice.
          //If same DDP chan used on more than one site, will get message above.
	  //sprintf ( buf, "Mapping of DDP%d FAILED. Pin already mapped.", pins[pin] );
	  //LogMessage(buf);
          if ( !pin ) DDPin = -1;
	}
      }
    }

    if ( DDPin == -1 )
    {
      if ( n_sites > 1 )
      {
        sprintf ( buf, "Site 1 mapping failed. DDP%d", pins[1] );
        for (unsigned short cpin = 2; cpin < n_sites; cpin++)
        {
          snprintf (buf2, sizeof(buf2), "%s, DDP%d", buf, pins[cpin]);
          strcpy(buf, buf2);
        }

        if ( n_sites == 2 )
            strcat (buf, "is ignored.");
        else
            strcat (buf, "are ignored.");
        LogMessage (buf);
      }

      return 0;
    }

    if ( DDSlot > 0 && DDChan > 0 )
    {
      // Verifying PinCard mapping
      if ( !pin )
      {
        ddp.GetDefaultUnit ( &DDUnit, DDSlot );

        if ( DDUnit == -1 )
        {
          sprintf ( buf, "Unable to identify board resource assisiated with DDP%d.", pins[pin] );
          LogMessage(buf);
        }
      }

      if ( DDUnit > 0 )
      {
        ddp.GetUnitMap ( &DDSite, DDSlot, &DDMUnit );

        if ( DDMUnit == 0 )
        {
          if ( ddp.MapMultiPinCard ( pin+1, DDUnit, DDSlot, FALSE ) != STISTATUS_OK )
          {
            sprintf (buf, "Mapping of pin card resource assosiated with DDP%d FAILED.", pins[pin] );
            LogMessage(buf);
          }
        }
	else if ( DDMUnit == -1 )
	{
	  sprintf ( buf, "Mapping of pin card resource assosiated with DDP%d FAILED.", pins[pin] );
	  LogMessage(buf);
	}
#if 0 //MA
        else if ( DDMUnit != DDUnit || DDSite != (pin+1) )
        {
          ddp.UnMapPinCard ( DDSite, DDMUnit, false );
        }
#endif //MA
      }

      if ( ddp.MapMultiDUTPin(pin+1, DDPin, DDSlot, DDChan, shared ) != STISTATUS_OK )
      {
        sprintf ( buf, "Mapping of DDP%d FAILED.", pins[pin] );
        LogMessage(buf);
      }
      else
      {
        mappedPins++;
      }
    }
  }

  if ( HVDP && mappedPins )
  {
    for ( int s = 1; s <= VPinMap::NumberOfSites(); s++ )
      ddp.EnableSite ( s );

    sprintf ( buf, "%d", DDPin );
    ddp.SetHVDP (buf, TRUE);
  }

  return mappedPins;
}

