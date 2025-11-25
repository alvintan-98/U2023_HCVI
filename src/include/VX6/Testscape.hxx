//******************************************************************************
//
//  Module : Testscape.hxx
//  Purpose: Header file for Testscape
//
//******************************************************************************

#if !defined(_TESTSCAPE_HXX_)
#define _TESTSCAPE_HXX_

// IMPORT LIBRARIES ************************************************************

#include "vx6DiagTestObjectBase.hxx"


// CLASS DECLARATION ***********************************************************


class Testscape: public Vx6DiagTestObjectBase
{
public:
  char                   DiagName[255];
  int                    result;
  char                   ck_path[2048];
  char*                  ltxhome;

  Testscape(Vx6DiagContext& pwtctx);
 ~Testscape();

  virtual void ExecuteTest( void ) {};
  void getwrapper();
  };


#endif

