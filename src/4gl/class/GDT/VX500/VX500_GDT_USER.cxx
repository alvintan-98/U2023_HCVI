///////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val  Greene (val)
// Module:      DNT_GDT_USER.cxx
// Created:     Monday September 18, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/17/06       Initial implementation, val_PMOS_109143
//              09/18/06       tester specific implementation, val_PMOS_109143
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************


#if !defined(TPA)
#include <TestProg_TRIL.hxx>
#include <contextStack.hxx>
#endif
#ifndef GHOST_EXEC_HXX
#include <GhostExec.hxx>
#endif
#ifndef EV_BUFF_HXX
#include <EV_Buf.hxx>
#endif
#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif
#ifndef PINGROUPEXPR_HXX
#include <PinGroupExpr.hxx>
#endif
#ifndef DEVICE_HXX
#include <Device.hxx>
#endif
#ifndef EVO_GDT_HXX
#include <EVO_GDT.hxx>
#endif
#ifndef GDT_EXAMPLE_HXX
#include <GDT_Example.hxx>
#endif
 

 
// move data around 
#if PHASE_EXEC_LIB

EVD_GDTInstrument *EV_GDTCore::ExecInitializeInstrument()
{
  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::ExecInitializeInstrument() type = %d aka %s", 
			 m_type, GetTypeName());
  
  EVD_GDTInstrument *pointer(EVD_GdtManager::Reference().getGdt( m_type ));

  //some classes of GDTs are built on demand
  if ( pointer == NULL )
    {
      switch ( m_type ) // ie EVD_GDT_TYPE
	{
	case EVD_GDT_EXAMPLE :
	  pointer = new ExampleInstrument ();
	  break; 
	case EVD_GDT_EXAMPLE1 :
	  pointer = new ExampleInstrument1 ();
	  break; 
	}
    }
  
  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::ExecInitializeInstrument() got [%d] = 0x%X ",
			 m_type, pointer );
  
  if (pointer)
    {
      if ( pointer->num_properties() == 0      // it has no contents, has it not been  
	   && pointer->num_operations() == 0   // initialized yet?
	   && pointer->num_links() == 0 )
	{
	  TR_DEBUG0( GDT, BIT_8, 0, "EV_GDTCore::ExecInitializeInstrument() do Initialize()" );
	  pointer->Initialize(); // call gdt initialize to create content
	}
    }
  
  TR_DEBUG1( GDT, BIT_8, 0, "EV_GDTCore::ExecInitializeInstrument() done with 0x%X ", pointer );
  return pointer;
}

#endif
