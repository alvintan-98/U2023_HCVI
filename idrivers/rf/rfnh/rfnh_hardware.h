#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include <string>

  struct	BoardPartInfo
  {
	  unsigned	short	pfx;
	  unsigned	short	id;
	  unsigned	short	var;
	  unsigned	short	rev;
	  unsigned int	serNum;
  };

namespace UTL
{
  /**************************************************
   * class RFNH_HARDWARE
   **************************************************/
  class RFNH_HARDWARE
  {
  public:
    // constructor
    RFNH_HARDWARE();

    // destructor
    ~RFNH_HARDWARE();
    
    // initialize hardware
    void Initialize(bool power_up = false);

    // add hardware to list
    void AddHardware(std::string name, const unsigned short slot, const BoardPartInfo boardInfo, unsigned int address = 0);

    void LoadCalFactors(void);      
   };
}
