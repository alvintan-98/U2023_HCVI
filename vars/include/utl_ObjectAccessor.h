////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Sean Hunger
//              Shirley Techasaratoole (rajanee)
// Module:      utl_ObjectAccessor.h
// Created:     Jun 27, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/27/07       Initial implementation by Sean Hunger
//                             Cut and paste from BaseObjSupport.h by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/vars/common/utl_ObjectAccessor.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_OBJECTACCESSOR_H)
    #define UTL_OBJECTACCESSOR_H

// IMPORT -- STANDARD LIBRARIES ************************************************

    #include <unordered_map>
    #include <vector>

#include <cstring>





// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <mtplib/ev_type.h>
#include "ExternalVarSupport.h"

// CONSTANT DECLARATION ********************************************************
#define MAX_EV_TYPE_PER_OBJECT_ACCESS 2

// CLASS DECLARATION ***********************************************************

struct ObjectNEVTypeName
{
      UTL::OBJECT_TYPE my_object;
      ev_type     my_envision[MAX_EV_TYPE_PER_OBJECT_ACCESS];
      const char* my_name;
};

extern ObjectNEVTypeName utl_ObjectTable[];

const ObjectNEVTypeName & utl_GetObjectTypeStruct( UTL::OBJECT_TYPE the_type );
const ObjectNEVTypeName & utl_GetObjectTypeStruct( const char * the_name );
const ObjectNEVTypeName & utl_GetObjectTypeStruct( ev_type the_type );


class BaseSymbol;
class UTLObjectRefArray;

namespace UTL
{
class utl_ObjectAccessor
{
    public:
        static utl_ObjectAccessor& instance() { return my_objectAccessor;}
    
                        // Returns true when enVision is ready to use TR_FindSymbol
        bool InitDone() const;
                        // Set externally to specify that TR_FindSymbol is ready or not
        void SetInitDone(UTLObjectRefArray* the_shmArray = NULL);


                        // BackDoor methods
        const utl_ObjHdr &GetHdr(const Object & obj);
        utl_ObjHdr &GetHdr(Object & obj);
	bool ObjectHasTypeConflict(const char *name, UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE) const;

                        // GetIndex is special in that it does not throw when used before init is done
        hdr_index_type GetIndex(const char* name, UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE);
    
                        // Service for the integration into enVision 
                        // should be implemented where as the Destruct 
                        // virtual method on BaseSymbol should be updated 
                        // and if a Unison program is running when Destruct 
                        // is called the following code is called.
        void NotifyDelete(const char *name);

//         void RemoveObject( const char* name );
        void RemoveObject( const utl_ObjHdr& hd, bool fromDestructor = true );

                        // Gets throw if nothing found
        const char* GetName(const hdr_index_type it) const;
        UTL::OBJECT_TYPE GetType(const hdr_index_type it);
        UTL::OBJECT_TYPE GetType(const char* name);
    
        BaseSymbol* GetSymbol(const char* name, UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE);
        BaseSymbol* GetSymbol(const utl_ObjHdr &hd);
        BaseSymbol* GetSymbol(const Object &ot);
        BaseSymbol* GetSymbol(const hdr_index_type loc);
        BaseSymbol* GetSymbol(const hdr_index_type loc, UTL::OBJECT_TYPE type);

                        // Find's return NULL/UTL_VOID is nothing found
                    
                        // The following two methods set the PtrIndex and Type for the passed in handle
//         utl_ObjHdr SetupFindHandle(hdr_handle &HD, const char* name);
        utl_ObjHdr SetupFindHandle(utl_ObjHdr &hd, const char* name);
    
        UTL::OBJECT_TYPE FindType(const hdr_index_type it);
        UTL::OBJECT_TYPE FindType(const char* name);
    
        hdr_index_type FindIndex(const char* name, UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE);
        BaseSymbol* FindSymbol(const utl_ObjHdr &hd);
        BaseSymbol* FindSymbol(const char* name, UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE);
        BaseSymbol* FindSymbol(const hdr_index_type loc);
        BaseSymbol* FindSymbol(const hdr_index_type loc, UTL::OBJECT_TYPE type);
    
