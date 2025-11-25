#include "DdpPinList.h"
#include "../StepBusIo.h"
#include "../../IDrivers/Hvdp/HvdpIDriver.h"
#include "DdpDsqList.h"
#include "Source/IDrivers/IDriver.h"
#include "InstrumentConfig.h"

typedef struct {
    unsigned short num;
    unsigned short slot;
    unsigned short min;
    unsigned short max;
  } DDP_SINGLE_SLOT_MAP;

static DDP_SINGLE_SLOT_MAP CxDefaultPinMap[ACTUAL_TESTHEAD_SLOTS] = {
    { 21, 0 , 321, 336 },
    { 20, 1 , 305, 320 },
    { 19, 2 , 289, 304 },
    { 16, 3 , 241, 256 },
    { 8 , 4 , 113, 128 },
    { 6 , 5 , 81 , 96  },
    { 14, 6 , 209, 224 },
    { 12, 7 , 177, 192 },
    { 10, 8 , 145, 160 },
    { 3 , 9 , 33 , 48  },
    { 1 , 10, 1  , 16  },
    { 22, 11, 337, 352 },
    { 2 , 12, 17 , 32  },
    { 4 , 13, 49 , 64  },
    { 9 , 14, 129, 144 },
    { 11, 15, 161, 176 },
    { 13, 16, 193, 208 },
    { 5 , 17, 65 , 80  },
    { 7 , 18, 97 , 112 },
    { 15, 19, 225, 240 },
    { 17, 20, 257, 272 },
    { 18, 21, 273, 288 }
};

static DDP_SINGLE_SLOT_MAP MX20CDefaultPinMap[ACTUAL_TESTHEAD_SLOTS] = {
    { 21, 0 , 321, 336 },
    { 20, 1 , 305, 320 },
    { 19, 2 , 289, 304 },
    { 16, 3 , 241, 256 },
    { 8 , 13 , 113, 128 },
    { 6 , 14 , 81 , 96  },
    { 14, 4 , 209, 224 },
    { 12, 5 , 177, 192 },
    { 10, 6 , 145, 160 },
    { 3 , 15 , 33 , 48  },
    { 1 , 16, 1  , 16  },
    { 22, 17, 337, 352 },
    { 2 , 18, 17 , 32  },
    { 4 , 19, 49 , 64  },
    { 9 , 7, 129, 144 },
    { 11, 8, 161, 176 },
    { 13, 9, 193, 208 },
    { 5 , 20, 65 , 80  },
    { 7 , 21, 97 , 112 },
    { 15, 10, 225, 240 },
    { 17, 11, 257, 272 },
    { 18, 12, 273, 288 }
};

static DDP_SINGLE_SLOT_MAP DMXDefaultPinMap[ACTUAL_TESTHEAD_SLOTS] = {
    { 0, 0 ,  0,  0 },
    { 0, 1 ,  0,  0 },
    { 0, 2 ,  0,  0 },
    { 5, 3 , 65, 80 },
    { 3, 4 , 33, 48 },
    { 1, 5 ,  1, 16 },
    { 0, 6 ,  0,  0 },
    { 2, 7 , 17, 32 },
    { 4, 8 , 49, 64 },
    { 0, 9 ,  0,  0 },
    { 0, 10,  0,  0 },
    { 0, 11,  0,  0 },
    { 0, 12,  0,  0 },
    { 0, 13,  0,  0 },
    { 0, 14,  0,  0 },
    { 0, 15,  0,  0 },
    { 0, 16,  0,  0 },
    { 0, 17,  0,  0 },
    { 0, 18,  0,  0 },
    { 0, 19,  0,  0 },
    { 0, 20,  0,  0 },
    { 0, 21,  0,  0 }
};

static DDP_SINGLE_SLOT_MAP AMXDefaultPinMap[OEM_TESTHEAD_SLOTS] = {
    { 0 , 0 , 0  , 0   },
    { 0 , 1 , 0  , 0   },
    { 0 , 2 , 0  , 0   },
    { 0 , 3 , 0  , 0   },
    { 0 , 4 , 0  , 0   },
    { 0 , 5 , 0  , 0   },
    { 0 , 6 , 0  , 0   },
    { 0 , 7 , 0  , 0   },
    { 0 , 8 , 0  , 0   },
    { 0 , 9 , 0  , 0   },
    { 0 , 10, 0  , 0   },
    { 0 , 11, 0  , 0   },
    { 0 , 12, 0  , 0   },
    { 7 , 13, 97 , 112 },
    { 5 , 14, 65 , 80  },
    { 3 , 15, 33 , 48  },
    { 1 , 16, 1  , 16  },
    { 0 , 17, 0  , 0   },
    { 2 , 18, 17 , 32  },
    { 4 , 19, 49 , 64  },
    { 6 , 20, 81 , 96  },
    { 8 , 21, 113, 128 },
};

static DDP_SINGLE_SLOT_MAP CobraDefaultPinMap[OEM_TESTHEAD_SLOTS] = {
    { 0, 0 , 0  , 0   },
    { 0, 1 , 0  , 0   },
    { 0, 2 , 0  , 0   },
    { 0, 3 , 0  , 0   },
    { 0, 4 , 0  , 0   },
    { 0, 5 , 0  , 0   },
    { 0, 6 , 0  , 0   },
    { 0, 7 , 0  , 0   },
    { 0, 8 , 0  , 0   },
    { 0, 9 , 0  , 0   },
    { 0, 10, 0  , 0   },
    { 0, 11, 0  , 0   },
    { 0, 12, 0  , 0   },
    { 7, 13, 97 , 112 },
    { 5, 14, 65 , 80  },
    { 3, 15, 33 , 48  },
    { 1, 16, 1  , 16  },
    { 0, 17, 0  , 0   },
    { 2, 18, 17 , 32  },
    { 4, 19, 49 , 64  },
    { 6, 20, 81 , 96  },
    { 8, 21, 113, 128 },
    { 0, 22, 0  , 0   },
    { 0, 23, 0  , 0   },
    { 0, 24, 0  , 0   },
    { 0, 25, 0  , 0   },
    { 0, 26, 0  , 0   },
    { 0, 27, 0  , 0   },
    { 0, 28, 0  , 0   },
    { 0, 29, 0  , 0   },
    { 0, 30, 0  , 0   },
    { 0, 31, 0  , 0   }
};

#define IS_SITE_ENABLED(site) ( ((*data.ActiveSites) & (1 << ((site)-1))) ? true : false )
#define IS_SITE_ENABLED_FRIEND(site) ( ((*VPinMap::data.ActiveSites) & (1 << ((site)-1))) ? true : false )

//**************************************************************************
//
// FUNCTION:    VPinList::VPinList
//
// PARAMETERS:  
//  chanMap   input channel map.
//        Either a single number represending a single DUT pin or
//        an ASCII string represending a valid channel map defined
//        in the current pattern file
//
//**************************************************************************

VPinMap VPinList::pinMap;

VPinList::VPinList ()
{
  MultiSite = false;
  PhysicalList = false;
  numPins = 0;
  pinList = (short *)0;
  allPins = 0;
  fullPinList = (short *)0;
  Reset ();
}

#define VCHANNEL    1
#define VPHYSICAL   2

static inline short VPinListGetNumber ( char ** str )
{
    short num = 0;

    if ( !isdigit(**str) )
        return -1;

    for (; isdigit(**str); (*str)++)
    {
        num *= 10;
        num += **str - '0';
    }

    return num;
}

