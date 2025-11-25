////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      utl_ObjectAccessor.cpp
// Created:     Jun 27, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/27/07       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <sstream>
#include <functional>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <symtab.hxx>
#include <UTLObjectAccess.hxx>

#include <BaseObjSupport.h>

#include <boost/static_assert.hpp>
#include <boost/type_traits/extent.hpp>

using namespace UTL;
using namespace std;

// CLASS DECLARATION ***********************************************************

// CONSTANT DECLARATION ********************************************************
// NOTE: When there are two object types, the first one listed should be the master
// of what we are calling a group type. In the only case we have at present, the
// PatternSetup object accessor, it is the EVO_PatSetup object that is the master.
ObjectNEVTypeName utl_ObjectTable[] = 
{
   { OBJ_NO_TYPE,               { EV_NOTHING, EV_END_TYPES },               "No Type"          },
            // Context objects
   { OBJ_ADAPTERBOARD,          { EV_LOADBOARD, EV_END_TYPES },             "Adapterboard"     },
   { OBJ_PINTYPE,               { EV_PIN_TYPE, EV_END_TYPES },              "PinType"          },
   { OBJ_BIN,                   { EV_BIN, EV_END_TYPES },                   "Bin"              },
   { OBJ_BINMAP,                { EV_BIN_MAP, EV_END_TYPES },               "BinMap"           },
   { OBJ_MASK,                  { EV_MASK, EV_END_TYPES },                  "Mask"             },
   { OBJ_PARAM,                 { EV_PARAM, EV_END_TYPES },                 "Parameter"        },
   { OBJ_SITES,                 { EV_NOTHING, EV_END_TYPES },               "Sites"            },
   { OBJ_SPEC,                  { EV_SPEC, EV_END_TYPES },                  "Spec"             },
   { OBJ_WAFER,                 { EV_WAFER_DESCRIPTOR, EV_END_TYPES },      "WaferMap"         },
            // enVision variable objects
   { OBJ_EXPR,                  { EV_NOTHING, EV_END_TYPES },               "Expression"       },
   { OBJ_LOG,                   { EV_LOG, EV_END_TYPES },                   "Log"              },
   { OBJ_OPVAR,                 { EV_TEST_OPTIONS, EV_END_TYPES },          "OpVar"            },
            // Test structure objects
   { OBJ_FLOW,                  { EV_NEW_FLOW, EV_END_TYPES },              "Flow"             },
   { OBJ_FLOW_NODE,             { EV_FLOWNODE, EV_END_TYPES },              "FlowNode"         },
   { OBJ_SUBFLOW,               { EV_SHARED_SUBFLOW, EV_END_TYPES },        "SubFlow"          },
   { OBJ_TEST,                  { EV_TESTGROUP, EV_CTESTGROUP },            "TestGroup"        },
   { OBJ_LEVELS,                { EV_LEVELS, EV_END_TYPES },                "Levels"           },
            // Variance objects
   { OBJ_AXIS,                  { EV_AXIS, EV_END_TYPES },                  "Axis"             },
   { OBJ_MARGIN,                { EV_MARGIN, EV_END_TYPES },                "Margin"           },
   { OBJ_SEARCH,                { EV_NOTHING, EV_END_TYPES },               "Search"           },
            // Digital objects
   { OBJ_BITMAP,                { EV_MEMORY_BITMAP, EV_END_TYPES },         "BitMap"           },
   { OBJ_MEMORY,                { EV_MEMORY_DESCRIPTOR, EV_END_TYPES },     "MemoryDescriptor" },
   { OBJ_PATTERN,               { EV_TI_PATTERN, EV_END_TYPES },            "Pattern"          },
   { OBJ_PATTERN_BURST,         { EV_NOTHING, EV_END_TYPES },               "PatternBurst"     }, // enVision PatternBurst local object
   { OBJ_PATTERN_SETUP,         { EV_PAT_SETUP, EV_END_TYPES },             "PatternSetup"     }, // enVision PatternSetup object
   { OBJ_WAVEFORMTABLE,         { EV_UWAVEFORM_TABLE, EV_END_TYPES },       "WaveformTable"    },
            // Global objects
   { OBJ_FUNCTION_CALL,         { EV_FUNCTION_CALL, EV_END_TYPES },         "FunctionCall"     },
   { OBJ_RUNTIME,               { EV_NOTHING, EV_END_TYPES },               "RunTimeCache"     }, // Runtime context object
   { OBJ_TESTPROG,              { EV_TEST_PROG, EV_END_TYPES },             "TestProgram"      }, // enVision Test Program object
   { OBJ_SYNCTABLE,             { EV_SYNC_REFERENCE, EV_END_TYPES },        "SyncTable"        }, // enVision SyncReference object
   { OBJ_SERMAP,                { EV_SERMAP, EV_END_TYPES },                "SerMap"           }, // UTL Serial Map object
   { OBJ_LIMIT_TABLE,           { EV_LIMIT_TABLE, EV_END_TYPES },           "LimitTable"       },
   { OBJ_LIMIT_STRUCT,          { EV_LIMIT_STRUCT, EV_END_TYPES },          "LimitStruct"      },

   { OBJ_DATAPLOT,              { EV_NOTHING, EV_END_TYPES },               "DataPlot"         },
   { OBJ_PLOTWS,                { EV_NOTHING, EV_END_TYPES },               "PlotWS"           },

   { OBJ_SHMOO,                 { EV_SHMOO, EV_END_TYPES },                 "Shmoo"            },

   { OBJ_DEVICE_SETUP,          { EV_DEVICE_SETUP, EV_END_TYPES},           "DeviceSetup"      },

   { OBJ_MAX_TYPE,              { EV_END_TYPES, EV_END_TYPES },             ""                 }
};



