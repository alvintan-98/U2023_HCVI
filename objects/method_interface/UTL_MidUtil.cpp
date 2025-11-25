//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_MidUtil.cpp
// Created: Feb 12, 2008
// Description:
//   Translation utilities for the Mid classes to use
//

#include <expr.hxx>
#include <UTL_MidData.h>
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include <ExprFinderMetaData.h>

#include <utl_ObjectAccessor.h>
#include <map>


using namespace UTL;
using namespace std;


namespace
{
std::map<SV_TYPE, std::string> typeStrings = {
    {SV_INT, "Int"},
    {SV_UINT, "Unsigned"},
    {SV_FLOAT, "Float"},
    {SV_BOOL, "Bool"},
    {SV_STRING, "String"},
    {SV_PIN, "Pin"},
    {SV_OBJECT, "Object"}
};

std::map<SV_CONFIG, std::string> configStrings = {
    {SV_SCALAR_S, "S"},
    {SV_SCALAR_M, "M"},
    {SV_ARRAY_S1D, "S1D"},
    {SV_ARRAY_M1D, "M1D"},
    {SV_ARRAY_S2D, "S2D"},
    {SV_ARRAY_M2D, "M2D"},
    {SV_LIST_S, "SL"},
    {SV_LIST_M, "ML"},
    {SV_ARRAY_S3D, "S3D"},
    {SV_ARRAY_M3D, "M3D"}
};


bool TypeToString(string &typeStr,
                                       SV_TYPE svType, SV_CONFIG svConfig)
{
    bool rval = true;
    auto svTypeStringIter = typeStrings.find(svType);
    auto svConfigStringIter = configStrings.find(svConfig);

    if (svTypeStringIter != typeStrings.end() && svConfigStringIter != configStrings.end())
        typeStr = svTypeStringIter->second + svConfigStringIter->second;
    else
        rval = false;

    return rval;
}
}
////////////////////////////////////////////////////////////////////////////////
//
//  String to structured variable type and configuration translators
//
////////////////////////////////////////////////////////////////////////////////


// 8/11/09, diana
// I updated the utilities below to use a common utility added for ObjectAccessors 
// The prototypes in /vobs/vars/include/utl_ObjectAccessor.h are:
//      const ObjectNEVTypeName & utl_GetObjectTypeStruct( OBJECT_TYPE the_type );
//      const ObjectNEVTypeName & utl_GetObjectTypeStruct( const char * the_name );
//      const ObjectNEVTypeName & utl_GetObjectTypeStruct( ev_type the_type );
// With the struct being:
//      struct ObjectNEVTypeName
//      {
//         OBJECT_TYPE my_object;
//         ev_type     my_envision[MAX_EV_TYPE_PER_OBJECT_ACCESS];
//         const char* my_name;
//      };
//
// Note that if the utilites get invalid types/names then the struct returned is 
//  { OBJ_NO_TYPE, { EV_NOTHING, EV_END_TYPES }, "No Type"  },
//
// Also note that some Object Accessors are allowed to access multiple ev_types,
// which is why the structure above has a list of ev_types. But the first one in
// the list should be the master of what we are calling a "Group" with support having 
// been added to the BaseSymbol to GetGroupEvType() for the ExprType to use.
// So in many of the utilities below, we only deal with the first entry.
//

bool  UTL_MidUtil::IsSupportedObjectType(const char *type)
{

  bool objSupported = false;

  if (type != NULL) {
    const ObjectNEVTypeName &typeStruct = utl_GetObjectTypeStruct(type); 

    // There are a few object accessors whose corresponding enVision object are not
    // BaseSymbols and we don't support those (yet) -- so the only EV_NOTHING will be 
    // for a plain Object
    if (strcmp(type, "Object") == 0  ||
        (typeStruct.my_object != OBJ_NO_TYPE && typeStruct.my_envision[0] != EV_NOTHING))
      objSupported = true;
  }

  return objSupported;
}


bool UTL_MidUtil::IsSupportedObjectType(OBJECT_TYPE type)
{
  ev_type evType = UTL_MidUtil::ObjectTypeToEvType(type);

  return (evType != EV_NOTHING);
}