                        // Handle checking code
                        // This code enforces:
                        // 'get' objects have valid BaseSymbols,
                        // 'get' objects aren't used before initialization is done,
                        // types on typelocked/non-basic objects with their BaseSymbol's,
                        // and for the non-const version, updates the handle Type with the BaseSymbol type if
                        // not typelocked
                        
                        // Constructor CheckHandle
        bool CheckHandle_Constructor(
            Object & obj,
            const UTL::OBJECT_TYPE objType
        );
        bool CheckHandle_Constructor(
            Object & obj
        );
                        // Copy constructor CheckHandle
        bool CheckHandle_Constructor(
            Object &from,
            const UTL::OBJECT_TYPE fromType,
            const Object &to
        );
        bool CheckHandle_Constructor(
            Object &from,
            const Object &to
        );
                        // Assignment CheckHandle
        bool CheckHandle_Assignment(
            Object &from,
            const UTL::OBJECT_TYPE fromType,
            const Object &to
        );
        bool CheckHandle_Assignment(
            Object &from,
            const Object &to
        );
                        // Assignment CheckHandle (to String, Char, or UTL_VOID)
        bool CheckHandle_Assignment(
            Object &from,
            const UTL::OBJECT_TYPE fromType
        );
        bool CheckHandle_Assignment(
            Object &from
        );
                        // Const Method CheckHandle
        bool CheckHandle_Method(
            const Object & obj,
            const UTL::OBJECT_TYPE objType,
            bool the_error = true
        );
        bool CheckHandle_Method(
            const Object & obj,
            bool the_error = true
        );
                        // Non-const Method CheckHandle
        bool CheckHandle_Method(
            Object & obj,
            const UTL::OBJECT_TYPE objType,
            bool the_error = true
        );
        bool CheckHandle_Method(
            Object & obj,
            bool the_error = true
        );


    
                        // The following two methods set the PtrIndex and Type for the passed in handle
        utl_ObjHdr SetupGetHandle(UTL::hdr_handle &HD, const char* name);
        utl_ObjHdr SetupGetHandle(utl_ObjHdr &hd, const char* name);

        utl_ObjHdr SetupCreateHandle( utl_ObjHdr& hd, const char* name,
                                      ev_type the_ev_type = EV_NOTHING );
    
        void DebugDump( std::ostream& os ) const;

    protected:
        utl_ObjectAccessor();  // inline
    
    private:
                        // Internal create assumes no entry exists
        hdr_index_type LookupRCreateIndex(const char* name);

		std::unordered_map<std::string, hdr_index_type> utl_ObjectRefMap;
		std::vector<std::string>                          utl_ObjectRefNames;
		std::vector<const char*>                     utl_ObjectRefNamesConstChar;
		std::vector<UTL::OBJECT_TYPE>                     utl_ObjectRefTypes;
		std::vector<ev_type>                         utl_ObjectRefEvTypes;
		std::vector<bool>                            utl_ObjectRefRemoves;
		std::vector<bool>                            utl_ObjectRefCreates;
		std::vector<unsigned>                        utl_ObjectRefLocalNumRefs;
        UTLObjectRefArray*                      utl_shmObjectRefArray;

        static utl_ObjectAccessor               my_objectAccessor;