static inline bool VPinListIsSeparator (char ** str)
{
    char seps[]   = " ,\t\n";

	bool isSep, status = false;
	char * sep;

	do
	{
		if ( !(**str) )		// EoL is a separator, however we do not wish to advance beyond that.
			return true;

		sep = seps;
		isSep = false;

		while (*sep && !isSep)
		{
			if ( **str == *sep )
			{
			  isSep = true;
			  status = true;
			}
	        sep++;
		}

		if ( isSep )
			(*str)++;
	}
	while (isSep);

    return status;
}

VPinList::VPinList (const char *channelMap)
{
  pinList = (short *)0;
  fullPinList = (short *)0;
  numPins = 0;
  allPins = 0;

  if (DdpIsDsq() == FALSE)
  {
    Reset ();
    return;
  }

  if (!channelMap || channelMap == NULL)
  {
    Reset ();
    return;
  }

  MultiSite = false;
  PhysicalList = false;

  char *chanMap;
    
  unsigned short state = 0;
    
  chanMap = (char*)channelMap;

  for (bool cnd = true; cnd; )
  {
    while(*chanMap && isspace(*chanMap)) chanMap++;

    if ( *chanMap == '\0' )
        cnd = false;
    else if ( *chanMap == '~' ) // Physical mapping
        state |= VPHYSICAL;
    else if ( *chanMap == '@' ) // Channel presentation
        state |= VCHANNEL;
    else 
        cnd = false;

    if ( cnd )
        chanMap++;
  }

  short lPins[1024];
  short nPins = 0;

  if ( *chanMap == '\07' )
  {
    memset (lPins, 0, sizeof(lPins));

	nPins=((chanMap[1] & 0x7f) << 7) | (chanMap[2] & 0x7f);
	if (nPins>1023)
	{
	  Reset ();
	  return;
	}

	chanMap += 3;

	for ( int p = 0; p < nPins; p++ )
	{
		lPins[p] = ((chanMap[0] & 0x7f) << 7) | (chanMap[1] & 0x7f);
		chanMap += 2;
	}
  }
  else if ( (*chanMap != '\0') && ((isdigit(*chanMap)) || (*chanMap == '[')) )
  {
    // don't put illegal pins into the list
    memset (lPins, 0, sizeof(lPins));

    while (*chanMap)
    {
        if (*chanMap == '[') // Process sub-array
        {
            char * eSub, * rSub;

            for ( eSub = chanMap; *eSub && *eSub != ']'; eSub++ );

            if ( !(*eSub) )
            {
              Reset ();
              return;
            }

            rSub = (char *) malloc (eSub-chanMap);
            memcpy (rSub, chanMap+1, eSub-chanMap);
            rSub[eSub-chanMap] = '\0';

            VPinList subList = VPinList ( rSub );

            free ( rSub );

            if ( !subList )
            {
              Reset ();
              return;
            }

            chanMap = eSub+1;

            if ( VPinListIsSeparator (&chanMap) )
            {
                memcpy (&(lPins[nPins]), subList.pinList, sizeof (short) * subList.numPins);
                nPins += subList.numPins;
            }
            else
            {
               Reset ();
               return;
            }
        }
        else
        {
            short vPin = VPinListGetNumber (&chanMap);

            if ( vPin == -1 )
            {
               Reset ();
               return;
            }


            if ( VPinListIsSeparator (&chanMap) )
            {
                lPins[nPins++] = vPin;
            }
            else if (*chanMap == '.')
            {
                chanMap++;

                if (*chanMap == '.')
                    chanMap++;
                else
                {
                  Reset ();
                  return;
                }

                short ePin = VPinListGetNumber (&chanMap);

                if ( ePin == -1 )
                {
                  Reset ();
                  return;
                }

                for (short iPin = vPin; iPin != ePin; (vPin < ePin) ? iPin++ : iPin--)
                    lPins[nPins++] = iPin;
                
				lPins[nPins++] = ePin;

                if ( ! VPinListIsSeparator (&chanMap) )
                {
                  Reset ();
                  return;
                }
            }
            else
            {
                Reset ();
                return;
            }
        }
    }
  }
  else
  {
      const ChannelMap *chmap;
	  const ChannelMap* doneChanMaps[OEM_CAGES];
	  int doneChanMapCount = 0;
      const Pin *pin;

	  DsqList dsqList;
      // get current Pattern File
	  const PatternFile *curPatternFile = NULL;
	  const Pattern *pattern = NULL;
	  do {
		  curPatternFile = dsqList.pList()->CurPatternFile();
		  
		  if (!curPatternFile)
		  {
			  errorCode = DDP_ERROR_PATTERN_NOT_LOADED;
			  if (m_ErrorHandler) m_ErrorHandler ( errorCode, "ChanMapToPinList", chanMap );
			  
			  Reset ();
			  return;   // no show the caller that there is no channels in the list
		  }
		  
		  if ( !(*curPatternFile).GetParallelMode())
			  state |= VPHYSICAL;
		  
		  pattern = curPatternFile->GetPattern();
		  
		  if ( (chmap = pattern->FindChannelMap(chanMap)) == (const ChannelMap *)0 )
		  {
			  errorCode = DDP_ERROR_CHANNEL_MAP_NAME;
			  if (m_ErrorHandler) m_ErrorHandler ( errorCode, "ChanMapToPinList", chanMap );
			  
			  Reset ();
			  return;
		  }
		  
		  if (doneChanMapCount > 0) {
			// if the channel map was already added on previous iterations, ignore it
			BOOL found = FALSE;
			int ii = 0;
			while (!found && ii < doneChanMapCount) {
				found = ((*chmap) == (*doneChanMaps[ii]));
				ii++;
			}
			if (found)
				continue; // ddpList cycle
		  }

		  pin = chmap->FirstPin();
		  
		  while (pin != 0) 
		  {
			  lPins[nPins++] = (short) pin->Value();
			  pin = (const Pin *) pin->Next();
		  }
		  doneChanMaps[doneChanMapCount] = chmap;
		  doneChanMapCount++;
	  } while (++dsqList);
  }

    // Remove all invalid pins from the list.

  short lPinList[1024];
  short lnPins;

  lnPins = 0;

  if ( state & VCHANNEL )	// Don't change the magic numbers!
  {
	  memset ( &lPinList[101], 0, sizeof(short)*16 );

	  short chan, chanP;
	  if ( state & VPHYSICAL )
	  {
		  chanP = 1024;
		  for ( short i = 0; i < nPins; i++ )
		  {
			if ( (lPins[i] > MAX_DIG_PINS) || (lPins[i] < 1) )
				continue;
			if ( (lPins[i] < chanP) )
				chanP = lPins[i];
		  }

		  short slot = (chanP-1)/16;

		  for ( short j = 0; j < nPins; j++ )
		  {
		    if ( slot == (lPins[j]-1)/16 )
			{
				chan = (lPins[j]-1)%16+1;

				if ( !lPinList[100+chan] )
				{
					lPinList[lnPins++] = chan;
					lPinList[100+chan] = 1;
				}
			}
		  }
	  }
	  else
	  {
		short site;
		bool validPin;

		for ( short i = 0; i < nPins; i++ )
		{
			if ( (lPins[i] > MAX_DIG_PINS) || (lPins[i] < 1) )
			continue;

		// check if the pin is mapped 
			validPin = true;

			chanP = -1;

			for ( site = 0; site < *VPinMap::data.maxSites; site++) 
			{
			if ( !IS_SITE_ENABLED_FRIEND(site+1) ) continue;
	  
			if (!(VPinMap::data.pinMap[site][lPins[i]-1].slot && VPinMap::data.pinMap[site][lPins[i]-1].chan))
			{  
				validPin = false;
				break; //pin should be defined on the every active site
			}
			else
			{
				chan = VPinMap::data.pinMap[site][lPins[i]-1].chan;
				if ( chanP != -1 && (chanP != chan))
				{
				validPin = false;
				break; // pin should correspond to the same channel on the every active site
				}

				chanP = chan;
			}
			}

			if ( validPin )
			{
			if ( !lPinList[100+chan] )
			{
				lPinList[lnPins++] = lPins[i];
				lPinList[100+chan] = 1;
			}
			}
		}

	  }
//-	  for ( pin = 1; pin < MAX_DIG_PINS; pin += 16 )
//-	  {
//-		  VPinMap::GetDefaultPin(pin,&slot,&chan);
//-		  if ( (slot) && (chan) )
//-			  break;
//-	  }
//-
//-      for ( short i = 0; i < nPins; i++ )
//-	  {
//-		  ch = ((lPins[i]-1)%16)+1;
//-
//-          if ( !lPinList[100+ch] )
//-          {
//-              lPinList[lnPins++] = ch+pin-1;
//-              lPinList[100+ch] = 1;
//-          }
//-	  }

      MultiSite = false;
      PhysicalList = false;
  }
  else if ( state & VPHYSICAL )
  {
      short m_slot, m_chan;

      for ( short i = 0; i < nPins; i++ )
      {
        if ( (lPins[i] > MAX_DIG_PINS) || (lPins[i] < 1) )
          continue;

        pinMap.GetDefaultPin(lPins[i], &m_slot, &m_chan);

        if ( m_slot <= 0 || m_chan <= 0 )
            continue;

        lPinList[lnPins++] = lPins[i];
      }

      MultiSite = false;
      PhysicalList = true;
  }
  else
  {
      short site;
      bool validPin;

      for ( short i = 0; i < nPins; i++ )
      {
        if ( (lPins[i] > MAX_DIG_PINS) || (lPins[i] < 1) )
          continue;

      // check if the pin is mapped 
        validPin = true;

        for ( site = 0; site < *VPinMap::data.maxSites; site++) 
        {
          if ( !IS_SITE_ENABLED_FRIEND(site+1) ) continue;
  
          if (!(VPinMap::data.pinMap[site][lPins[i]-1].slot && VPinMap::data.pinMap[site][lPins[i]-1].chan))
          {  
            validPin = false;
            break; //pin should be defined on the every active site
          }
        }

        if ( validPin )
          lPinList[lnPins++] = lPins[i];
      }

      MultiSite = true;
      PhysicalList = false;
  }


  if ( lnPins == 0 )
  {
     Reset ();
     return;
  }

  pinList = new short[lnPins];
  memcpy (pinList, lPinList, sizeof (short) * lnPins);
  numPins = lnPins;

  fullPinList = new short[nPins];
  memcpy (fullPinList, lPins, sizeof (short) * nPins);
  allPins = nPins;

  Reset ();

}