bool UTL_MidUtil::IsSupportedEvType(ev_type evType)
{
  return (UTL_MidUtil::EvTypeToObjectType(evType) != OBJ_NO_TYPE);
}


ev_type UTL_MidUtil::ObjectTypeToEvType(const char *type)
{
  const ObjectNEVTypeName &typeStruct = utl_GetObjectTypeStruct(type);
  return typeStruct.my_envision[0];
}


ev_type UTL_MidUtil::ObjectTypeToEvType(OBJECT_TYPE type)
{
  const ObjectNEVTypeName &typeStruct = utl_GetObjectTypeStruct(type);

  return typeStruct.my_envision[0];
}


const char* UTL_MidUtil::ObjectTypeToString(OBJECT_TYPE type)
{
  const char *objStr = NULL;

  const ObjectNEVTypeName &typeStruct = utl_GetObjectTypeStruct(type);
  if (typeStruct.my_object != OBJ_NO_TYPE)
    objStr = typeStruct.my_name;

  return objStr;
}


OBJECT_TYPE UTL_MidUtil::EvTypeToObjectType(ev_type evType)
{
  const ObjectNEVTypeName &typeStruct = utl_GetObjectTypeStruct(evType);
  return typeStruct.my_object;
}



SV_TYPE UTL_MidUtil::GetSVType(const char *type)
{
  SV_TYPE svType = SV_TYPE_NONE;

  if (type != NULL) {
    if (strncmp("Int", type, 3) == 0)
      svType = SV_INT;
    else if(strncmp("Unsigned", type, 8) == 0)
      svType = SV_UINT;
    else if(strncmp("Float", type, 5) == 0)
      svType = SV_FLOAT;
    else if(strncmp("Bool", type, 4) == 0)
      svType = SV_BOOL;
    else if(strncmp("String", type, 6) == 0)
      svType = SV_STRING;
    else if(strncmp("Pin", type, 3) == 0)
      svType = SV_PIN;
    else if(strncmp("Object", type, 6) == 0)
      svType = SV_OBJECT;
    else if(strncmp("Enum", type, 4) == 0)
      svType = SV_ENUM;
    else if(strncmp("ArrayOf", type, 7) == 0)
      svType = SV_ARRAY_OF;
    else if (IsSupportedObjectType(type))
      svType = SV_OBJECT;
  }

  return svType;
}

SV_CONFIG UTL_MidUtil::GetSVConfig(const char *type)
{
  SV_CONFIG svConfig = SV_CONFIG_NONE;

  // Note: the config for SV_ARRAY_OF is SV_CONFIG_NONE
  // So don't pull that from the type
  if (type != NULL  &&  UTL_MidUtil::GetSVType(type) != SV_ARRAY_OF) {
    int len = strlen(type);
    const char *lbracket = strchr(type, '<');
    if (lbracket != NULL)
      // this is an enum
      len = lbracket - type;
    if (len > 3) {
      if (type[len-1] == 'S')
        svConfig = SV_SCALAR_S;
      else if (type[len-1] == 'M')
        svConfig = SV_SCALAR_M;
      else if (strncmp(type+len-3, "S1D", 3) == 0)
        svConfig = SV_ARRAY_S1D;
      else if (strncmp(type+len-3, "M1D", 3) == 0)
        svConfig = SV_ARRAY_M1D;
      else if (strncmp(type+len-3, "S2D", 3) == 0)
        svConfig = SV_ARRAY_S2D;
      else if (strncmp(type+len-3, "M2D", 3) == 0)
        svConfig = SV_ARRAY_M2D;
      else if (strncmp(type+len-3, "S3D", 3) == 0)
        svConfig = SV_ARRAY_S3D;
      else if (strncmp(type+len-3, "M3D", 3) == 0)
        svConfig = SV_ARRAY_M3D;
      else if (strncmp(type+len-2, "SL", 2) == 0)
        svConfig = SV_LIST_S;
      else if (strncmp(type+len-2, "ML", 2) == 0)
        svConfig = SV_LIST_M;
      else if (IsSupportedObjectType(type))
        svConfig = SV_CONFIG_NONE;
    }
  }

  return svConfig;
}