        bool checkHandle( const hdr_index_type the_loc,
                          const UTL::OBJECT_TYPE    the_type,
                          utl_ObjHdr*          the_hd,
                          bool                 the_error  = true,
                          bool                 the_assign = true );
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
inline utl_ObjectAccessor::utl_ObjectAccessor()
   : utl_ObjectRefMap(),
     utl_ObjectRefNames(),
     utl_ObjectRefNamesConstChar(),
     utl_ObjectRefTypes(),
     utl_ObjectRefEvTypes(),
     utl_ObjectRefRemoves(),
     utl_ObjectRefCreates(),
     utl_ObjectRefLocalNumRefs(),
     utl_shmObjectRefArray( NULL )
{
    utl_ObjectRefMap["UTL_VOID"] = 0;
    utl_ObjectRefNames.push_back("UTL_VOID"); // UTL_VOID entry
    utl_ObjectRefNamesConstChar.push_back(utl_ObjectRefNames[0].c_str());
    utl_ObjectRefTypes.push_back(UTL::OBJ_NO_TYPE);
    utl_ObjectRefEvTypes.push_back(EV_NOTHING);
    utl_ObjectRefRemoves.push_back( false );
    utl_ObjectRefCreates.push_back( false );
    utl_ObjectRefLocalNumRefs.push_back( 0 );
}

//------------------------------------------------------------------------------
inline bool utl_ObjectAccessor::InitDone() const
{
    return bool( utl_shmObjectRefArray );
}

//------------------------------------------------------------------------------
inline const utl_ObjHdr &utl_ObjectAccessor::GetHdr(const Object & ot)
{
    return *((const utl_ObjHdr *)&ot);
}

//------------------------------------------------------------------------------
inline utl_ObjHdr &utl_ObjectAccessor::GetHdr(Object & ot)
{
    return *((utl_ObjHdr *)&ot);
}

//------------------------------------------------------------------------------
inline BaseSymbol* utl_ObjectAccessor::GetSymbol(const utl_ObjHdr &hd)
{
    return GetSymbol(hd.EO.PtrIndex, UTL::OBJ_NO_TYPE );
}

//------------------------------------------------------------------------------
inline BaseSymbol* utl_ObjectAccessor::GetSymbol(const Object &ot)
{
    return GetSymbol((*((const utl_ObjHdr *)&ot)).EO.PtrIndex, UTL::OBJ_NO_TYPE );
}

//------------------------------------------------------------------------------
inline BaseSymbol* utl_ObjectAccessor::GetSymbol(const hdr_index_type loc)
{
    return GetSymbol(loc, UTL::OBJ_NO_TYPE );
}

//------------------------------------------------------------------------------
inline utl_ObjHdr utl_ObjectAccessor::SetupFindHandle(utl_ObjHdr &hd, const char* name)
{
    if (name != NULL && name[0] != '\0')
    {
       hd.EO.PtrIndex = FindIndex(name,hd.EO.Type);

      if( utl_ObjectRefLocalNumRefs.size() <= hd.EO.PtrIndex )
         utl_ObjectRefLocalNumRefs.resize( hd.EO.PtrIndex + 1, false );

      if( utl_ObjectRefCreates.size() <= hd.EO.PtrIndex )
         utl_ObjectRefCreates.resize( hd.EO.PtrIndex + 1, false );

       if( utl_ObjectRefCreates[hd.EO.PtrIndex] ) hd.EO.IsCreate = true;
       if( hd.EO.IsCreate ) utl_ObjectRefLocalNumRefs[hd.EO.PtrIndex] += 1;
    }
    return hd;
}

//------------------------------------------------------------------------------
inline BaseSymbol* utl_ObjectAccessor::FindSymbol(const utl_ObjHdr &hd)
{
    return FindSymbol(hd.EO.PtrIndex);
}

//------------------------------------------------------------------------------
inline BaseSymbol* utl_ObjectAccessor::FindSymbol(const hdr_index_type loc)
{
    return FindSymbol( loc, UTL::OBJ_NO_TYPE );
}

//------------------------------------------------------------------------------
// Constructor CheckHandle
// Always a Get
inline bool utl_ObjectAccessor::CheckHandle_Constructor(Object & obj,const UTL::OBJECT_TYPE objType)
{
    utl_ObjHdr &hd = GetHdr(obj);

    if( !hd.LO.IsLocal && ( hd.EO.PtrIndex > 0 ))
    {
       if( hd.EO.IsCreate ) utl_ObjectRefLocalNumRefs[hd.EO.PtrIndex] += 1;

       if( utl_shmObjectRefArray )
          return checkHandle( hd.EO.PtrIndex, objType, &hd );
       return true; // it is valid, but shmObjectRef has not yet initialized
    }

    return false;
}
inline bool utl_ObjectAccessor::CheckHandle_Constructor(Object & obj)
{
    utl_ObjHdr &hd = GetHdr(obj);
    return CheckHandle_Constructor(obj,hd.EO.Type);
}
//------------------------------------------------------------------------------
// Copy constructor CheckHandle
inline bool utl_ObjectAccessor::CheckHandle_Constructor(Object &from,const UTL::OBJECT_TYPE fromType,const Object &to)
{
    utl_ObjHdr &hd = GetHdr(from);
    const utl_ObjHdr &ohd = GetHdr(to);
    const hdr_index_type loc = ohd.EO.PtrIndex;

    if ((hd.LO.IsLocal == false) &&
        (loc > 0))
    {
        if( ohd.EO.IsCreate ) utl_ObjectRefLocalNumRefs[loc] += 1;

        if( utl_shmObjectRefArray )
        {
            if( checkHandle( loc, fromType, &hd, !ohd.EO.IsFind ))
            {
                hd.EO.PtrIndex = loc;
                return true;
            }
            return false;
        }

        if (ohd.EO.IsFind == false)
        {
            if ((hd.EO.TypeUL == false || hd.EO.IsBasic == false) &&
                     (fromType != ohd.EO.Type))
            {
                hd.EO.PtrIndex = 0;
                if( ohd.EO.IsCreate ) utl_ObjectRefLocalNumRefs[loc] -= 1;
                // Help! Types don't match
                utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Object type mismatch");
            }
        }
    }
    return false;
}
inline bool utl_ObjectAccessor::CheckHandle_Constructor(Object &from,const Object &to)
{
    utl_ObjHdr &hd = GetHdr(from);
    return CheckHandle_Constructor(from,hd.EO.Type,to);
}
//------------------------------------------------------------------------------
// Assignment CheckHandle
inline bool utl_ObjectAccessor::CheckHandle_Assignment(Object &from,const UTL::OBJECT_TYPE fromType,const Object &to)
{
    // Assignment needs to check and throw the same as the copy constructor
    return CheckHandle_Constructor(from,fromType,to);
}
inline bool utl_ObjectAccessor::CheckHandle_Assignment(Object &from,const Object &to)
{
    utl_ObjHdr &hd = GetHdr(from);
    return CheckHandle_Constructor(from,hd.EO.Type,to);
}
//------------------------------------------------------------------------------
// Assignment CheckHandle (to char*, StringS, UTL_VOID)
// This type of assignment will always be a Get
inline bool utl_ObjectAccessor::CheckHandle_Assignment(Object &from,const UTL::OBJECT_TYPE fromType)
{
    utl_ObjHdr &hd = GetHdr(from);
    const hdr_index_type loc = hd.EO.PtrIndex;

    if ((hd.LO.IsLocal == false) &&
        (loc > 0))
    {
       if( hd.EO.IsCreate ) utl_ObjectRefLocalNumRefs[loc] += 1;

        if( utl_shmObjectRefArray ) return checkHandle( loc, fromType, &hd );
        return true;
    }
    return false;
}
inline bool utl_ObjectAccessor::CheckHandle_Assignment(Object &from)
{
    utl_ObjHdr &hd = GetHdr(from);
    return CheckHandle_Assignment(from,hd.EO.Type);
}
//------------------------------------------------------------------------------
// Const Method CheckHandle
inline bool utl_ObjectAccessor::CheckHandle_Method(const Object & obj,const UTL::OBJECT_TYPE objType, bool the_error)
{
    const utl_ObjHdr &hd = GetHdr(obj);
    const hdr_index_type loc = hd.EO.PtrIndex;

    if ((hd.LO.IsLocal == false) &&
        (loc > 0))
    {
        const bool IsFind = hd.EO.IsFind;
        if( !utl_shmObjectRefArray )
        {
                // Can not call methods on Get objects before InitDone
                // Help! Invalid object
           if( !IsFind && the_error )
             utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");

        // If init isn't done we don't know if the object is valid and can't do a lookup
        // so return false
           return false;
        }

        return checkHandle( loc, objType, ( utl_ObjHdr* )&hd, !IsFind && the_error );
    }
    return false;
}
inline bool utl_ObjectAccessor::CheckHandle_Method(const Object & obj, bool the_error)
{
    const utl_ObjHdr &hd = GetHdr(obj);
    return CheckHandle_Method(obj,hd.EO.Type, the_error);
}
//------------------------------------------------------------------------------
// Non-const Method CheckHandle
inline bool utl_ObjectAccessor::CheckHandle_Method(Object & obj,const UTL::OBJECT_TYPE objType, bool the_error)
{
    utl_ObjHdr &hd = GetHdr(obj);
    const hdr_index_type loc = hd.EO.PtrIndex;
    if ((hd.LO.IsLocal == false) &&
        (loc > 0))
    {
        const bool IsFind = hd.EO.IsFind;
        if( !utl_shmObjectRefArray )
        {
            if( !IsFind )
            {
                // Can not call a method on a Get object before init is done
                // HELP! Need invalid call exception
                hd.EO.PtrIndex = 0;
                if (the_error)
                    utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");
            }
            return false;
        }

        return checkHandle( loc, objType, &hd, !IsFind && the_error );
    }
    return false;
}
inline bool utl_ObjectAccessor::CheckHandle_Method(Object & obj, bool the_error)
{
    utl_ObjHdr &hd = GetHdr(obj);
    return CheckHandle_Method(obj,hd.EO.Type,the_error);
}
//------------------------------------------------------------------------------
inline utl_ObjHdr utl_ObjectAccessor::SetupGetHandle(UTL::hdr_handle &HD, const char* name)
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    return SetupGetHandle( hd, name );
}

//------------------------------------------------------------------------------
inline utl_ObjHdr utl_ObjectAccessor::SetupGetHandle(utl_ObjHdr &hd, const char* name)
{
    if (name != NULL && name[0] != '\0')
    {
        const UTL::OBJECT_TYPE type = hd.EO.Type;
        hd.EO.PtrIndex = GetIndex(name,type);

        if( utl_ObjectRefCreates.size() <= hd.EO.PtrIndex )
            utl_ObjectRefCreates.resize( hd.EO.PtrIndex + 1, false );

        hd.EO.IsCreate = utl_ObjectRefCreates[hd.EO.PtrIndex];

        if (!hd.EO.PtrIndex)
            return hd;

        if( hd.EO.IsCreate ) utl_ObjectRefLocalNumRefs[hd.EO.PtrIndex] += 1;
        if (InitDone())
        {
            const UTL::OBJECT_TYPE ot = GetType(hd.EO.PtrIndex);
            if (type == UTL::OBJ_NO_TYPE || hd.EO.TypeUL == true)
            {
                hd.EO.Type = ot;
            }
            else if (type != ot)
            {
                if( hd.EO.IsCreate ) utl_ObjectRefLocalNumRefs[hd.EO.PtrIndex] -= 1;
                hd.EO.PtrIndex = 0;
                utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Object type mismatch");
            }
        }
    }
    return hd;
}

//------------------------------------------------------------------------------
inline hdr_index_type utl_ObjectAccessor::LookupRCreateIndex(const char* name)
{
    hdr_index_type loc = 0;
	auto it = utl_ObjectRefMap.find(name);

    if (it != utl_ObjectRefMap.end())
    {
        loc = it->second;
    }
    else
    {
       loc = utl_ObjectRefNames.size();
       utl_ObjectRefNames.push_back(name); // UTL_VOID entry
       const char* cstr = utl_ObjectRefNames[loc].c_str();
       utl_ObjectRefNamesConstChar.push_back(cstr);
       utl_ObjectRefTypes.push_back(UTL::OBJ_NO_TYPE);     
       utl_ObjectRefEvTypes.push_back(EV_NOTHING);
       utl_ObjectRefRemoves.push_back( false );
       utl_ObjectRefCreates.push_back( false );
       utl_ObjectRefLocalNumRefs.push_back( 0 );
       utl_ObjectRefMap[ cstr ] = loc;
    }
    return loc;
}

}

#endif // UTL_OBJECTACCESSOR_H