VPinList::VPinList ( const VPinList &a )
{
  MultiSite = a.MultiSite;
  PhysicalList = a.PhysicalList;
  numPins = a.numPins;
  allPins = a.allPins;
  pinList = new short[numPins];
  fullPinList = new short[allPins];
  memcpy (pinList, a.pinList, sizeof (short) * numPins);
  memcpy (fullPinList, a.fullPinList, sizeof (short) * allPins);
  slot = a.slot;
  chan = a.chan;
  site = a.site;
  currentPin = a.currentPin;
  currentSite = a.currentSite;
}

const VPinList &VPinList::operator = ( const VPinList &a )
{
  //spr:161388 - Klocwork (CL.SELF-ASSIGN)
  if(this == reinterpret_cast<const VPinList*>(&reinterpret_cast<const char &>(a)))
  	return *this;
  MultiSite = a.MultiSite;
  PhysicalList = a.PhysicalList;
  numPins = a.numPins;
  allPins = a.allPins;
	if (pinList)
		delete [] pinList;
	if (fullPinList)
		delete [] fullPinList;
  pinList = new short[numPins];
  fullPinList = new short[allPins];
  memcpy (pinList, a.pinList, sizeof (short) * numPins);
  memcpy (fullPinList, a.fullPinList, sizeof (short) * allPins);
  slot = a.slot;
  chan = a.chan;
  site = a.site;
  currentPin = a.currentPin;
  currentSite = a.currentSite;

  return *this;
}

VPinList::VPinList ( const short unit )
{
  int cs = 0;
  short pinCard, pin;

  MultiSite = false;
  PhysicalList = true;
  numPins = VPinMap::SitesEnabled();
  pinList = new short[numPins];
  allPins = numPins;
  fullPinList = new short[allPins];

  for (int s = 1; s <= *VPinMap::data.maxSites; s++)
  {
    if ( !IS_SITE_ENABLED_FRIEND(s) ) continue;

    pinCard = VPinMap::data.unitMap[s-1][unit-1];

    if ( !pinCard )
    {
      numPins = 0;
      Reset();
      return;
    }

    VPinMap::GetDefaultPin ( &pin, pinCard, 1 );

    if ( !pin )
    {
      numPins = 0;
      Reset();
      return;
    }

    pinList[cs] = pin;
    cs++;
  }
  
  memcpy (fullPinList, pinList, sizeof (short) * numPins);

  Reset();
}

VPinList::~VPinList ()
{
  if (pinList && (pinList != NULL))
    delete [] pinList;

  if (fullPinList && (fullPinList != NULL))
    delete [] fullPinList;

  pinList = (short *)0;
  fullPinList = (short *)0;
}
   
   
const short VPinList::operator () ( void ) const
{
  return numPins;
}

DpcSys * VPinList::Dpc() const
{
  if ( PhysicalList )
  {
    short slot, chan;

    pinMap.GetDefaultPin(pinList[currentPin-1], &slot, &chan);
    return dpcInstance[slot];
  }
  else
  {
    if ( MultiSite )
      return dpcInstance[pinMap.slot (currentSite,pinList[currentPin-1])];
    else
      return dpcInstance[pinMap.slot (pinList[currentPin-1])];
  }
}

DsqSys * VPinList::Dsq() const
{
	return cage_list[GetCage()-1].dsq; 
}

int VPinList::GetCage() const
{
	return (slot/OEM_TESTHEAD_SLOTS) + 1;
}


const VPinList &VPinList::OneSite ( void )
{
  int i;

  if ( (!currentPin) || (!currentSite) )
    return *this;

  if ( !MultiSite )
    return * this;

  for ( i=1; i <= *VPinMap::data.maxSites; i++ )
    if ( IS_SITE_ENABLED_FRIEND(i) )
      if ( i != currentSite )
      {
        currentPin = 0;
        currentSite = 0;
      }
      else
      {
        MultiSite = false;
        currentSite = 1;
    break;
      }

  if ( i > *VPinMap::data.maxSites )
  {
    currentPin = 0;
    currentSite = 0;
  }

  slot = pinMap.slot (pinList[currentPin-1]);
  chan = pinMap.chan (pinList[currentPin-1]);
  site = currentSite;

  return *this;
}