////////////////////////////////////////////////////////////////////////////////
//
//  Helper to set ExprType from an SV_TYPE
//
////////////////////////////////////////////////////////////////////////////////

void UTL_MidUtil::SVTypeToExprType(ExprType &etype, 
                                   SV_TYPE &arrType, SV_CONFIG &arrConfig,
                                   SV_TYPE svType, SV_CONFIG config,
                                   const char *typeStr)
{
  ExprType dataType;
  switch(svType) {
    case SV_TYPE_NONE:
      // this is needed to handle void return types from functions correctly
      if (typeStr != NULL  &&  strcmp(typeStr, "void") == 0)
        etype = EXPR_NONE;
      else 
        etype = EXPR_ILLEGAL_TYPE;

      // we're done
      return;

    case SV_INT:
      dataType.SetType(EXPR_INTEGER);
      break;

    case SV_UINT:
      dataType.SetType(EXPR_UNSIGNED);
      break;

    case SV_FLOAT:
      dataType.SetType(EXPR_ANY_REAL);
      break;

    case SV_BOOL:
      dataType.SetType(EXPR_BOOLEAN);
      break;

    case SV_STRING:
      dataType.SetType(EXPR_STRING);
      break;

    case SV_PIN:
      // Make sure this is a PinM or PinML -- there are no other SV_PIN types
      if (config == SV_LIST_M  ||  config == SV_SCALAR_M) 
        etype = EXPR_PIN;
      else 
        etype = EXPR_ILLEGAL_TYPE;

      // we're done
      return;

    case SV_OBJECT:
    {
      if (config != SV_CONFIG_NONE  &&  config != SV_SCALAR_S  &&  config != SV_SCALAR_M)
        etype = EXPR_ILLEGAL_TYPE;
      else {
        if (config == SV_CONFIG_NONE) {
          // Handle the special "Object" case
          if (strcmp(typeStr, "Object") == 0) {
            etype.SetType(EXPR_ANY_OBJECT_REF);
            etype.SetObjectGroupType(EV_NOTHING);
          }
          else if (UTL_MidUtil::IsSupportedObjectType(typeStr)) {
            // This is an Object
            etype.SetType(EXPR_OBJECT_REF);
            etype.SetObjectGroupType(UTL_MidUtil::ObjectTypeToEvType(typeStr));
          }
          else
            etype = EXPR_ILLEGAL_TYPE;
        }
        else {
          // This is an ObjectS or ObjectM
          etype.SetType(EXPR_ANY_OBJECT_REF);
          etype.SetObjectGroupType(EV_NOTHING);
        }
      }
      return;
    }
    case SV_ENUM:
    {
      string enumName;
      bool found = UTL_MidUtil::GetExprEnumName(typeStr, enumName, true);
      if (found)
        dataType.SetType(enumName.c_str());
      else {
        etype.SetType(EXPR_ILLEGAL_TYPE);
        return;
      }
      break;
    }
    case SV_ARRAY_OF:
    {
      // the type string should begin with ArrayOf - make sure and if it does 
      // make recursive call with array's type and config
      if (typeStr != NULL  &&  strncmp(typeStr, "ArrayOf", 7) == 0) {
        arrType = UTL_MidUtil::GetSVType(typeStr+7);
        arrConfig = UTL_MidUtil::GetSVConfig(typeStr+7);

        if (strcmp(typeStr,"ArrayOfBasicVar") == 0)
          etype = EXPR_ANY;
        else if (arrType == SV_TYPE_NONE  &&  arrConfig == SV_CONFIG_NONE)
          // this array does not have a fixed type
          etype = EXPR_NONE;
        else {
          // I don't know if they want or if we are going to support ArrayOf ArrayOf
          // The BaseMid params and return types would have to be stored in some sort 
          // of recursive structure to support that and I am not dealing with that
          // complexity unless I have to. So this code is assuming that the arrType
          // is not an SV_ARRAY_OF and so dummy vars are pass in to the call to set
          // up the ExprType below.
          SV_TYPE dummyArrType;
          SV_CONFIG dummyArrConfig;
          UTL_MidUtil::SVTypeToExprType(etype, dummyArrType, dummyArrConfig, arrType,
                                        arrConfig, typeStr); 
        }
      }
      else
        etype.SetType(EXPR_ILLEGAL_TYPE);

      // do not go into the config switch for array-of
      return;
    }
    default:
      etype.SetType(EXPR_ILLEGAL_TYPE);
      return;
  }

  switch (config) {
    case SV_SCALAR_S:
    case SV_SCALAR_M:
      etype = dataType;
      break;
    case SV_ARRAY_S1D:
    case SV_ARRAY_M1D:
    case SV_LIST_S:
    case SV_LIST_M:
    case SV_ARRAY_S2D:
    case SV_ARRAY_M2D:
    case SV_ARRAY_S3D:
    case SV_ARRAY_M3D:
    {
      etype.SetIndirectType(dataType);

      int numDim = 1;
      if (config == SV_ARRAY_S2D  ||  config == SV_ARRAY_M2D)
        numDim = 2;
      else if (config == SV_ARRAY_S3D || config == SV_ARRAY_M3D)
        numDim = 3;

      // this defaults to making the index types EXPR_INTEGER
      etype.SetNumArrayDimensions(numDim);
      break;
    }
    default:
      etype.SetType(EXPR_ILLEGAL_TYPE);
      break;
  }
}



