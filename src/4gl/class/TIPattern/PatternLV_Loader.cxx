//
//  History
//
//    11-05-97  vas  Revised for Delta NT (SPR LTXtr13916)
//    11-06-97  vas  Revised for Delta NT (SPR LTXtr13916)
//    12-09-97  vas  Revised version (SPR LTXtr13916)
//    03-10-98  vas  Revised to incrementally load "dirty pins" (SPR LTXtr15271)
//    03-13-98  vas  Revision for load only pins that have been modified (SPR LTXtr15271)
//    02-14-98  glt  Removed D50 support, added initial support for VX500
//    04-25-00  vas  Revised for VX500 new pattern load ETICs (SPR LTXun10606)
//    06-14-00  vas  Revised ETIC function names from 250 to x2 (SPR LTXun10606)
//    12-16-02  vas  Revised for pin expansion above 1024 (SPR LTXun23525)

#include <unistd.h>

#include <alloca.h>

#include <PatSetup.hxx>

#ifndef EVITERATOR_HXX
#endif



/* ***************************************************************************** */

boolean PatternLV::
ResolveUIRefs (std::vector<PatternLV*> &PatSet, const char* ThreadName, bool displayErrors) const
{
    boolean status = TRUE;

    MicroInstRefTable *RefTable = ReferenceTablePtr.dref ();
    if (RefTable != NULL)
	status = RefTable -> ResolveRefs (PatSet, (PatternLV *) this, ThreadName, displayErrors);
    return status;
}