const VPinList &VPinList::operator ++ ( void )
{
  if ( (!currentPin) || (!currentSite) )
    return *this;

  currentPin++;

  if (currentPin > numPins )
  {
    if ( MultiSite )
    {
      while ( (!IS_SITE_ENABLED_FRIEND(++currentSite)) && (currentSite <= *VPinMap::data.maxSites) );

      if ( currentSite > *VPinMap::data.maxSites )
      {
        currentPin = 0;
        currentSite = 0;
      }
      else
        currentPin = 1;
    }
  else
    {
      currentPin = 0;
      currentSite = 0;
    }
  }

  if ( (!currentPin) || (!currentSite) )
  {
    slot = 0;
    chan = 0;
    site = 0;
    return *this;
  }

  if ( PhysicalList )
  {
    pinMap.GetDefaultPin (pinList[currentPin-1], &slot, &chan);
  }
  else if ( MultiSite )
  {
    slot = pinMap.slot (currentSite,pinList[currentPin-1]);
    chan = pinMap.chan (currentSite,pinList[currentPin-1]);
  }
  else
  {
    slot = pinMap.slot (pinList[currentPin-1]);
    chan = pinMap.chan (pinList[currentPin-1]);
  }

  site = currentSite;

  return *this;
}

const VPinList &VPinList::operator ++ ( int )
{
  ++(*this);
  return *this;
}


const short VPinList::operator & ( void ) const
{
  if ( (!currentPin) || (!currentSite) )
    return -1;

  return pinList[currentPin-1];
}

const short VPinList::GetPos ( void ) const
{
  if ( (!currentPin) || (!currentSite) )
    return -1;

  return (currentPin - 1); 
}

const VPinList &VPinList::operator -- ( void )
{
  if ( (!currentPin) || (!currentSite) )
    return *this;

  currentPin--;

  if (currentPin < 1 )
  {
    if ( MultiSite )
    {
      while ( (!IS_SITE_ENABLED_FRIEND(--currentSite)) && (currentSite) );

      if ( !currentSite )
      {
        currentPin = 0;
        currentSite = 0;
      }
      else
        currentPin = numPins;
    }
  else
    {
      currentPin = 0;
      currentSite = 0;
    }
  }

  if ( (!currentPin) || (!currentSite) )
  {
    slot = 0;
    chan = 0;
    site = 0;
    return *this;
  }

  if ( PhysicalList )
  {
    pinMap.GetDefaultPin (pinList[currentPin-1], &slot, &chan);
  }
  else if ( MultiSite )
  {
    slot = pinMap.slot (currentSite,pinList[currentPin-1]);
    chan = pinMap.chan (currentSite,pinList[currentPin-1]);
  }
  else
  {
    slot = pinMap.slot (pinList[currentPin-1]);
    chan = pinMap.chan (pinList[currentPin-1]);
  }

  site = currentSite;

  return *this;
}

const VPinList &VPinList::operator -- ( int )
{
  --(*this);
  return *this;
}

const VPinList &VPinList::EndList ( void )
{
  if ( (!currentPin) || (!currentSite) )
    return *this;

  currentPin = numPins;

  if ( MultiSite )
  {
    currentSite = *VPinMap::data.maxSites;

    while ( (!IS_SITE_ENABLED_FRIEND(currentSite)) && (currentSite) ) { currentSite--; }

  

    if ( !currentSite )
    {
      currentPin = 0;
      currentSite = 0;
    }
  }
  else
    currentSite = 1;

  if ( (!currentPin) || (!currentSite) )
  {
    slot = 0;
    chan = 0;
    site = 0;
    return *this;
  }

  if ( PhysicalList )
  {
    pinMap.GetDefaultPin (pinList[currentPin-1], &slot, &chan);
  }
  else if ( MultiSite )
  {
    slot = pinMap.slot (currentSite,pinList[currentPin-1]);
    chan = pinMap.chan (currentSite,pinList[currentPin-1]);
  }
  else
  {
    slot = pinMap.slot (pinList[currentPin-1]);
    chan = pinMap.chan (pinList[currentPin-1]);
  }

  site = currentSite;

  return *this;
}

VPinList::operator bool ( void ) const
{
  if ( (!currentPin) || (!currentSite) )
    return false;
  else
    return true;
}

const unsigned int VPinList::Size ( void ) const
{
  if (MultiSite)
    return ( numPins * VPinMap::SitesEnabled() );
  else
    return ( numPins );
}

void VPinList::Reset ( void )
{
  if ( numPins < 1 )
  {
    currentPin = 0;
    currentSite = 0;
    slot = 0;
    chan = 0;
    site = 0;
    return;
  }

  currentPin = 1;

  currentSite = 0;
  
  if ( MultiSite )
  {
     while ( (!IS_SITE_ENABLED_FRIEND(++currentSite)) && (currentSite <= *VPinMap::data.maxSites) );

     if ( currentSite > *VPinMap::data.maxSites )
     {
       currentSite = 0;
       currentPin = 0;
     }
  }
  else
    currentSite = 1;

  if ( (!currentPin) || (!currentSite) )
  {
    slot = 0;
    chan = 0;
    site = 0;
    return;
  }

  if ( PhysicalList )
  {
    pinMap.GetDefaultPin (pinList[currentPin-1], &slot, &chan);
  }
  else if ( MultiSite )
  {
    slot = pinMap.slot (currentSite,pinList[currentPin-1]);
    chan = pinMap.chan (currentSite,pinList[currentPin-1]);
  }
  else
  {
    slot = pinMap.slot (pinList[currentPin-1]);
    chan = pinMap.chan (pinList[currentPin-1]);
  }

  site = currentSite;

  return;
}



//**************************************************************************
//***
//***   VPinMap class functions
//***
//**************************************************************************

PinMapData VPinMap::data;
bool VPinMap::InitStatus = false;
bool VPinMap::InMapping = false;

void VPinMap::SetSharedMemoryPtr( void * ptr )
{
	data.SetSharedMemoryPtr(ptr);
}

void VPinMap::InitSharedMemory()
{	
	data.CopyDataToSharedMemory();
}

//**************************************************************************
//
// FUNCTION:    VPinMap::DefaultMap()
//
// PARAMETERS:  None
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:     Setup default pin map.
//              
//
//**************************************************************************

VPinMap::VPinMap ()
{
  data.LastError = DDP_SUCCESS;

// Default mapping should be done after Ddp driver initialization,
// because it references DpcSys and DsqSys pointers.
// Executables connecting to tester should do default mapping only
// when using local memory for mapping.

//  if (!InitStatus)
//    MapDefault();
}

void VPinMap::InitDefaultMappingCx    ( void )
{
	int i, p, ipin;
	unsigned short num, slot, min, max;

	for (i = 1; i < OEM_TOTAL_SLOTS; i++)
	{
		if (i < ACTUAL_TESTHEAD_SLOTS) {
			num = CxDefaultPinMap[i].num;
			slot = CxDefaultPinMap[i].slot;
			min = CxDefaultPinMap[i].min;
			max = CxDefaultPinMap[i].max;
		}
		else {
			num = 0;
			slot = i;
			min = 0;
			max = 0;
		}
		
		if ( ( num == 0) || (slot == 0) || (min == 0) || (max == 0) )
			continue;
		
		if ( dpcInstance[slot] != NULL )
		{
			data.DefaultUnitMap[num-1] = slot;
			
			p = 1;
			for ( ipin = min; ipin<=max; ipin++ )
			{
				data.pinMapDefault[ipin-1].slot = slot;
				data.pinMapDefault[ipin-1].chan = p;
				data.pinMapDefault[ipin-1].shared = FALSE;
				p++;
			}
		}
	}
}