////////////////////////////////////////////////////////////////////////////////
//
//  Parse enum name from structured variable Enum template.
//  Convert it to expression form of enum type (ends with a colon)
//  and store it in string.
//
////////////////////////////////////////////////////////////////////////////////

bool UTL_MidUtil::GetExprEnumName(const char *typeStr, string &enumName, bool addColon)
{
  bool found = false;

  int typeStrLen = (typeStr != NULL) ? strlen(typeStr) : 0;

  const char *lbracket = (typeStrLen > 0) ? strchr(typeStr, '<') : NULL;

  if (lbracket != NULL  &&  typeStr[typeStrLen-1] == '>') {
    found = true;

    // look for scoping of the enum name
    const char *lastColon = strrchr(typeStr, ':');

    // assign everything from the first character after the colon or after the left
    // bracket if there is no colon
    const char *firstChar = lbracket + 1;
    if (lastColon != NULL)
      firstChar = lastColon + 1;

    // note this will include the closing right bracket, which we replace below
    enumName.assign(firstChar);

    // now replace the closing right bracket with the colon or with a null character, 
    // as requested
    char lastChar = '\0';
    if (addColon) lastChar = ':';
    enumName.replace(enumName.length() - 1, 1, 1, lastChar);
  }

  return found;
}





////////////////////////////////////////////////////////////////////////////////
//
// Given a BasicVar whose type is an SV_ENUM, stringify its SV enum type
// e.g. a scalar enum of TM_RESULT would return EnumS<TM_RESULT>
//
////////////////////////////////////////////////////////////////////////////////

bool UTL_MidUtil::GetEnumTypeAndInfo(const BasicVar &basicVar,
                                     SV_TYPE svType, SV_CONFIG svConfig, 
                                     string &enumType, const type_info *&typeInfo)
{

  // not getting the type from the basic var because when this is called for an
  // ArrayOf that's not what we want -- the caller gets the right types
  //SV_TYPE svType = basicVar.GetType();
  //SV_CONFIG svConfig = basicVar.GetConfig();

  if (svType != SV_ENUM || !basicVar.Valid())
    return false;

  StringS enumName = UTL_SV_Helpers::GetEnumName(basicVar);
  bool success = enumName.Valid();

  typeInfo = UTL_SV_Helpers::GetEnumType(basicVar);

  const char *suffix = NULL;
  switch (svConfig) {
    case SV_SCALAR_S:
      suffix = "S";
      break;
    case SV_SCALAR_M:
      suffix = "M";
      break;
    case SV_ARRAY_S1D:
      suffix = "S1D";
      break;
    case SV_ARRAY_M1D:
      suffix = "M1D";
      break;
    case SV_LIST_S:
      suffix = "SL";
      break;
    case SV_LIST_M:
      suffix = "ML";
      break;
    case SV_ARRAY_S2D:
      suffix = "S2D";
      break;
    case SV_ARRAY_M2D:
      suffix = "M2D";
      break;
    case SV_ARRAY_S3D:
    case SV_ARRAY_M3D:
      //3D arrays might never be implemented for enums

    default:
      success = false;
      break;
  }

  // Strip off any scoping of the enum name
  if (success) {
    int ccPos = enumName.RFind("::");
    if (ccPos != -1)
      enumName = enumName.Substring(ccPos+2, StringEnd);

    // the suffix is at most 3 and we need 6 for Enum<>
    enumType.reserve(((int)(enumName.Length()))+ 9);
    enumType.assign("Enum");
    enumType.append(suffix);
    enumType.append("<");
    enumType.append(enumName);
    enumType.append(">");
  }

  return success;
}


