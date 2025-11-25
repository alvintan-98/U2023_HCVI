//
// Copyright (C) LTX-Credence
//  ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVP_PatternConfi.hxx
// Created: Aug 08, 1997
// Description:  
//

#if !defined(EVP_PATTERN_CONFIG_HXX>
#define EVP_PATTERN_CONFIG_HXX

//================================================================================
//================================================================================
class EVP_PatternConfig :public BaseSharedObject {

  //--------------------------------------------------------------------
  //--------------------------------------------------------------------
  EVP_PatternConfig(const char* digital_type, 
		    bool        enable_gwids, 
                    boolean     enable_ws_pin_data,
		    int         num_trans_instances);

  //--------------------------------------------------------------------
  //--------------------------------------------------------------------
  const char* GetDigitalTypeName();

  //--------------------------------------------------------------------
  //--------------------------------------------------------------------
  bool GwidsEnabled();

  //--------------------------------------------------------------------
  //--------------------------------------------------------------------
  boolean  WSPinDataEnabled();

  //--------------------------------------------------------------------
  //--------------------------------------------------------------------
  int      GetNumTransInstances();

private:
  sm_chrptr  DigtialTypeName;
  bool       EnableGwids;
  int        EnableWorkSpacePinData;
  int        NumberOfInstances;
  
};



#endif // !defined(EVP_PATTERN_CONFIG_HXX>