// Compile-time size check the array to make sure every OBJ_TYPE is in it
// !!NOTE!!  Also be sure to update /vobs/vars/include/VarMacros.h
BOOST_STATIC_ASSERT(boost::extent<__typeof__(utl_ObjectTable)>::value == (static_cast<size_t>(OBJ_MAX_TYPE) + 1));

// GLOBAL VARIABLE DECLARATION *************************************************
ev_type GetObjectEvTypeFrom( OBJECT_TYPE the_type, unsigned the_index = 0 );
ev_type getObjectEvTypeFrom( unsigned the_type, unsigned the_index = 0 );

// CLASS IMPLEMENTATION ********************************************************
unsigned getMaxEvTypePerObjectAccess()
{
   return MAX_EV_TYPE_PER_OBJECT_ACCESS;
}

//------------------------------------------------------------------------------

OBJECT_TYPE GetObjectTypeFrom( ev_type the_type )
{
   // Note: By starting this at 0, EV_NOTHING will correctly map to OBJ_NO_TYPE 
   // It originally started at 1, thinking that's where the types begin, but then
   // EV_NOTHING maps to OBJ_EXPR (or whatever is first in the table that does not
   // have an ev_type) and that is wrong.
   for( unsigned int ii = 0; ii < OBJ_MAX_TYPE; ++ii )
   {
      int jj = 0;
      do
      {
         if( the_type == utl_ObjectTable[ii].my_envision[jj] )
            return (( OBJECT_TYPE )ii );
         ++jj;
      }
      while( jj < MAX_EV_TYPE_PER_OBJECT_ACCESS );
   }
   return OBJ_NO_TYPE;
}

//------------------------------------------------------------------------------

const ObjectNEVTypeName & utl_GetObjectTypeStruct( OBJECT_TYPE the_type )
{
    if(( 0 <= the_type ) && ( the_type < OBJ_MAX_TYPE ))
        return utl_ObjectTable[the_type];
    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error");
    return utl_ObjectTable[SV_TYPE_NONE];
}

const ObjectNEVTypeName & utl_GetObjectTypeStruct( const char * the_name )
{
    for(int it = 0; it < OBJ_MAX_TYPE; ++it)
        if (strcmp(utl_ObjectTable[it].my_name,the_name) == 0)
            return utl_ObjectTable[it];

    return utl_ObjectTable[0];
}

