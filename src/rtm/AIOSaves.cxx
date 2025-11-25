//*******************************************************************************
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Module: AIOSaves.cxx
//
// Description: This file is intended as a kludge. I resolves the virtual save 
//              methods for the library. However, they should never be called. 
//              The real routines are in $ms/4gl_tools/ObjectProcessor as part
//              of the ObjectProcess process. Those routines should only be
//              called from that process. 
//
// History
//
//      Date         Name         Description
//    
//      05-19-95     Jerry Yeung  add EVO_WaferDescriptor
//      11/12/99     TSM          LTXtr0768: Default declaration for method 
//                                    EVO_Hardware:: Save__vtl(FILE *, int)
//      08/31/06     JT           Rename Decision Table to Limit Table
//
//**************************************************************************

//#include <Flow.hxx>
#include <Plot.hxx>
#include <EVO_Search.hxx>
#include <PatternGroup.hxx>
//#include <EVO_ExprVariance.hxx>


                   // SPR LTXtr07658 - TSM (11/12/99).

void BaseStatusObj::
Save(FILE *file, int indent)
{
    SetVPtr();
    Save__vtl(file,indent);
}

void BaseStatusObj::
Save__vtl(FILE *, int)
{
}

void BaseSymbol::SaveAsUnison__vtl( FILE* file, int indent )
{
   Save( file, indent );
}

boolean BaseSymbol::ParseAndLoad( void )
{
   return BaseStatusObj::ParseAndLoad();
} // BaseSymbol::ParseAndLoad */

boolean BaseStatusObj::ParseAndLoad__vtl( void )
{
   return FALSE;
}

boolean BaseSymbol::ParseAndLoad__vtl( void )
{
   EV_ASSERT2( FALSE, "Illegal call to ParseAndLoad virtual function on %s of %s",
               EV_NS( Id() ), EV_NS( ev_GetTypeStr( GetType() )));
   return FALSE;
} // BaseSymbol::ParseAndLoad__vtl */

boolean BaseSymbol::ImportCSVFile( void ) { return BaseStatusObj::ImportCSVFile(); }
boolean BaseSymbol::ExportCSVFile( void ) { return BaseStatusObj::ExportCSVFile(); }
boolean BaseStatusObj::ImportCSVFile__vtl( void ) { return FALSE; }
boolean BaseStatusObj::ExportCSVFile__vtl( void ) { return FALSE; }
boolean BaseSymbol::ImportCSVFile__vtl( void ) { return FALSE; }
boolean BaseSymbol::ExportCSVFile__vtl( void ) { return FALSE; }

// void Flow::
// Save__vtl(FILE *, int)
// {
// 	EV_ASSERT1(FALSE, "Illegal call to save virtual function from library on %s",Id());
// }

#if LEGACY_ASCII
void EVO_Search::
Save__vtl(FILE *, int)
{} // Empty because ObjectProcessor will never save this.


void EVO_WFTable::
Save__vtl(FILE *, int)
{
    EV_ASSERT1(FALSE, "Illegal call to save virtual function from library on %s",Id());
}


void EVP_PatternGroup::
Save__vtl(FILE *, int)
{
    EV_ASSERT1(FALSE, "Illegal call to save virtual function from library on %s",Id());
}
#endif

void EVO_SignalHeader::
Save__vtl(FILE *, int)
{
    EV_ASSERT1(FALSE, "Illegal call to save virtual function from library on %s",Id());
}

void EVET_Block::SaveMethodArgs( FILE*, int ) const
{}

void EVET_Block::SaveEachMethodArgs( int, FILE*, int ) const
{}

void EVET_Block::SaveEachMethodArgs( int, FILE*, const Expr*, int, int ) const 
{}

void EVET_Block::SaveEachMethodArgs( int, FILE*, const EV_TAMidParam*, int, int ) const 
{}

void EVET_Block::SaveEachMethodArgs( int, FILE*, const BaseSymbol*, int, int ) const 
{}


#include <PatternDebug.hxx>

boolean EVO_PatternDebug::
ParseAndLoad__vtl( void )
{
   // Is here just in case, wrapper is not used.
   return FALSE;
} // EVO_PatternDebug::ParseAndLoad__vtl */




//------------------------------------------------------------------------------
boolean EVO_MSD::
ParseAndLoad__vtl ()
{
    // Implement part for the loading, all the info from yacc has been parsed
    return TRUE;
} // EVO_MSD::ParseAndLoad__vtl */


//------------------------------------------------------------------------------
// diana: Auto-generated on Nov 29, 2005 under stream diana_PMOS_105201


#if LEGACY_ASCII
void EVO_Plot::
Save__vtl(FILE *, int)
{
    EV_ASSERT1(FALSE, "Illegal call to save virtual function from library on %s",Id());
}
#endif

