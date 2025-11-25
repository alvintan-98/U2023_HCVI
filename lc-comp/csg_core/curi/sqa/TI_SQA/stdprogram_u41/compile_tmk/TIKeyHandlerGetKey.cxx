
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIKeyHandlerGetKey.cxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 03/29/11 18:10:46
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIKeyHandlerGetKey.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIKeyHandlerGetKey.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     02/26/08    First release of TIKeyHandler        ***/
/***   dvo  1.2     03/14/08    Debug Multisite operation            ***/
/***   dvo  1.3     02/19/08    Add ANDROMEDA_TRACEID_REQUEST        ***/
/***   dvo  1.4     09/04/08    Changes for R15.2.0 compatibility    ***/
/***   dvo  1.5     09/17/08    Include std_globs.hxx for R15.2.0    ***/
/***   dvo  1.6     04/15/10    Make KEY_REQUEST handler general     ***/
/***                            request type strings; Fix Linux flush***/
/***   dvo  1.7     03/29/11    Add MACID_TYPE request support       ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIKeyHandlerGetKey.cxx
//  Purpose: Source file for TIKeyHandlerGetKey
//
//******************************************************************************

#define TWAC_CR                       0x0A
#define TWAC_ACK                      0x06
#define TWAC_NAK                      0x15
#define TWAC_SP                       0x20

// IMPORT LIBRARIES ************************************************************

#include "std_globs.hxx"
#include "TIKeyHandlerGetKey.hxx"
#include "TIKeyHandlerGetKey.mid"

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

ev_multi_str TIKeyHandlerGetKey::Execute( void )
{

  ev_SiteIterator EVs_ActiveIter(&EVs_ACTIVE_SITES); //Allocate an iterator
  ev_SiteNumber EVs_site;
  ev_multi_str KEYS;
  char recvstr[MAX_KEY_LEN];
  char *recvstrptr = recvstr;
  int recvstate;
  char respchar;
  const char* reqkeystr;
  EV_String tmpReqKeyStr;
  
  switch (TIKeyType)
  {
    case BT_REQUEST                : reqkeystr="BT_REQUEST"; break;
    case MACID_REQUEST             : 
            reqkeystr = KeyString.getSafeString();                    // Get the Type Request from enVision
            if (strlen(reqkeystr) > 0)                                // If it is not empty, then it is new MAC_ID
            {
              tmpReqKeyStr="MACID_REQUEST ID_TYPE=";                  // New MAC_ID format
              tmpReqKeyStr.concatSprintf("%s",reqkeystr);             // Concatenate the request
              reqkeystr = tmpReqKeyStr.getSafeString();               // Save it all to reqkeystr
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
            tmpReqKeyStr.concatSprintf("%s",KeyString.getSafeString());
            reqkeystr = tmpReqKeyStr.getSafeString();
            break;
    default                        : reqkeystr=""; break;
  }

  for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
  {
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
                KEYS[EVs_site].concatSprintf("%s", HexToBin(recvstrptr[ii]));
	      }
            }
          }
          else if (recvstr[0] == TWAC_NAK)
          {
            recvstrptr++;
            KEYS[EVs_site].sprintf("ERROR: Site %d KeyHandlerRequestFail: %s", EVs_site, recvstrptr);
          }
          else
          {
            KEYS[EVs_site].sprintf("ERROR: Site %d Unexpected KeyHandler Response: %s", EVs_site, recvstrptr);
          }
        }
        else
        {
          KEYS[EVs_site].sprintf("ERROR: Site %d KeyHandlerCommFail", EVs_site);
        }
      }
      else
      {
        KEYS[EVs_site].sprintf("ERROR: Site %d KeyHandlerPipeFail", EVs_site);
      }
      if (respchar == TWAC_NAK) 
      {
       char errstr[256];
       sprintf(errstr, "KeyHandler Response Error /%s/ for site %d", KEYS[EVs_site].getSafeString(), EVs_site);
       EVm_error(errstr, __FILE__, __LINE__);
      }
    } while (respchar == TWAC_NAK);
  }

  return KEYS;
} // TIKeyHandlerGetKey::Execute */

//------------------------------------------------------------------------------
void TIKeyHandlerGetKey::ProgramLoad( void )
{
} // TIKeyHandlerGetKey::ProgramLoad */

//------------------------------------------------------------------------------
void TIKeyHandlerGetKey::ProgramUnLoad( void )
{
} // TIKeyHandlerGetKey::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIKeyHandlerGetKey::ProcessStart( void )
{
} // TIKeyHandlerGetKey::ProcessStart */

//------------------------------------------------------------------------------
void TIKeyHandlerGetKey::ProcessEnd( void )
{
} // TIKeyHandlerGetKey::ProcessEnd */

//------------------------------------------------------------------------------
void TIKeyHandlerGetKey::ResetRecover( void )
{
} // TIKeyHandlerGetKey::ResetRecover */

//------------------------------------------------------------------------------
const char* TIKeyHandlerGetKey::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIKeyHandlerGetKey::CompileDate */

