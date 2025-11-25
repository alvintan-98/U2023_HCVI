#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/** @file
    @brief PSM Application Library */


#include "Unison.h"

/// A name space to differentiate between vendors
namespace LTXC {

  /// PSM driver API set
  enum PSM_ConnectMode_ENUM {
      PSM_Disconnected,  // Only used for Get return.
      PSM_DirectConnect, 
      PSM_Attenuate
  };
  typedef EnumS<PSM_ConnectMode_ENUM>   PSM_ConnectModeS;
  typedef EnumM<PSM_ConnectMode_ENUM>   PSM_ConnectModeM;
  typedef EnumM1D<PSM_ConnectMode_ENUM> PSM_ConnectModeM1D;
  class Psm
  {
  public:
    /** @addtogroup PSMSoftware
    @{ 
    The PSM is controlled using APIs. 

    To use these APIs in an ApplicationLibrary, 
    -# The ApplicationLibrary object needs to set the include path to include the directory containing the header file: <br>
    /opt/unison_addons/psm/<OS name, e.g. U5.1.0>/<revision, e.g. "Rev1" or "latest">/$ARCH_NAME/plugin/include
    -# The ApplicationLibrary source code needs to have "#include <Psm.h>"
    
    To stay locked to a specific version of the plugin as newer versions get installed, the 
    TestTool > Services > Set Qualified OS menu can be used to select the current OS as the one to 
    be used when loading the program from the Launcher.
    */     

    /** @par Synopsis
    
        - PSM.Initialize()
    
        @par Description
        
        This is utilized to put the PSM into a default (reset) state.
        - All channels are in a direct connect mode.

        The full setup sequence needs to be re-applied after the PSM has been initialized.<br>
        Initialization is part of the standard Test-Program Pre-load startup sequence. */
    static void Initialize();

    /** @par Synopsis
    
        - PSM.Connect(connPins, connMode)
    
        @par Description
        
        The connPins are connected based on the given mode.<br>
        
    */
    static void Connect(const PinML&,  const PSM_ConnectModeM &val=PSM_DirectConnect);
    /** See @ref Connect() */
    static void Connect(const PinML&, const PSM_ConnectModeM1D&, bool forceLoad=false);

    /** @par Synopsis
    
        - PSM.Disconnect(connPins)
    
        @par Description
        
        The connPins are disconnected from the DUT.
        
    */
    static void Disconnect(const PinML&);

    /** @par Synopsis
    
        - PSM_ConnectModeM1D PSM.GetConnectMode(connPins)
    
        @par Description
        
        Returns the connection type for the requested pins.
    */
    static PSM_ConnectModeM1D GetConnectMode(const PinML&);

    /** @} */
  };
  extern Psm PSM; ///< Global Psm instance
}
