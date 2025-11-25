/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMergeString.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 09/11/09 15:48:21
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMergeString.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
            
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMergeString.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     01/18/08    First release of TIMergeString       ***/
/***  hho   1.2     09/11/09    Added Hex_Output_String & Datalog arg.**/
/***********************************************************************/

// IMPORT LIBRARIES ************************************************************

#include "TIMergeString.hxx"
#include "TIMergeString.mid"
#include "TIFuseFarmSupport.hxx"

char ErrStr[BIGBUFSIZE] = "";


//--------------------- Stand-alone function ---------------------------

static void PrintToHexStr(EV_String& str, int32 numbits, int32 *Word) {

  int32 tmpword = 0;
  int ii;
  int jj;
  
  if (numbits > 0) {
    str = "";
    for (ii=0; ii < numbits; tmpword=0) {
      for (jj=0; jj < 32; jj++, ii++) { 
        if (ii < numbits) 
            tmpword |= (Word[ii] & 0x00000001) << (31-jj);
      }
      str.concatSprintf("%x-", tmpword);
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.locate('-', 0, 1);
    if(pos >= 0) str.truncate(pos);
  }
}

//------------------------------------------------------------------------------
ev_multi_int32 TIMergeString::Execute( void )
{
   if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIMergeString"))
      return(PARAM_FAIL);

   ev_multi_int32        MF_result = (ev_multi_int32)PASS;
   ev_SiteIterator       EVs_ActiveIter(&EVs_ACTIVE_SITES);
   ev_SiteNumber         EVs_site;

   for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
       set_active_sites(EVs_site, __FILE__, __LINE__, "TIMergeString");

       int Len_InStr = 0;
       int Len_MergeStr = 0;
            
       Len_InStr = Input_String[EVs_site].length();
       Len_MergeStr = Merge_String[EVs_site].length();
       int32 *Word = new int32[Len_InStr];         
       int InStr_counter = 0;
       int MergeStr_counter = 0;
       int InStr_Bit = 0;
       int MergeStr_Bit = 0;
       int Output_Bit = 0;
       EV_String OutStr("");
       EV_String HexStr("");
       Output_String[EVs_site] = "";
       Hex_Output_String[EVs_site] = "0x";

       if (Start_Bit[EVs_site] == TR_NO_INT) Start_Bit[EVs_site] = 0;
       else {
          if ((Start_Bit[EVs_site] + Len_MergeStr) > Len_InStr) {
             sprintf(ErrStr, "TIMergeString::ERROR - Site %d - Length of Merge_String (%d) + Start_Bit (%d) must "
                    "be less than Length of Input_String (%d).\n", EVs_site, Start_Bit[EVs_site], Len_MergeStr, Len_InStr);
             EVm_error(ErrStr, __FILE__, __LINE__);
             return PARAM_FAIL;
          }
       }

       if (strspn(Input_String[EVs_site].getSafeString(),"01") != Len_InStr) {
          sprintf(ErrStr, "TIMergeString::ERROR - Input_String should contain only alias characters '0' or '1'.\n ");
          EVm_error(ErrStr, __FILE__, __LINE__);
          return PARAM_FAIL;
       }

       if (strspn(Merge_String[EVs_site].getSafeString(),"01") != Len_MergeStr) {
          sprintf(ErrStr, "TIMergeString::ERROR - Merge_String should contain only alias characters '0' or '1'.\n ");
          EVm_error(ErrStr, __FILE__, __LINE__);
          return PARAM_FAIL;
       }

       if (Len_InStr < Len_MergeStr) {
          sprintf(ErrStr, "TIMergeString::ERROR - Length of Input_String (%d) must be greater than "
                 "Length of Merge_String (%d).\n", Len_InStr, Len_MergeStr);
          EVm_error(ErrStr, __FILE__, __LINE__);
          return PARAM_FAIL;
       }
              
       for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
           InStr_Bit = (Input_String[EVs_site][InStr_counter] == '1') ? 1 : 0;
           Word[InStr_counter] = InStr_Bit;
       }

       if (Start_Bit[EVs_site] > 0) {
          int ii = Start_Bit[EVs_site];
          for (MergeStr_counter = 0; (MergeStr_counter < Len_MergeStr) && (MergeStr_counter < Len_InStr); MergeStr_counter++, ii++) {
              InStr_Bit = Word[ii];
              MergeStr_Bit = (Merge_String[EVs_site][MergeStr_counter] == '1') ? 1 : 0;
              Output_Bit = (InStr_Bit | MergeStr_Bit) ? 1 : 0;
              Word[ii] = Output_Bit;
          }
       }
       else {
          for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
              InStr_Bit = Word[InStr_counter];
              MergeStr_Bit = (Merge_String[EVs_site][InStr_counter] == '1') ? 1 : 0;
              Output_Bit = (InStr_Bit | MergeStr_Bit) ? 1 : 0;
              Word[InStr_counter] = Output_Bit;
          }
       }

       for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
           OutStr.concatSprintf("%d", Word[InStr_counter]);
       }

       PrintToHexStr(HexStr, Len_InStr, Word);

       if (Flip) {
           FlipString((char *)OutStr.getSafeString());
           for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
               InStr_Bit = (OutStr[InStr_counter] == '1') ? 1 : 0;
               Word[InStr_counter] = InStr_Bit;
           }
           PrintToHexStr(HexStr, Len_InStr, Word);
       }

       Output_String[EVs_site].sprintf("%s", OutStr.getSafeString()); 
       Hex_Output_String[EVs_site].concatSprintf("%s", HexStr.getSafeString()); 
       
       if (Datalog) {
         printf("\nSite %d - Binary Output String: %s", EVs_site, Output_String[EVs_site].getSafeString());       
         printf("\n         Hex Output String:    %s\n", Hex_Output_String[EVs_site].getSafeString());
       }
              
       delete [] Word;              
       
       MF_result[EVs_site] = PASS;

   } // end for EVs_site loop

    //----- Successful completion:
    EVm_MF_conclusion();
    return(MF_result);

} // TIMergeString::Execute */

//------------------------------------------------------------------------------
void TIMergeString::StartUp( void )
{ } // TIMergeString::StartUp */

//------------------------------------------------------------------------------
boolean TIMergeString::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TIMergeString::ParamCheck */

//------------------------------------------------------------------------------
void TIMergeString::Reset( void )
{ } // TIMergeString::Reset */

//------------------------------------------------------------------------------
const char* TIMergeString::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIMergeString::CompileDate */