void VPinMap::InitDefaultMappingMX20C    ( void )
{
	int i, p, ipin;
	unsigned short num, slot, min, max;

	for (i = 1; i < OEM_TOTAL_SLOTS; i++)
	{
		if (i < ACTUAL_TESTHEAD_SLOTS) {
			num = MX20CDefaultPinMap[i].num;
			slot = MX20CDefaultPinMap[i].slot;
			min = MX20CDefaultPinMap[i].min;
			max = MX20CDefaultPinMap[i].max;
		}
		else {
			num = 0;
			slot = i;
			min = 0;
			max = 0;
		}
		
		if ( ( num == 0) || (slot == 0) || (min == 0) || (max == 0) )
			continue;
		
		if ( dpcInstance[slot] != NULL )
		{
			data.DefaultUnitMap[num-1] = slot;
			
			p = 1;
			for ( ipin = min; ipin<=max; ipin++ )
			{
				data.pinMapDefault[ipin-1].slot = slot;
				data.pinMapDefault[ipin-1].chan = p;
				data.pinMapDefault[ipin-1].shared = FALSE;
				p++;
			}
		}
	}
}

void VPinMap::InitDefaultMappingDMX    ( void )
{
	int i, p, ipin;
	unsigned short num, slot, min, max;

	for (i = 1; i < OEM_TOTAL_SLOTS; i++)
	{
		if (i < ACTUAL_TESTHEAD_SLOTS) {
			num = DMXDefaultPinMap[i].num;
			slot = DMXDefaultPinMap[i].slot;
			min = DMXDefaultPinMap[i].min;
			max = DMXDefaultPinMap[i].max;
		}
		else {
			num = 0;
			slot = i;
			min = 0;
			max = 0;
		}
		
		if ( ( num == 0) || (slot == 0) || (min == 0) || (max == 0) )
			continue;
		
		if ( dpcInstance[slot] != NULL )
		{
			data.DefaultUnitMap[num-1] = slot;
			
			p = 1;
			for ( ipin = min; ipin<=max; ipin++ )
			{
				data.pinMapDefault[ipin-1].slot = slot;
				data.pinMapDefault[ipin-1].chan = p;
				data.pinMapDefault[ipin-1].shared = FALSE;
				p++;
			}
		}
	}
}

void VPinMap::InitDefaultMappingAMX ( void )
{
	int i, p, ipin;
	unsigned short num, slot, min, max;

	for (i = 1; i < OEM_TESTHEAD_SLOTS; i++) {
   	    num = AMXDefaultPinMap[i].num;
	    slot = AMXDefaultPinMap[i].slot;
	    min = AMXDefaultPinMap[i].min;
	    max = AMXDefaultPinMap[i].max;
	    
	    if ( ( num == 0) || (slot == 0) || (min == 0) || (max == 0) )
		continue;
			
	    if ( dpcInstance[slot] != NULL ) {
		data.DefaultUnitMap[num-1] = slot;
				
		p = 1;
		for ( ipin = min; ipin<=max; ipin++ ) {
		    data.pinMapDefault[ipin-1].slot = slot;
		    data.pinMapDefault[ipin-1].chan = p;
			data.pinMapDefault[ipin-1].shared = FALSE;
		    p++;
		}
	    }
	}
}

void VPinMap::InitDefaultMappingCobra ( void )
{
	int i, cage, p, ipin;
	unsigned short num, slot, min, max;

	for (cage = 0; cage < OEM_CAGES; cage++) {
		for (i = 1; i < OEM_TESTHEAD_SLOTS; i++)
		{
			num = CobraDefaultPinMap[i].num + cage * MAX_DPC_PER_CAGE;
			slot = CobraDefaultPinMap[i].slot + cage * OEM_TESTHEAD_SLOTS;
			min = CobraDefaultPinMap[i].min + cage * MAX_DPC_PER_CAGE * MAX_CHANNELS_PER_BRD;
			max = CobraDefaultPinMap[i].max + cage * MAX_DPC_PER_CAGE * MAX_CHANNELS_PER_BRD;
			
			if ( ( num == 0) || (slot == 0) || (min == 0) || (max == 0) )
				continue;
			
			if ( dpcInstance[slot] != NULL )
			{
				data.DefaultUnitMap[num-1] = slot;
				
				p = 1;
				for ( ipin = min; ipin<=max; ipin++ )
				{
					data.pinMapDefault[ipin-1].slot = slot;
					data.pinMapDefault[ipin-1].chan = p;
					data.pinMapDefault[ipin-1].shared = FALSE;
					p++;
				}
			}
		}
	}
}

void VPinMap::MapDefaultHVDP(SYS_TYPE sysType) 
{
	StiHvdpBoard* testHeadBoard = NULL;
	short slot, hvdp_slot, dsq_slot;
	
	BOOL HVDPMapped[OEM_TESTHEAD_SLOTS];
	memset(HVDPMapped, 0, sizeof(BOOL) * OEM_TESTHEAD_SLOTS);
	
	dsq_slot = StiInstrumentConfig::GetSysDsqSlot(sysType);
	for (int i = 1; i < MAX_DIG_PINS; i++) {
		slot = data.pinMap[0][i].slot;

		if (!slot)
			continue;
		
		if ( dpcInstance[slot] != NULL ) {
			// If HVDP
			if (slot % OEM_TESTHEAD_SLOTS < dsq_slot)
				hvdp_slot = slot - 1;
			else
				hvdp_slot = slot + 1;
			testHeadBoard = (StiHvdpBoard*) GetTestHeadBoard (hvdp_slot, TH_SLOT_HVDP);
			if (testHeadBoard) {
				data.HVDPMap[slot] = hvdp_slot;
				ShadowDPCSlot (hvdp_slot, slot);
			}
		}
	}	
}
/*
void VPinMap::MapDefaultHVDPDMX() 
{
	StiHvdpBoard* testHeadBoard = NULL;
	short slot, hvdp_slot;
	BOOL HVDPMapped[OEM_TESTHEAD_SLOTS];
	memset(HVDPMapped, 0, sizeof(BOOL) * OEM_TESTHEAD_SLOTS);

	for (int i = 1; i < MAX_DIG_PINS; i++) {
		slot = data.pinMap[0][i].slot;

		if (!slot)
			continue;
		
		if ( dpcInstance[slot] != NULL ) {
			// If HVDP
			if (slot < 11)
				hvdp_slot = slot - 1;
			else
				hvdp_slot = slot + 1;
			testHeadBoard = (StiHvdpBoard*) GetTestHeadBoard (hvdp_slot, TH_SLOT_HVDP);
			if (testHeadBoard) {
				data.HVDPMap[slot] = hvdp_slot;
				ShadowDPCSlot (hvdp_slot, slot);
			}
		}
	}	
}

void VPinMap::MapDefaultHVDPAMX() 
{
	StiHvdpBoard* testHeadBoard = NULL;
	short slot, hvdp_slot;
	BOOL HVDPMapped[OEM_TESTHEAD_SLOTS];
	memset(HVDPMapped, 0, sizeof(BOOL) * OEM_TESTHEAD_SLOTS);

	for (int i = 1; i < MAX_DIG_PINS; i++) {
		slot = data.pinMap[0][i].slot;

		if (!slot)
			continue;
		
		if ( dpcInstance[slot] != NULL ) {
			// If HVDP
			if (slot < 11)
				hvdp_slot = slot - 1;
			else
				hvdp_slot = slot + 1;
			testHeadBoard = (StiHvdpBoard*) GetTestHeadBoard (hvdp_slot, TH_SLOT_HVDP);
			if (testHeadBoard) {
				data.HVDPMap[slot] = hvdp_slot;
				ShadowDPCSlot (hvdp_slot, slot);
			}
		}
	}	
}


void VPinMap::MapDefaultHVDPCobra()
{
	// TO DO: default HVDP mapping for Cobra
}
*/
void VPinMap::MapDefault ( void )
{
	if (InMapping)
		return;
	
	data.LastError = DDP_SUCCESS;
	InMapping = true;
	InitStatus = false;
	
	data.ClearPinMap();
	data.ClearUnitMap();
	data.ClearHVDPMap();
	*data.ActiveSites = 0;
	*data.currentSite = 0;
	*data.maxSites = 1;
	*data.maxMappedSite = 1;
	
	memcpy(data.pinMap[0], data.pinMapDefault, sizeof(DUTPin) * MAX_DIG_PINS);
	memcpy(data.unitMap[0], data.DefaultUnitMap, sizeof(short) * OEM_TOTAL_SLOTS);
	
	//  Now have to take care of HVDP default mapping
	SYS_TYPE sys_type = StiIDriver::GetSysType();
	MapDefaultHVDP(sys_type);
	/*
	switch (sys_type) {
	case SYS_DMX:
		MapDefaultHVDPDMX();
		break;
	case SYS_AMX:
		MapDefaultHVDPAMX();
		break;
	case SYS_COBRA:		
		MapDefaultHVDPCobra();
		break;
	default:
		MapDefaultHVDPCx();
		break;
	}
	*/
	EnableSite (1);
	SetCurrentSite (0);
	
	InMapping = false;
	InitStatus = true;
}