const ObjectNEVTypeName & utl_GetObjectTypeStruct( ev_type the_type )
{
    return utl_GetObjectTypeStruct(GetObjectTypeFrom(the_type));
}

//------------------------------------------------------------------------------

const char* GetObjectTypeName( OBJECT_TYPE the_type )
{
   if(( 0 <= the_type ) && ( the_type < OBJ_MAX_TYPE ))
      return utl_ObjectTable[the_type].my_name;
   return "UTL_VOID";
}

//------------------------------------------------------------------------------
const char* getObjectTypeNameFrom( unsigned the_type )
{
   return GetObjectTypeName(( OBJECT_TYPE )the_type );
}

//------------------------------------------------------------------------------
ev_type GetObjectEvTypeFrom( OBJECT_TYPE the_type, unsigned the_index )
{
   if(( 0 <= the_type ) && ( the_type < OBJ_MAX_TYPE ) &&
      ( the_index < MAX_EV_TYPE_PER_OBJECT_ACCESS ))
      return utl_ObjectTable[the_type].my_envision[the_index];
   return EV_NOTHING;
}

//------------------------------------------------------------------------------
ev_type getObjectEvTypeFrom( unsigned the_type, unsigned the_index )
{
   return GetObjectEvTypeFrom(( OBJECT_TYPE ) the_type, the_index );
}

//------------------------------------------------------------------------------
unsigned getObjectTypeFrom( ev_type the_type )
{
   return(( unsigned )GetObjectTypeFrom( the_type ));
}

