/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMergeString.cpp                ***/
/***                    Description:  TIMergeString source file      ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>
#include "TIFuseFarmSupport.h"

char ErrStr[BIGBUFSIZE] = "";


//--------------------- Stand-alone function ---------------------------

static void PrintToHexStr(StringS& str, int numbits, int *Word) {

  IntS tmpword = 0;
  int ii;
  int jj;
  StringS buff;
  
  if (numbits > 0) {
    str = "";
    for (ii=0; ii < numbits; tmpword=0) {
      for (jj=0; jj < 32; jj++, ii++) { 
        if (ii < numbits) 
            tmpword |= (Word[ii] & 0x00000001) << (31-jj);
      }
      IO.Print( buff, "%x-", tmpword);
      str += buff;
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.RFind("-");
    if(pos >= 0) str.Erase(pos, (str.Length() - pos));
  }
}

TMResultM TIMergeString(StringM Input_String, StringM Merge_String, IntM Start_Bit, BoolS Flip, BoolS Datalog, StringM& Output_String, StringM& Hex_Output_String)
{
  TMResultM MF_result = TM_PASS;
  SiteIter site_iter = ActiveSites.Begin();
  SITE site;
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  { 
    site = site_iter.GetValue();
    int Len_InStr = 0;
    int Len_MergeStr = 0;
    
    Len_InStr = Input_String[site].Length();
    Len_MergeStr = Merge_String[site].Length();
    int *Word = new int[Len_InStr];         
    int InStr_counter = 0;
    int MergeStr_counter = 0;
    int InStr_Bit = 0;
    int MergeStr_Bit = 0;
    int Output_Bit = 0;
    char OutStr[BUFSIZE] = "";
    StringS HexStr("");
    Output_String[site] = "";
    Hex_Output_String[site] = "0x";
    char buf[BUFSIZE] = "";
    char temp_buff[BUFSIZE] = "";


    if (Start_Bit[site] == UTL_VOID) Start_Bit[site] = 0;
    else {
      if ((Start_Bit[site] + Len_MergeStr) > Len_InStr) {
          sprintf(ErrStr, "TIMergeString::ERROR - Site %d - Length of Merge_String (%d) + Start_Bit (%d) must "
                    "be less than Length of Input_String (%d).\n", site, Len_MergeStr, (int)Start_Bit[site], Len_InStr);
          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
          return TM_PARAM_FAIL;
      }
    }

    if (strspn(Input_String[site],"01") != Len_InStr) {
        sprintf(ErrStr, "TIMergeString::ERROR - Input_String should contain only alias characters '0' or '1'.\n ");
        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
        return TM_PARAM_FAIL;
    }

    if (strspn(Merge_String[site],"01") != Len_MergeStr) {
        sprintf(ErrStr, "TIMergeString::ERROR - Merge_String should contain only alias characters '0' or '1'.\n ");
        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
        return TM_PARAM_FAIL;
    }

    if (Len_InStr < Len_MergeStr) {
        sprintf(ErrStr, "TIMergeString::ERROR - Length of Input_String (%d) must be greater than "
                 "Length of Merge_String (%d).\n", Len_InStr, Len_MergeStr);
        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
        return TM_PARAM_FAIL;
    }
       
    for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
    	InStr_Bit = (Input_String[site][InStr_counter] == '1') ? 1 : 0;
    	Word[InStr_counter] = InStr_Bit;
    }
    
    if (Start_Bit[site] > 0) {
       int ii = Start_Bit[site];
       for (MergeStr_counter = 0; (MergeStr_counter < Len_MergeStr) && (MergeStr_counter < Len_InStr); MergeStr_counter++, ii++) {
    	   InStr_Bit = Word[ii];
    	   MergeStr_Bit = (Merge_String[site][MergeStr_counter] == '1') ? 1 : 0;
    	   Output_Bit = (InStr_Bit | MergeStr_Bit) ? 1 : 0;
    	   Word[ii] = Output_Bit;
       }
    }
    else {
       for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
    	   InStr_Bit = Word[InStr_counter];
    	   MergeStr_Bit = (Merge_String[site][InStr_counter] == '1') ? 1 : 0;
    	   Output_Bit = (InStr_Bit | MergeStr_Bit) ? 1 : 0;
    	   Word[InStr_counter] = Output_Bit;
       }
    }

    for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
        sprintf(temp_buff, "%d", Word[InStr_counter]);
        strcat(OutStr, temp_buff);
    }

    PrintToHexStr(HexStr, Len_InStr, Word);

    if (Flip) {
        FlipString(OutStr);
        for (InStr_counter = 0; InStr_counter < Len_InStr; InStr_counter++) {
             InStr_Bit = (OutStr[InStr_counter] == '1') ? 1 : 0;
             Word[InStr_counter] = InStr_Bit;
        }
        PrintToHexStr(HexStr, Len_InStr, Word);
    }

    Output_String[site] = OutStr; 
    Hex_Output_String[site] += HexStr; 
       
    if (Datalog) {
       printf("\nSite %d - Binary Output String: %s", site, (const char*)Output_String[site]);       
       printf("\n         Hex Output String:    %s\n", (const char*)Hex_Output_String[site]);
    }
              
    delete [] Word;              
       
    MF_result[site] = TM_PASS;


  }

  return(MF_result);
}