void VPinMap::InitDefaultMapping ( void )
{
	data.LastError = DDP_SUCCESS;

	data.ClearPinMapDefault();
	data.ClearDefaultUnitMap();
	
	SYS_TYPE sys_type = StiIDriver::GetSysType();
	switch (sys_type) {
	case SYS_DMX:
		InitDefaultMappingDMX();
		break;
	case SYS_AMX:
		InitDefaultMappingAMX();
		break;
    case SYS_MX:
    case SYS_COBRA:
		InitDefaultMappingCobra();
		break;
    case SYS_MX20C:
		InitDefaultMappingMX20C();
		break;
	default:
		InitDefaultMappingCx();
		break;
	}
	
	InitStatus = true;
}


void VPinMap::GetDefaultPin ( const short pinNum, short * slotNum, short * chanNum )
{
  if (!InitStatus)
    InitDefaultMapping();

  data.LastError = DDP_SUCCESS;

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return;
  }

  *slotNum = data.pinMapDefault[pinNum-1].slot;
  *chanNum = data.pinMapDefault[pinNum-1].chan;

  return;
}

void VPinMap::GetDefaultPin ( short * pinNum, const short slotNum, const short chanNum )
{
  if (!InitStatus)
    InitDefaultMapping();

  data.LastError = DDP_SUCCESS;

  *pinNum = 0;

  if ( (chanNum > MAX_CHANNELS_PER_BRD) || (chanNum < 1) )
  {
    data.LastError = DDP_ERROR_CHANNEL_NUMBER;
    return;
  }

  if ( (slotNum > OEM_TOTAL_SLOTS) || (slotNum < 1) ) 
  {
    data.LastError = DDP_ERROR_SLOT_NUMBER;
    return;
  }

  for (int i=0; i < MAX_DIG_PINS; i++)
	if ( data.pinMapDefault[i].slot == slotNum && data.pinMapDefault[i].chan == chanNum )
	{
	   *pinNum = i+1;
	   return;
	}

  return;
}

void VPinMap::GetDefaultUnit ( short * unitNum, const short slotNum )
{
  if (!InitStatus)
    InitDefaultMapping();

  data.LastError = DDP_SUCCESS;

  if ( (slotNum > OEM_TOTAL_SLOTS) || (slotNum < 1) )
  {
    data.LastError = DDP_ERROR_SLOT_NUMBER;
    return;
  }

  *unitNum = 0;

  for ( int i = 0; i < OEM_TESTHEAD_SLOTS; i++ )
	if ( data.DefaultUnitMap[i] == slotNum )
	{
	   *unitNum = i+1;
	   return;
	}

  data.LastError = DDP_ERROR_UNIT_NUMBER;
  return;
}

void VPinMap::UnMap( const bool reMap )
{
  data.LastError = DDP_SUCCESS;
//  memsete (data.pinMap,  0, sizeof (DUTPin) * MAX_SITES * MAX_DIG_PINS);
//  memsete (data.unitMap, 0, sizeof (short) * MAX_SITES * OEM_TESTHEAD_SLOTS);
  data.ClearPinMap();
  data.ClearUnitMap();
  *data.currentSite = 0;
  *data.maxMappedSite = 0;
  *data.maxSites = 0;
  
  if ( reMap )
  {
//	memsete (data.HVDPMap, 0, sizeof (short) * OEM_TESTHEAD_SLOTS);
	data.ClearHVDPMap();
    InitStatus = false;
    *data.ActiveSites = 0;
  }
  else
  {
    InitStatus = true;
    *data.ActiveSites = 0x01;
  }

  InMapping = false;
}


//**************************************************************************
//
// FUNCTION:    VPinMap::EnableSite
//
// PARAMETERS:  
//              
// RETURN VALUE: none
//
// PURPOSE:     
//              
//**************************************************************************
void VPinMap::EnableSite( const short siteNum )
{
  data.LastError = DDP_SUCCESS;

//  if (!InitStatus)
//    MapDefault();

  if ( (siteNum > MAX_SITES) || (siteNum < 1 ) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return;
  }
  else
    *data.ActiveSites |= 1 << (siteNum-1);

  if ( siteNum > *data.maxSites )
    *data.maxSites = siteNum;

  return;
}

//**************************************************************************
//
// FUNCTION:    VPinMap::DisableSite
//
// PARAMETERS:  
//              
//
// RETURN VALUE:
//      DDP_SUCCESS     no errors detected
//      DDP_ERROR       arguments error
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
void VPinMap::DisableSite ( short numSite )
{
  data.LastError = DDP_SUCCESS;

  if ( (numSite > MAX_SITES) || (numSite < 1 ) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return;
  }
  else
    *data.ActiveSites &= ~(1 << (numSite-1));

/* let it be 
  if (!(*data.ActiveSites))         // No disabling of the last site
    EnableSite (numSite);
*/

  if ( CurrentSite() == numSite )   // CurrentSite cannot be disabled
    SetCurrentSite(0);

  if ( *data.maxSites == numSite )
    for ( int i = *data.maxSites-1; i; i-- )
      if ( IS_SITE_ENABLED( i ) ) {
        *data.maxSites = i;                 // Set it to the highest active site
		break;
      }

  return;
}

const short VPinMap::SitesEnabled ( void )
{
  short sites = 0;
  int i;

//  if (!InitStatus)
//    MapDefault();

  for ( i = 1; i <= *data.maxSites; i++ )
    if ( IS_SITE_ENABLED( i ) )
      sites++;

  return sites;
}