////////////////////////////////////////////////////////////////////////////////
//
// Stringify the BasicVar type
//
////////////////////////////////////////////////////////////////////////////////

bool UTL_MidUtil::BasicVarTypeToString(const BasicVar &basicVar, string &typeStr,
                                       SV_TYPE &svType, SV_CONFIG &svConfig,
                                       const type_info *&typeInfo)
{
  bool setTheString = false;

  // For now the type string is set only for enums, objects and ArrayOf because those
  // are the only ones for which this is needed for BV<->Expr translation
  // If there is no type, then get the header and see if it is actually an Object
  // If it is an Enum, then the MidUtil called below also sets the type_info
  SV_TYPE bvType = basicVar.GetType();
  SV_CONFIG bvConfig = basicVar.GetConfig();
  if (bvType == SV_TYPE_NONE) {
    const utl_StdHdr & paramHdr = UTL_SV_Helpers::GetHeader(basicVar);
    if (paramHdr.IsObject()) {
      OBJECT_TYPE objType = paramHdr.LO.Type;
      const char *tStr = NULL;
      if (objType == OBJ_NO_TYPE) {
        // this is plain Object
        tStr = "Object";
      }
      else if (UTL_MidUtil::IsSupportedObjectType(objType)) {
        tStr = UTL_MidUtil::ObjectTypeToString(objType);
      }

      if (tStr != NULL) {
        // NOTE that SV_OBJECT is intended for the BasicVar object types, 
        // i.e. ObjectS and ObjectM, and not for subclasses of the Object class.
        // I'm using it in both contexts and using the config to distinguish between
        // them -- SV_CONFIG_NONE is an Object, SV_SCALAR_S/M is ObjectS/M.
        // Also note I can only do this in independent SV_TYPE/SV_CONFIG variables,
        // and not in the BasicVar itself.
        svType = SV_OBJECT;
        svConfig = SV_CONFIG_NONE;
        typeStr.assign(tStr);
        setTheString = true;
      }
    }
    else if (basicVar.GetConfig() == SV_CONFIG_NONE) {
      // this must be a plain BasicVar
      typeStr.assign("BasicVar");
    }
  }
  else if (bvType == SV_ENUM) {
    setTheString = UTL_MidUtil::GetEnumTypeAndInfo(basicVar, bvType, bvConfig,
                                                   typeStr, typeInfo);
  }
  else if (bvType == SV_ARRAY_OF) {
    setTheString = UTL_MidUtil::ArrayOfTypeToString(basicVar, 
                                                    typeStr, typeInfo);
  }
    else
        setTheString = TypeToString(typeStr,
                                            svType, svConfig);

  return setTheString;
}


