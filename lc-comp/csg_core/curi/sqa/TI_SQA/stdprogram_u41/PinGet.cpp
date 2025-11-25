/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: PinGet.cpp                        ***/
/***                    Description: PinGet source file              ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>

static char returnstr[80];

StringS PinGet(PinML pin, StringS rtntype)
{
   char tmpstr[80];
   const char * tmpstrptr;
   int i,j;

   strcpy(returnstr,"\0");

   if (pin.GetNumPins() > 1)
     fprintf(stdout, "Too many pins in PinList.\n");
   else if (pin.GetNumPins() == 0) 
     fprintf(stdout, "Must be ONE PIN in the PinList.\n");
   else {
     PinM pkgpin = pin[0];
     if (strcmp(rtntype, "%p") == 0 ) {
       strcpy(tmpstr, pkgpin.GetName());
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       } 
       return(returnstr);
     }
     else if (strcmp(rtntype, "%t") == 0) {
       strcpy(tmpstr, pkgpin.GetPinType());
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       } 
       return(returnstr);
     }
     else if (strcmp(rtntype, "%n") == 0 ) {
       SiteIter site_iter = ActiveSites.Begin();
       SITE EVs_site = site_iter.GetValue();	       

       strcpy(tmpstr, pkgpin.GetChannelName(EVs_site));
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       } 
       return(returnstr);
     }
     else if (strcmp(rtntype, "%d") == 0 ) {
       AdapterPinInfo PinInfo = TestProg.GetActiveAdapterboard().GetPinInfo(pin);
       strcpy(tmpstr, PinInfo.PPId);
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       }
       return(returnstr);
     }
   }
   return ""; // default return.  Need to be replaced by programmer
}   