const short VPinMap::NumberOfSites ( void )
{
//  if (!InitStatus)
//    MapDefault();

  return *data.maxMappedSite;
}

const short VPinMap::MaxSite ( void )
{
//  if (!InitStatus)
//    MapDefault();

  return *data.maxSites;
}

const short VPinMap::CurrentSite ( void )
{
  int i;
  data.LastError = DDP_SUCCESS;

//  if (!InitStatus)
//    MapDefault();

  if ( *data.currentSite )
    return *data.currentSite;

  for ( i = 1; i <= *data.maxSites; i++ )
    if ( IS_SITE_ENABLED( i ) )
      return i;

  return -1;
}

void VPinMap::SetCurrentSite ( const short numSite )
{
  data.LastError = DDP_SUCCESS;

//  if (!InitStatus)
//    MapDefault();

  if ( (numSite > MAX_SITES) || (numSite < 0 ) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return;
  }

  if ( !numSite )
    *data.currentSite = 0;
  else if ( !IS_SITE_ENABLED( numSite ) )
  {
    data.LastError = DDP_ERROR_SITE_CONFLICT;
    return;
  }
  else 
    *data.currentSite = numSite;

  return;
}

const bool VPinMap::IsSiteEnabled ( const short numSite )
{
  data.LastError = DDP_SUCCESS;

//  if (!InitStatus)
//    MapDefault();

  if ( (numSite > MAX_SITES) || (numSite < 0 ) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return false;
  }

  return ( (*data.ActiveSites & (1 << (numSite-1))) ? true : false );
}


//**************************************************************************
//
// FUNCTION:    VPinMap::MapPinCard
//
// PARAMETERS:  
//      site        1-based site number
//      unitNum     1-based unit number
//      slotNum     1-based slot number
//              
//
// RETURN VALUE:    none
//
// PURPOSE:     
//      Map pin card to unit number.            
//
//**************************************************************************
void VPinMap::MapPinCard ( const short unitNum, const short slotNum )
{
  MapPinCard ( 1, unitNum, slotNum );
  EnableSite(1); // GAA: to provide default for older single-site applications
  return;
}

void VPinMap::MapPinCard ( const short siteNum, const short unitNum, const short slotNum )
{
  data.LastError = DDP_SUCCESS;
  int i, j;

//  if (!InitStatus)
//    MapDefault();

  if ( (siteNum > MAX_SITES) || (siteNum < 1) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return;
  }

  if ( (unitNum > OEM_TESTHEAD_SLOTS) || (unitNum < 1) )
  {
    data.LastError = DDP_ERROR_UNIT_NUMBER;
    return;
  }

  if ( (slotNum > OEM_TOTAL_SLOTS) || (slotNum < 1) )
  {
    data.LastError = DDP_ERROR_SLOT_NUMBER;
    return;
  }

  // Verifying that this card is not already mapped
  for ( i = 0; i < OEM_TOTAL_SLOTS; i++ )
    for ( j = 0; j < MAX_SITES; j++ )
      if ( data.unitMap [j][i] == slotNum )
        if ( ! ( ( siteNum == j+1 ) && ( unitNum == i+1 ) ) ) // Remapping to the same place is ok
        {
          data.LastError = DDP_ERROR_ALREADY_MAPPED;   // Do not allow to map single physical resource to multiple virtual
          return;
        }
// MA 2005-05-05 SPR 98561
// The following check were removed in order to allow pins from the same pin card
// to be shared among multiple sites
//
#if 0    // MA
  // Verifying that no channels from this card are mapped to the different site
  for ( i = 0; i < MAX_SITES; i++ ) {
    if ( i == (siteNum - 1) )   // Don't check the same site as we don't care
      continue;
    for ( j = 0; j < MAX_DIG_PINS; j++ )
      if (data.pinMap[i][j].slot == slotNum) {
		  if (data.pinMap[i][j].shared == FALSE) { //if pin is SHARED it can belong to the different sites
			data.LastError = DDP_ERROR_SITE_CONFLICT;
			return;
		  }
      }
  }
#endif

  data.unitMap[siteNum-1][unitNum-1] = slotNum;

  if ( siteNum > *data.maxMappedSite )
    *data.maxMappedSite = siteNum;

  return;
}


//**************************************************************************
//
// FUNCTION:    VPinMap::MapPin
//
// PARAMETERS:  
//      site        1-based site number
//      pinNum      1-based pin number
//      slotNum     1-based slot number
//      chanNum     1-based pin card channel number              
//
//
// RETURN VALUE:    none
//
// PURPOSE:     
//              
//
//**************************************************************************

void VPinMap::MapPin ( const short pinNum, const short slotNum, const short chanNum, BOOL shared )
{
  MapPin ( 1, pinNum, slotNum, chanNum );
  return;
}

void VPinMap::MapPin ( const short siteNum, const short pinNum, const short slotNum, const short chanNum, BOOL shared)
{
	data.LastError = DDP_SUCCESS;
	int i, j;

	if ( (siteNum > MAX_SITES) || (siteNum < 1) )
	{
		data.LastError = DDP_ERROR_SITE_NUMBER;
		return;
	}

	if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
	{
		data.LastError = DDP_ERROR_PIN_NUMBER;
		return;
	}

	if ( (slotNum > OEM_TOTAL_SLOTS) || (slotNum < 1) ) 
	{
		data.LastError = DDP_ERROR_SLOT_NUMBER;
		return;
	}


	if ( !dpcInstance[slotNum] )
	{
		data.LastError = DDP_ERROR_BOARD_NOT_FOUND;
		return;
	}

	if ( (chanNum > MAX_CHANNELS_PER_BRD) || (chanNum < 1) )
	{
		data.LastError = DDP_ERROR_CHANNEL_NUMBER;
		return;
	}

	// Verifying that this physical pin is not already mapped 
	// and that other channels from this card as well as the card itself are not mapped to other site


	for ( i = 0; i < MAX_SITES; i++ )
	{
		if ( i != ( siteNum - 1 ) )         // if we are not on the same site
		{
// MA 2005-05-05 SPR 98561
// The following check were removed in order to allow pins from the same pin card
// to be shared among multiple sites
//
#if 0 // MA
			for ( j = 0; j < OEM_TESTHEAD_SLOTS; j++ )
				if ( data.unitMap[i][j] == slotNum )
				{
					data.LastError = DDP_ERROR_SITE_CONFLICT;
					return;                       // Card is mapped to the different site
				}

#endif // MA
				// However we do need to check if this particular channel is mapped.
				if (shared == FALSE) {
					for ( j = 0; j < MAX_DIG_PINS; j++ )
						if ( ( data.pinMap[i][j].slot == slotNum ) && ( data.pinMap[i][j].chan == chanNum ) )
						{
							data.LastError = DDP_ERROR_ALREADY_MAPPED;
							return;                     // this card and channel combination is already mapped
						}
				}
		}
		else                                // We are on the same site
		{
			for ( j = 0; j < MAX_DIG_PINS; j++ )
				if ( ( data.pinMap[i][j].slot == slotNum ) && ( data.pinMap[i][j].chan == chanNum ) )
					if ( j != (pinNum-1) )   // Remapping to the same place is ok
					{
						data.LastError = DDP_ERROR_ALREADY_MAPPED;
						return;                     // this card and channel combination is already mapped on this site
					}
		}
	}

	data.pinMap[siteNum-1][pinNum-1].slot = slotNum;
	data.pinMap[siteNum-1][pinNum-1].chan = chanNum;
	data.pinMap[siteNum-1][pinNum-1].shared = shared;

	if ( siteNum > *data.maxMappedSite )
		*data.maxMappedSite = siteNum;

	EnableSite(siteNum); // GAA: set all sites enabled in for Cadence onLoad flow
	return;
}


