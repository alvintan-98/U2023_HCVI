/***********************************************************************/
/***                 TI Standard Program Template                    ***/
/***                                                                 ***/
/***                 File Name: TIKeyHandlerGetKey.cpp               ***/
/***                 Description: TIKeyHandlerGetKey source file     ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#define TWAC_CR                       0x0A
#define TWAC_ACK                      0x06
#define TWAC_NAK                      0x15
#define TWAC_SP                       0x20

// IMPORT LIBRARIES ************************************************************

#include <Unison.h>
#include "std_globs.hxx"
#include "TIKeyHandlerGetKey.h"

//------------------------------------------------------------------------------

const int MAX_KEY_LEN = 1024;

const char* HexToBin(const char inchr)
{
  static const char* rtnstr;
  switch(inchr)
  {
    case '0' : rtnstr = "0000"; break;
    case '1' : rtnstr = "0001"; break;
    case '2' : rtnstr = "0010"; break;
    case '3' : rtnstr = "0011"; break;
    case '4' : rtnstr = "0100"; break;
    case '5' : rtnstr = "0101"; break;
    case '6' : rtnstr = "0110"; break;
    case '7' : rtnstr = "0111"; break;
    case '8' : rtnstr = "1000"; break;
    case '9' : rtnstr = "1001"; break;
    case 'A' : rtnstr = "1010"; break;
    case 'B' : rtnstr = "1011"; break;
    case 'C' : rtnstr = "1100"; break;
    case 'D' : rtnstr = "1101"; break;
    case 'E' : rtnstr = "1110"; break;
    case 'F' : rtnstr = "1111"; break;
    default  : rtnstr = "xxxx"; break;
  }
  return rtnstr;
}

StringM TIKeyHandlerGetKey(EnumS<KeyTypes> TIKeyType, StringS KeyString)
{

  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;

  StringM KEYS;
  char recvstr[MAX_KEY_LEN];
  char *recvstrptr = recvstr;
  int recvstate;
  char respchar;
  const char* reqkeystr;
  StringS tmpReqKeyStr;
  
  switch (TIKeyType)
  {
    case BT_REQUEST                : reqkeystr="BT_REQUEST"; break;
    case MACID_REQUEST             : 
            reqkeystr = KeyString;                                    // Get the Type Request from enVision
            if (strlen(reqkeystr) > 0)                                // If it is not empty, then it is new MAC_ID
            {
              tmpReqKeyStr="MACID_REQUEST ID_TYPE=";                  // New MAC_ID format
              tmpReqKeyStr += reqkeystr;                              // Concatenate the request
              reqkeystr = tmpReqKeyStr;               // Save it all to reqkeystr
            }
            else                                                      // Else old MAC_ID
            {
              reqkeystr="MACID_REQUEST";
            }
            break;
    case PKI_REQUEST               : reqkeystr="PKI_REQUEST"; break;
    case ANDROMEDA_TRACEID_REQUEST : reqkeystr="ANDROMEDA_TRACEID_REQUEST"; break;
    case KEY_REQUEST               :
            tmpReqKeyStr="KEY_REQUEST KEY_TYPE=";
            tmpReqKeyStr += KeyString;
            reqkeystr = tmpReqKeyStr;
            break;
    default                        : reqkeystr=""; break;
  }
  
  for( site_iter.Begin(); !site_iter.End(); site_iter++ ) 
  {
    EVs_site = site_iter.GetValue();
    do
    {

      if (TIKeyHandlerIO->FlushRead(TIKeyHandlerInput))
      {
        recvstate= TIKeyHandlerIO->SendAndRecv(reqkeystr);
        recvstrptr = recvstr;
        if (recvstate == 1)
        {
          strcpy(recvstr, TIKeyHandlerIO->GetRecvMsg());
          respchar = recvstr[0];
          if (recvstr[0] == TWAC_ACK)
          {
            recvstrptr++;
            KEYS[EVs_site] = "";
            for (int ii = 0; ((ii < strlen(recvstrptr)) && (recvstrptr[ii]!= TWAC_CR)); ii++)
            {
	      if(recvstrptr[ii]!=TWAC_SP)
              {
                KEYS[EVs_site] += HexToBin(recvstrptr[ii]);
	      }
            }
          }
          else if (recvstr[0] == TWAC_NAK)
          {
            recvstrptr++;
	    IO.Print(KEYS[EVs_site],"ERROR: Site %d KeyHandlerRequestFail: %s", (IntS)EVs_site, (StringS)recvstrptr);
          }
          else
          {
            IO.Print(KEYS[EVs_site],"ERROR: Site %d Unexpected KeyHandler Response: %s", (IntS)EVs_site, (StringS)recvstrptr);
          }
        }
        else
        {
          IO.Print(KEYS[EVs_site],"ERROR: Site %d KeyHandlerCommFail", (IntS)EVs_site);
        }
      }
      else
      {
        IO.Print(KEYS[EVs_site],"ERROR: Site %d KeyHandlerPipeFail", (IntS)EVs_site);
      }
      if (respchar == TWAC_NAK) 
      {
       char errstr[256];
       sprintf(errstr, "KeyHandler Response Error /%s/ for site %d", (const char*)KEYS[EVs_site], (int)EVs_site);
       ERR.ReportError(ERR_GENERIC_CRITICAL, errstr, UTL_VOID, NO_SITES, UTL_VOID);
      }
    } while (respchar == TWAC_NAK);
  }

  return KEYS;
} // TIKeyHandlerGetKey::Execute */