//==============================================================================
namespace UTL
{
utl_ObjectAccessor utl_ObjectAccessor::my_objectAccessor;

//------------------------------------------------------------------------------
bool utl_ObjectAccessor::ObjectHasTypeConflict(const char *name, UTL::OBJECT_TYPE type) const
{
   if( utl_shmObjectRefArray )
     return utl_shmObjectRefArray->objectHasTypeConflict(name, unsigned( type ));
   return false;
}

//------------------------------------------------------------------------------
void utl_ObjectAccessor::NotifyDelete(const char *name)
{
   if( utl_shmObjectRefArray )
      utl_shmObjectRefArray->notifyDelete( name );
   else
    if (name != NULL && name[0] != '\0')
    {
        auto it = utl_ObjectRefMap.find(name);

        if (it != utl_ObjectRefMap.end())
        {
            hdr_index_type loc = it->second;
            utl_ObjectRefTypes[loc] = OBJ_NO_TYPE;
            utl_ObjectRefEvTypes[loc] = EV_NOTHING;
        }
    }
}

//------------------------------------------------------------------------------
/*void utl_ObjectAccessor::RemoveObject( const char* the_name )
{
   if( utl_shmObjectRefArray )
      utl_shmObjectRefArray->remove( the_name );
}*/

//------------------------------------------------------------------------------
void utl_ObjectAccessor::RemoveObject( const utl_ObjHdr& the_hd,
                                       bool              the_destructor )
{
   if( !the_hd.EO.IsCreate ) return;

   hdr_index_type it = the_hd.EO.PtrIndex;
   if( utl_ObjectRefLocalNumRefs[it] > 0 ) utl_ObjectRefLocalNumRefs[it] -= 1;
   if( utl_ObjectRefLocalNumRefs[it] > 0 ) return;

   // So decrement the reference counting.  If it is not a temporary created,
   // the object is just out of scope, and user has not called "DeleteObject".
   if( the_destructor && !the_hd.EO.IsTemp ) return;

   if( utl_shmObjectRefArray )
   {
      utl_shmObjectRefArray->remove( it );
      utl_ObjectRefCreates[it] = false;
   }
   else
   {
      if( utl_ObjectRefRemoves.size() <= it )
         utl_ObjectRefRemoves.resize( it + 1, false );
      utl_ObjectRefRemoves[it] = true;
   }
}

//------------------------------------------------------------------------------
hdr_index_type utl_ObjectAccessor::GetIndex(const char* name, OBJECT_TYPE type)
{
    if( utl_shmObjectRefArray )
       return utl_shmObjectRefArray->getIndex( name, unsigned( type ));

    return LookupRCreateIndex( name );
}

//------------------------------------------------------------------------------
const char* utl_ObjectAccessor::GetName(const hdr_index_type it) const
{
    if( utl_shmObjectRefArray )
       return utl_shmObjectRefArray->getName( it );

    return utl_ObjectRefNamesConstChar[it];
}

//------------------------------------------------------------------------------
OBJECT_TYPE utl_ObjectAccessor::GetType(const hdr_index_type it)
{
    if( utl_shmObjectRefArray )
       return OBJECT_TYPE( utl_shmObjectRefArray->getType( it ));

    utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");
    return OBJ_NO_TYPE;
}

//------------------------------------------------------------------------------
OBJECT_TYPE utl_ObjectAccessor::GetType(const char* name)
{
    if( utl_shmObjectRefArray )
       return OBJECT_TYPE( utl_shmObjectRefArray->getType( name ));

    utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");
    return OBJ_NO_TYPE;
}

//------------------------------------------------------------------------------
BaseSymbol* utl_ObjectAccessor::GetSymbol(const char* name, OBJECT_TYPE type)
{
    if( utl_shmObjectRefArray )
       return utl_shmObjectRefArray->getObject( name, unsigned( type ));

    utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");
    return NULL;
}

//------------------------------------------------------------------------------
BaseSymbol* utl_ObjectAccessor::GetSymbol(const hdr_index_type loc, OBJECT_TYPE type)
{
    if( utl_shmObjectRefArray )
       return utl_shmObjectRefArray->getObject( loc );

    utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");
    return NULL;
}

//------------------------------------------------------------------------------
hdr_index_type utl_ObjectAccessor::FindIndex(const char* name, OBJECT_TYPE type)
{
    if( utl_shmObjectRefArray )
       return utl_shmObjectRefArray->findIndex( name, unsigned( type ));

    return LookupRCreateIndex( name );
}

//------------------------------------------------------------------------------
OBJECT_TYPE utl_ObjectAccessor::FindType(const hdr_index_type it)
{
    if( utl_shmObjectRefArray )
       return ( OBJECT_TYPE )utl_shmObjectRefArray->findType( it );

    return utl_ObjectRefTypes[it];
}

//------------------------------------------------------------------------------
OBJECT_TYPE utl_ObjectAccessor::FindType(const char* name)
{
    if( utl_shmObjectRefArray )
       return ( OBJECT_TYPE )utl_shmObjectRefArray->findType( name );

    hdr_index_type loc = LookupRCreateIndex( name );
    return utl_ObjectRefTypes[loc];
}

//------------------------------------------------------------------------------
BaseSymbol* utl_ObjectAccessor::FindSymbol(const char* name, OBJECT_TYPE type)
{
    if( utl_shmObjectRefArray )
       return utl_shmObjectRefArray->findObject( name, unsigned( type ));

    return NULL;
}

//------------------------------------------------------------------------------
BaseSymbol* utl_ObjectAccessor::FindSymbol(const hdr_index_type loc, OBJECT_TYPE type)
{
    if (loc == 0) return NULL;
    if( utl_shmObjectRefArray )
       return utl_shmObjectRefArray->findObject( loc, unsigned( type ));

    return NULL;
}

//------------------------------------------------------------------------------
bool utl_ObjectAccessor::checkHandle( const hdr_index_type the_loc,
                                      const OBJECT_TYPE    the_type,
                                      utl_ObjHdr*          the_hd,
                                      bool                 the_error,
                                      bool                 the_assign )
{
   if( !utl_shmObjectRefArray ) 
   {
      if( the_hd && the_assign )
      {
         utl_ObjectRefLocalNumRefs[the_loc] -= 1;
         the_hd->EO.PtrIndex = 0;
      }
      if( the_error )
          utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");
      return false;
   }

   // Have to check the refpointers here because
   // it's possible for a BaseSymbol to be deleted by enVision during runtime
   if( utl_shmObjectRefArray->findObject( the_loc ) == NULL )
   {
      if( the_hd && the_assign )
      {
         utl_ObjectRefLocalNumRefs[the_loc] -= 1;
         the_hd->EO.PtrIndex = 0;
      }
      // Help! Invalid symbol
      if( the_error )
    utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Object not found");
      return false;
   }

   if( the_hd == NULL ) return true;

   OBJECT_TYPE type = ( OBJECT_TYPE )utl_shmObjectRefArray->findType( the_loc );
   if(( !the_hd->EO.TypeUL || !the_hd->EO.IsBasic ) &&
      ( type != the_type ))
   {
      if( the_hd && the_assign )
      {
         utl_ObjectRefLocalNumRefs[the_loc] -= 1;
         the_hd->EO.PtrIndex = 0;
      }
      if( the_error )
         utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Object type mismatch");
      return false;
   }

   if( the_assign ) the_hd->EO.Type = type;
   return true;
}

//---------------------------------------------------------------------------
void utl_ObjectAccessor::SetInitDone( UTLObjectRefArray* the_array )
{
   if( !the_array ) return;

   utl_shmObjectRefArray = the_array;

   for( auto it = utl_ObjectRefMap.begin();
        it != utl_ObjectRefMap.end(); ++it )
   {
      const hdr_index_type index = it->second;
      utl_shmObjectRefArray->insertName( index, it->first.c_str(),
                                         unsigned( utl_ObjectRefTypes[index] ),
                                         utl_ObjectRefCreates[index],
                                         utl_ObjectRefRemoves[index],
                                         utl_ObjectRefEvTypes[index] );
      if( utl_ObjectRefRemoves[index] ) utl_ObjectRefCreates[index] = false;
   }

   utl_ObjectRefNamesConstChar.clear();
   utl_ObjectRefMap.clear();
   utl_ObjectRefNames.clear();
   utl_ObjectRefTypes.clear();
   utl_ObjectRefEvTypes.clear();
   utl_ObjectRefRemoves.clear();
}

//---------------------------------------------------------------------------
   utl_ObjHdr utl_ObjectAccessor::SetupCreateHandle( utl_ObjHdr& the_hd,
                                                     const char* the_name,
                                                     ev_type     the_ev_type )
{
   static unsigned currentUTLTemp = 0;
   std::string name( the_name ? the_name : "" );

   the_hd.EO.IsCreate = true;

   if(( the_name == NULL ) || ( the_name[0] == '\x0' ))
   {
      name  = ANONYMOUS_PREFIX;
      name += "__UTL_";
      name += ev_GetTypeStr( GetObjectEvTypeFrom( the_hd.EO.Type ));
      stringstream temp;
      temp << ++currentUTLTemp;
      name += "_" + temp.str();
      the_hd.EO.IsTemp = true;
   }

   if( utl_shmObjectRefArray )
      the_hd.EO.PtrIndex = utl_shmObjectRefArray->createObject( name.c_str(),
                                                                ( unsigned )the_hd.EO.Type,
                                                                the_ev_type );
   else
   {
      the_hd.EO.PtrIndex = FindIndex( name.c_str(), the_hd.EO.Type );
      if( the_hd.EO.Type != OBJ_NO_TYPE )
      {
         utl_ObjectRefTypes[the_hd.EO.PtrIndex] = the_hd.EO.Type;
         utl_ObjectRefEvTypes[the_hd.EO.PtrIndex] = the_ev_type;
      }

      if( the_hd.EO.PtrIndex > 0 )
      {
         if( utl_ObjectRefRemoves.size() <= the_hd.EO.PtrIndex )
            utl_ObjectRefRemoves.resize( the_hd.EO.PtrIndex + 1, false );
         utl_ObjectRefRemoves[the_hd.EO.PtrIndex] = false;
      }
   }

   if( the_hd.EO.PtrIndex > 0 )
   {
      if( utl_ObjectRefLocalNumRefs.size() <= the_hd.EO.PtrIndex )
         utl_ObjectRefLocalNumRefs.resize( the_hd.EO.PtrIndex + 1, false );
      utl_ObjectRefLocalNumRefs[the_hd.EO.PtrIndex] = 1;

      if( utl_ObjectRefCreates.size() <= the_hd.EO.PtrIndex )
         utl_ObjectRefCreates.resize( the_hd.EO.PtrIndex + 1, false );
      utl_ObjectRefCreates[the_hd.EO.PtrIndex] = true;
   }

   return the_hd;
}

//---------------------------------------------------------------------------
void utl_ObjectAccessor::DebugDump( ostream& os ) const
{
   unsigned numMap = utl_ObjectRefMap.size();
   unsigned numRef = utl_ObjectRefLocalNumRefs.size();
   if( numMap )
   {
      os << "utl_ObjectRefNames:      " << setw( 3 ) << utl_ObjectRefNames.size() << endl
         << "utl_ObjectRefNamesConst: " << setw( 3 ) << utl_ObjectRefNamesConstChar.size() << endl
         << "utl_ObjectRefMap:        " << setw( 3 ) << numMap << endl
         << "utl_ObjectRefRemoves:    " << setw( 3 ) << utl_ObjectRefRemoves.size() << endl
         << "utl_ObjectRefCreates:    " << setw( 3 ) << utl_ObjectRefCreates.size() << endl
         << "utl_ObjectRefLocalNumRef:" << setw( 3 ) << numRef << endl;

      os.setf( ios::left );
      os << setw( 3 ) << "" << "  [POS,RC,  ] "
         << setw( 30 ) << "MapName"    << " "
         << setw( 18 ) << "Types"      << " "
         << setw( 20 ) << "EvTypes"    << " "
         << setw( 30 ) << "Names"      << " "
         << setw( 30 ) << "NamesConst"
         << endl;
      os.unsetf( ios::left );

      unsigned index = 1;
      for( auto it = utl_ObjectRefMap.begin();
           it != utl_ObjectRefMap.end(); ++it, ++index )
      {
         os << setw(  3 ) << index << ") [" << setw( 3 ) << it->second << ","
            << ( utl_ObjectRefRemoves[it->second] ? "R" : " " )
            << ( utl_ObjectRefCreates[it->second] ? "C" : " " ) << ","
            << setw(  2 ) << utl_ObjectRefLocalNumRefs[it->second] << "] ";
         os.setf( ios::left );
         const char* evTypeName = ev_GetTypeStr( utl_ObjectRefEvTypes[it->second] );
         os << setw( 30 ) << it->first << " "
            << setw( 18 ) << GetObjectTypeName( utl_ObjectRefTypes[it->second] ) << " "
            << setw( 20 ) << ( evTypeName && evTypeName[0] ? evTypeName : "No EvType" ) << " "
            << setw( 30 ) << utl_ObjectRefNames[it->second] << " "
            << setw( 30 ) << utl_ObjectRefNamesConstChar[it->second] << " "
            << endl;
         os.unsetf( ios::left );
      }
      os << endl;
   }
   else
   {
      os << "utl_ObjectRefLocalNumRef:" << setw( 3 ) << numRef << " -> ";
      for( unsigned ii = 0; ii < numRef; ++ii )
         if( utl_ObjectRefLocalNumRefs[ii] )
            os << "[" << setw( 3 ) << ii << ","
               << setw( 3 ) << utl_ObjectRefLocalNumRefs[ii] << "] ";
      os << endl;
   }

   if( utl_shmObjectRefArray ) utl_shmObjectRefArray->DebugDump( os );
}
}


//------------------------------------------------------------------------------
void updateUTLObjectAccessor( UTLObjectRefArray* the_array )
{
  static bool init = false;
  if (init) return;
  init = true;
  utl_ObjectAccessor::instance().SetInitDone( the_array );
  void updateUTLExpression();
  updateUTLExpression();
}

//==============================================================================