const short VPinMap::Pin ( short * siteNum, const short slotNum, const short chanNum, BOOL shared)
{
  data.LastError = DDP_SUCCESS;
  short p, s;

  *siteNum = 0;

//  if (!InitStatus)
//    MapDefault();

  if ( (slotNum > OEM_TOTAL_SLOTS) || (slotNum < 1) ) 
  {
    data.LastError = DDP_ERROR_SLOT_NUMBER;
    return 0;
  }
    
  if ( (chanNum > MAX_CHANNELS_PER_BRD) || (chanNum < 1) )
  {
    data.LastError = DDP_ERROR_CHANNEL_NUMBER;
    return 0;
  }

  for ( s = 0; s < MAX_SITES; s++ )
    for ( p = 0; p < MAX_DIG_PINS; p++)
      if ( ( data.pinMap[s][p].slot == slotNum ) && ( data.pinMap[s][p].chan == chanNum ) )
      {
        *siteNum = s+1;
        return (p+1);     // 1-based pin
      }

//  LastError = DDP_ERROR_PIN_NUMBER;
  return 0;
}


const short VPinMap::Unit ( short * siteNum, const short slotNum )
{
  data.LastError = DDP_SUCCESS;
  short p, s;

  *siteNum = 0;

//  if (!InitStatus)
//    MapDefault();

  if ( (slotNum > OEM_TOTAL_SLOTS) || (slotNum < 1) ) 
  {
    data.LastError = DDP_ERROR_SLOT_NUMBER;
    return 0;
  }

  for ( s = 0; s < MAX_SITES; s++)
    for ( p = 0; p < OEM_TESTHEAD_SLOTS; p++)
      if ( data.unitMap[s][p] == slotNum )
      {
        *siteNum = s+1;
        return (p+1);     // 1-based unit
      }
  
//  LastError = DDP_ERROR_UNIT_NUMBER;
  return 0;
}

const bool VPinMap::operator () ( const short siteNum, const short pinNum ) const
{
  data.LastError = DDP_SUCCESS;
//  if (!InitStatus)
//    MapDefault();

  if ( (siteNum > MAX_SITES) || (siteNum < 1) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return false;
  }

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return false;
  }

  return ( data.pinMap[siteNum-1][pinNum-1].slot && data.pinMap[siteNum-1][pinNum-1].chan );
}

const bool VPinMap::operator () ( const short pinNum ) const
{
  data.LastError = DDP_SUCCESS;
//  if (!InitStatus)
//    MapDefault();

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return false;
  }

  return ( data.pinMap[0][pinNum-1].slot && data.pinMap[0][pinNum-1].chan );
}


const short VPinMap::slot ( const short siteNum, const short pinNum )
{
  data.LastError = DDP_SUCCESS;
//  if (!InitStatus)
//    MapDefault();

  if ( (siteNum > MAX_SITES) || (siteNum < 1) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return 0;
  }

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return 0;
  }

  return ( data.pinMap[siteNum-1][pinNum-1].slot );
}

const short VPinMap::slot ( const short pinNum )
{
  return slot ( 1, pinNum );
}

const short VPinMap::chan ( const short siteNum, const short pinNum )
{
  data.LastError = DDP_SUCCESS;

  if ( (siteNum > MAX_SITES) || (siteNum < 1) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return 0;
  }

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return 0;
  }

  return ( data.pinMap[siteNum-1][pinNum-1].chan );
}

const short VPinMap::chan ( const short pinNum )
{
  return chan ( 1, pinNum );
}

const BOOL VPinMap::shared ( const short siteNum, const short pinNum )
{
  data.LastError = DDP_SUCCESS;

  if ( (siteNum > MAX_SITES) || (siteNum < 1) ) {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return FALSE;
  }

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) ) {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return FALSE;
  }

  return ( data.pinMap[siteNum-1][pinNum-1].shared );
}


void  VPinMap::MapHVDP ( const short numDPC, const short numHVDP )
{
  data.LastError = DDP_SUCCESS;
  StiHvdpBoard* testHeadBoard = NULL;

  if ( (numDPC > OEM_TOTAL_SLOTS) || (numDPC < 1) )
  {
    data.LastError = DDP_ERROR_SLOT_NUMBER;
    return;
  }

  if ( (numHVDP > OEM_TOTAL_SLOTS) || (numHVDP < 1) )
  {
    data.LastError = DDP_ERROR_UNIT_NUMBER;
    return;
  }

  testHeadBoard = (StiHvdpBoard*) GetTestHeadBoard (numHVDP, TH_SLOT_HVDP);
  
  if (testHeadBoard) {
    data.HVDPMap[numDPC] = numHVDP;
	ShadowDPCSlot (numHVDP, numDPC);
  }
  else
    data.LastError = DDP_ERROR_BOARD_NOT_FOUND;

  return;
}


void VPinMap::ConnectHVDP ( const short siteNum, const short pinNum )
{
  data.LastError = DDP_SUCCESS;
//  if (!InitStatus)
//    MapDefault();

  if ( (siteNum > MAX_SITES) || (siteNum < 1) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return;
  }

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return;
  }

  if ( ( data.pinMap[siteNum-1][pinNum-1].slot == 0 ) || ( data.pinMap[siteNum-1][pinNum-1].chan == 0 ) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return;
  }

  if ( !data.pinMap[siteNum-1][pinNum-1].HVDP )
  {
	data.pinMap[siteNum-1][pinNum-1].HVDP = true;
	dpcInstance[data.pinMap[siteNum-1][pinNum-1].slot]->Dpin(data.pinMap[siteNum-1][pinNum-1].chan-1)->SetHVDPStatus(TRUE);
  }
  
  return;
}

void VPinMap::ConnectHVDP ( const short pin )
{
    for ( int i = 1; i <= *data.maxSites; i++ )
        if ( IS_SITE_ENABLED(i) )
            ConnectHVDP ( i, pin );

    return;
}

void VPinMap::DisconnectHVDP ( const short siteNum, const short pinNum )
{
  data.LastError = DDP_SUCCESS;
//  if (!InitStatus)
//    MapDefault();

  if ( (siteNum > MAX_SITES) || (siteNum < 1) )
  {
    data.LastError = DDP_ERROR_SITE_NUMBER;
    return;
  }

  if ( (pinNum > MAX_DIG_PINS) || (pinNum < 1) )
  {
    data.LastError = DDP_ERROR_PIN_NUMBER;
    return;
  }

  if ( data.pinMap[siteNum-1][pinNum-1].HVDP )
  {
	data.pinMap[siteNum-1][pinNum-1].HVDP = false;
	dpcInstance[data.pinMap[siteNum-1][pinNum-1].slot]->Dpin(data.pinMap[siteNum-1][pinNum-1].chan-1)->SetHVDPStatus(FALSE);
  }

  return;
}

void VPinMap::DisconnectHVDP ( const short pin )
{
    for ( int i = 1; i <= *data.maxSites; i++ )
        if ( IS_SITE_ENABLED(i) )
            DisconnectHVDP ( i, pin );

    return;
}


unsigned int VPinMap::GetLastError ()
{
  unsigned int error = data.LastError;
  data.LastError = DDP_SUCCESS;
  return error;
}

