#include <Unison.h>
#include <iostream>
#include <fstream>
#include "Libfunctions.h"

#define STATUS_ERR1 0x01
#define STATUS_ERR2 0x02
#define STATUS_ERR3 0x04
#define STATUS_ERR4 0x08
#define STATUS_ERR5 0x10
#define STATUS_ERR6 0x20
#define STATUS_ERR7 0x40
#define STATUS_ERR8 0x80


using namespace std;
// set this to true to debug conversions. set to false for production.,,,,,,,,,,,
#define enableprint false

BoolS CadLib_GetExpr(StringS MyExpr, BasicVar& MyVar, UnsignedS& status) {
//   std::cout << "GetExpression:"<< MyExpr << std::endl;
// note: the following string was based on SV_CONFIG ordered enum names as of 4/18/2012 aps
   StringS1D SVCONFIGSTR(11);
   SVCONFIGSTR[0] = "SCALAR_S";         SVCONFIGSTR[1] = "SCALAR_M";
   SVCONFIGSTR[2] = "ARRAY_S1D";        SVCONFIGSTR[3] = "ARRAY_M1D";
   SVCONFIGSTR[4] = "ARRAY_S2D";        SVCONFIGSTR[5] = "ARRAY_M2D";
   SVCONFIGSTR[6] = "ARRAY_S3D";        SVCONFIGSTR[7] = "ARRAY_M3D";
   SVCONFIGSTR[8] = "LIST_S";           SVCONFIGSTR[9] = "LIST_M";
   SVCONFIGSTR[10] = "CONFIG_NONE";
   StringS MyExprFix = MyExpr;
   int len;
   // had translation issues with expressions starting & ending with whitespace, so delete
   while(MyExprFix[0] == ' ' || MyExprFix[0] == '\t') MyExprFix.Erase(0,1);
   len = MyExprFix.Length() - 1;
   while(MyExprFix[len] == ' ' || MyExprFix[len] == '\t') MyExprFix.Erase(len--,1);

   Object MyObj =   Object::Find(MyExprFix);
   Expression ee1;
   if (MyObj.Valid() == false) {// not valid
      std::cout << "**ERROR** Object [" << MyExpr << "] not valid!!" << std::endl;
      StringS EM = " in object, see dataviewer. ";
      EM += __FUNCTION__;
      PinML XXXPG;
      ERR.ReportError (ERR_GENERIC_CRITICAL , EM , MyExpr, NO_SITES, XXXPG);
      status |= STATUS_ERR1;
      return(false);
   }
   else {
      if(MyObj.GetType()  == OBJ_OPVAR) {
         OpVar ov1 = MyExprFix;
         ee1 = ov1.GetContent();

#if enableprint 
         std::cout << "OPVAR" << MyVar << "=" << ee1 << std::endl;
         std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      }
      else if (MyObj.GetType() == OBJ_PARAM) {
         Parameter P1 = ((Parameter) MyExprFix);
         if (P1.Valid()) {
            ee1 = P1.GetExpression(PARAM_SELECTED);
#if enableprint 
            std::cout << "Param " << MyExprFix;
#endif
         }
         else {
            std::cout << "Param " << MyExprFix << " Not Valid!" << std::endl;
         }
      }
   }// Valid
if (ee1.GetType() == SV_FLOAT ) {
      // envision/unison grossly treats all numbers as floats unless explicitly declared as such
      // so try and adapt the result to the MyVar type...
      if (MyVar.GetType() == SV_FLOAT && MyVar.GetConfig() == SV_SCALAR_M) {
         FloatM value = ee1.GetFloatValue();
         MyVar = value;
#if enableprint 
         std::cout <<  " IS FloatM=" << MyVar;
         std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      }
      else if (MyVar.GetType() == SV_FLOAT && MyVar.GetConfig() == SV_SCALAR_S) {
         SiteIter site = ActiveSites.Begin();
         FloatM value = ee1.GetFloatValue();
         FloatS value2 = value[*site]; // note it return is Siteless then return value of first ActiveSite!
         MyVar = value2;
#if enableprint 
         std::cout <<  " IS FloatS=" << MyVar;
         std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      }
      else if (MyVar.GetType() == SV_INT && MyVar.GetConfig() == SV_SCALAR_M) {
         FloatM value = ee1.GetFloatValue();
         IntM value2 = value;
         MyVar = value2;
#if enableprint 
         std::cout <<  " IS FLOAT to IntM=" << MyVar;
         std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      }
      else if (MyVar.GetType() == SV_INT && MyVar.GetConfig() == SV_SCALAR_S) {
         SiteIter site = ActiveSites.Begin();
         FloatM value = ee1.GetFloatValue();
         if (value == UTL_VOID) {
            std::cout << "**ERROR** Object [" << value << "] not valid!!" << std::endl;
            StringS EM = " in object, see dataviewer. ";
            EM += __FUNCTION__;
            PinML XXXPG;
            ERR.ReportError (ERR_GENERIC_CRITICAL , EM , MyExpr, NO_SITES, XXXPG);
            status |= STATUS_ERR2;
            return(false);
         }
         IntM value3 = value;
         IntS value2 = value3[*site]; // note it return is Siteless then return value of first ActiveSite!
         MyVar = value2;
#if enableprint 
         std::cout <<  " IS FLOAT to IntS=" << MyVar;
         std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      }
      else if (MyVar.GetType() == SV_UINT && MyVar.GetConfig() == SV_SCALAR_M) {
         FloatM value = ee1.GetFloatValue();
         IntM value2 = value;
         MyVar = value2;
#if enableprint 
      std::cout <<  " IS FLOAT to UnsignedM=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      }
      return(true);
   }
   else if (MyVar.GetType() == SV_UINT && MyVar.GetConfig() == SV_SCALAR_S) {
      SiteIter site = ActiveSites.Begin();
      FloatM value = ee1.GetFloatValue();
      IntM value3 = value;
      UnsignedS value2 = value3[*site]; // note it return is Siteless then return value of first ActiveSite!
      MyVar = value2;
#if enableprint 
      std::cout <<  " IS FLOAT to UnsignedS=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
   }
   else if (ee1.GetType() == SV_INT && MyVar.GetConfig() == SV_SCALAR_M) {
      // could be an issue if the MyVar type is float. See SV_FLOAT above...
      IntM value = ee1.GetIntValue();
      MyVar = value;
#if enableprint 
      std::cout <<  " IS IntM=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_INT && MyVar.GetConfig() == SV_SCALAR_S) {
      // could be an issue if the MyVar type is float. See SV_FLOAT above...
      SiteIter site = ActiveSites.Begin();
      IntM value = ee1.GetIntValue();
      IntS value2 = value[*site]; // note it return is Siteless then return value of first ActiveSite!
      MyVar = value2;
#if enableprint 
      std::cout <<  " IS IntS=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_UINT && MyVar.GetConfig() == SV_SCALAR_M) {
      // could be an issue if the MyVar type is float. See SV_FLOAT above...
      IntM value = ee1.GetIntValue();
      MyVar = value;
#if enableprint
      std::cout << " IS UnsignedM=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_UINT && MyVar.GetConfig() == SV_SCALAR_S) {
      // could be an issue if the MyVar type is float. See SV_FLOAT above...
      SiteIter site = ActiveSites.Begin();
      IntM value = ee1.GetIntValue();
      UnsignedS value2 = value[*site]; // note it return is Siteless then return value of first ActiveSite!
      MyVar = value;
#if enableprint
      std::cout << " IS UnsignedM=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_BOOL && MyVar.GetConfig() == SV_SCALAR_M) {
      // assumedly booleans will always be assigned to booleans but see SV_FLOAT above...
      BoolM value = ee1.GetBoolValue();
      MyVar = value;
#if enableprint 
      std::cout << " IS BoolM=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_BOOL && MyVar.GetConfig() == SV_SCALAR_S) {
      // assumedly booleans will always be assigned to booleans but see SV_FLOAT above...
      SiteIter site = ActiveSites.Begin();
      BoolM value = ee1.GetBoolValue();
      BoolS value2 = value[*site]; // note it return is Siteless then return value of first ActiveSite!
      MyVar = value2;
#if enableprint 
      std::cout << " IS BoolS=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_PIN) {
      // pin wouldn't make sense as anything else but see SV_FLOAT above...
      PinML value = ee1.GetPinValue();
      MyVar = value;
#if enableprint 
      std::cout << " IS PIN=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_STRING) {
      // see SV_FLOAT comments above...
      StringM value = ee1.GetStringValue();
      MyVar = value;
#if enableprint 
      std::cout << " IS STRING=" << MyVar;
      std::cout << " :" << ee1.GetUnits() << std::endl;
#endif
      return(true);
   }
   else if (ee1.GetType() == SV_TYPE_NONE) {
       // assume this could be percent,ppm,etc so scalar/float...
       if (ee1.GetUnits() == "%" || ee1.GetUnits() == "ppm") {
         // FloatM value = ee1.GetFloatValue();
         StringS tstr = MyExprFix;
         tstr += "*1.000";
         Expression ee2 = tstr;
         FloatM Value = ee2.GetFloatValue();
         MyVar = Value;
#if enableprint
      std::cout << " IS TYPE_NONE = " << MyVar;
      std::cout << " :" << ee2.GetUnits() << " orig:" << ee1.GetUnits() << std::endl;
#endif
      }
      else if (ee1.GetConfig() == SV_ARRAY_M1D || ee1.GetConfig() == SV_ARRAY_S1D ||
          ee1.GetConfig() == SV_ARRAY_M2D || ee1.GetConfig() == SV_ARRAY_S2D) {
         // assume all array variables are floats for now...
         FloatM1D value(MyExpr);
         if (MyVar.GetType() != SV_FLOAT || MyVar.GetConfig()!=SV_ARRAY_M1D) {
            StringS EM = " only FloatM1D array import is currently supported. ";
            EM += __FUNCTION__;
            PinML XXXPG;
            status |= STATUS_ERR4;
            std::cout << "SV_TYPE_NONE's value is an array! for [" << MyExpr << "]" << endl;
            std::cout << "U:" << ee1.GetUnits() << " C:" << SVCONFIGSTR[ee1.GetConfig()] << std::endl;
            std::cout << "T:" << ee1.GetType() << std::endl;
            ERR.ReportError (ERR_GENERIC_CRITICAL , EM , MyExpr, NO_SITES, XXXPG);
         }
         MyVar = value;
      }
      else {
         std::cout << "UNABLE TO DETERMINE SV_TYPE_NONE's value! for [" << MyExpr << "]" << endl;
         std::cout << "U:" << ee1.GetUnits() << " C:" << SVCONFIGSTR[ee1.GetConfig()] << std::endl;
         std::cout << "T:" << ee1.GetType() << std::endl;
         StringS EM = " in object, see dataviewer. ";
         EM += __FUNCTION__;
         PinML XXXPG;
         ERR.ReportError (ERR_GENERIC_CRITICAL , EM , MyExpr, NO_SITES, XXXPG);
         status |= STATUS_ERR5;
      }
 
      return(true);
   }
   else {
      std::cout << " **ERROR** EXPR unknown:[" << MyExpr << "] " << ee1.GetType() << " " <<  __FUNCTION__ << " line:" << __LINE__ << std::endl;
      std::cout << "           " << MyVar.GetType() << " " << MyVar.GetConfig() << " " << std::endl;
      StringS EM = " in object, see dataviewer. ";
      EM += __FUNCTION__;
      PinML XXXPG;
      ERR.ReportError (ERR_GENERIC_CRITICAL , EM , MyExpr, NO_SITES, XXXPG);
      status |= STATUS_ERR6;
      return(false);
   }
   return(false);
}

UnsignedSL CadLib_InventoryAllChans (StringS instrument){
   UnsignedSL retval;
   retval.Erase();
   std::cerr << "FUNCTION NOT CODED in Libfunctions!" << __FUNCTION__ << std::endl;
   return(retval);
}

UnsignedSL CadLib_List (UnsignedSL mylist){
   UnsignedSL retval;
   retval.Erase();
   std::cerr << "FUNCTION NOT CODED in Libfunctions!" << __FUNCTION__ << std::endl;
   return(retval);
}

UnsignedSL CadLib_CpsPtc (PinML my_pins){
   UnsignedSL retval;
   retval.Erase();
   std::cerr << "FUNCTION NOT CODED in Libfunctions!" << __FUNCTION__ << std::endl;
   return(retval);
}

UnsignedSL CadLib_HcoviPtc (PinML my_pins){
   UnsignedSL retval;
   retval.Erase();
   std::cerr << "FUNCTION NOT CODED in Libfunctions!" << __FUNCTION__ << std::endl;
   return(retval);
}

BoolS CadLib_GetTestPins (TMResultM rtnrslt, PinML my_pins) {
// rtnrslt is a limit struct
   std::cerr << "FUNCTION NOT CODED in Libfunctions!" << __FUNCTION__ << std::endl;
   return(true);
}


