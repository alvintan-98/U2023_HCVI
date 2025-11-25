////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      HPObj4Shm.hxx
// Created:     Apr 29, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/29       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/HPObj4Shm.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(HPOBJ4SHM_HXX)
#define HPOBJ4SHM_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <HP_Object.hxx>
// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class BaseSymbol;
class HPObj4Shm : public HP_ObjectNode
{
   public:
      HPObj4Shm( void )
         : HP_ObjectNode(),
           my_sharedObject(NULL)
      {}
    HPObj4Shm(const HP_ObjectNode& other)
    : HP_ObjectNode(other)
    , my_sharedObject(NULL)
    {}

      ~HPObj4Shm( void );

      void SetObjectPointer(BaseSymbol *obj);
      BaseSymbol *GetObjectPointer() { return my_sharedObject; }
      const BaseSymbol *GetObjectPointer() const { return my_sharedObject; }

   private:
      BaseSymbol* my_sharedObject;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************
std::ostream& operator<<( std::ostream& os, const HPObj4Shm& the_node );
std::ostream& operator<<( std::ostream& os, const HPObj4Shm* the_node );

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // HPOBJ4SHM_HXX