////////////////////////////////////////////////////////////////////////////////
//
// Stringify the array type
//
////////////////////////////////////////////////////////////////////////////////
bool UTL_MidUtil::ArrayOfTypeToString(const BasicVar &bv, string &arrayType,
                                      const type_info *&typeInfo)
{
  SV_TYPE svType = bv.GetArrayType();
  SV_CONFIG svConfig = bv.GetArrayConfig();

  string arrType = "ArrayOf";

  bool status = true;

  if (svType == SV_TYPE_NONE  &&  svConfig == SV_CONFIG_NONE)
  {
    // this array does not have a fixed type
    arrType.append("BasicVar");
  }
  else if (svType == SV_TYPE_NONE  ||  svConfig == SV_CONFIG_NONE)
  {
    // one is set and the other isn't -- I don't know what that means 
    // so don't set the string at all
    status = false;
  }
  else {
    switch(svType) {
      case SV_INT:
        arrType.append("Int");
        break;
      case SV_UINT:
        arrType.append("Unsigned");
        break;

      case SV_FLOAT:
        arrType.append("Float");
        break;

      case SV_BOOL:
        arrType.append("Bool");
        break;

      case SV_STRING:
        arrType.append("String");
        break;

      case SV_PIN:
        if (svConfig == SV_SCALAR_M  || svConfig == SV_LIST_M)
          arrType.append("Pin");
        else
          // There's only arrays of PinM and PinML
          // if anything else comes through don't set the string
          return false;
        break;

      case SV_OBJECT:
        arrType.append("Object");
        break;

      case SV_ENUM:
      {
        string enumType;
        bool setTheString = UTL_MidUtil::GetEnumTypeAndInfo(bv, svType, svConfig,
                                                            enumType, typeInfo);
        if (setTheString) {
          arrType.append(enumType);
          arrayType.assign(arrType);
          return true;
        }
        else
          return false;
      }

      case SV_ARRAY_OF:         // there are no ArrayOfs ArrayOf
      default:
        return false;
    }

    switch (svConfig) {
      case SV_SCALAR_S:
        arrType.append("S");
        break;
      case SV_SCALAR_M:
        arrType.append("M");
        break;
      case SV_ARRAY_S1D:
        arrType.append("S1D");
        break;
      case SV_ARRAY_M1D:
        arrType.append("M1D");
        break;
      case SV_ARRAY_S2D:
        arrType.append("S2D");
        break;
      case SV_ARRAY_M2D:
        arrType.append("M2D");
        break;
      case SV_LIST_S:
        arrType.append("SL");
        break;
      case SV_LIST_M:
        arrType.append("ML");
        break;

      case SV_ARRAY_S3D:
      case SV_ARRAY_M3D:
      default:
        // these don't exist (yet)
        // don't set the string at all for these
        return false;
    }

    status = true;
  }

  if (status)
    arrayType.assign(arrType);

  return status;
}



////////////////////////////////////////////////////////////////////////////////
//
// Helper for parsing use-finders param attribute
//
////////////////////////////////////////////////////////////////////////////////
void UTL_MidUtil::ProcessFinderTypes(const char *paramName, const char *finderTypeStr, 
                                     IntArray &finderTypes)
{
  if (finderTypeStr == NULL  || *finderTypeStr == '\0')
    return;

  const char *commaChar = strchr(finderTypeStr, ',');
  int commaPos = (commaChar != NULL) ? (commaChar - finderTypeStr) : -1;
  EV_String finderTypeEVString;
  finderTypeEVString.copy(finderTypeStr, commaPos);
  const char *startOfNextType = finderTypeEVString.getString();
  int lastCommaPos = -1;
  int numTypes = 0;

  bool done = false;
  while (!done) {

    if (commaPos == -1)
      done = true;  // this iteration will process the last entry

    ExprFinderMetaData::FinderType fType = 
      ExprFinderMetaData::StringToFinderType(startOfNextType);
    
    if (ExprFinderMetaData::FinderTypeIsValid(fType)) {
      finderTypes[numTypes++] = fType;
    }
    else {
      EV_String msg;
      msg.sprintf("The use-finders entry, %s, requested for parameter %s\n", 
                  startOfNextType, paramName);
      msg.concatSprintf("is not a currently supported finder type.\n");
      tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, msg.getString());      
    }

      // find the next comma
    if (commaPos > 0) {
      lastCommaPos = commaPos;
      commaChar = strchr(finderTypeStr + lastCommaPos + 1, ',');
      commaPos = (commaChar != NULL) ? (commaChar - finderTypeStr) : -1;
      
      // the next type to process is the one after the last comma
      finderTypeEVString.copy(finderTypeStr, commaPos - lastCommaPos - 1,
                              lastCommaPos + 1);
      startOfNextType = finderTypeEVString.getString();
      
      // advance past any white space
      while(*startOfNextType == ' ') startOfNextType++;
    }
  }

}
