//
// Copyright (C) LTX-Credence 
//               ALL RIGHTS RESERVED
//
// Author: Stuart Nelson
// Module: enVisionToUnisonDictionary.cpp
// Created: July 28, 2011
// Description:
//  Provides a set of envToUni() functions for converting enVision types to Unison types.
//  The impetus for this is to allow the existing diag code (which calls the etics) to be
//  useable under Unison without converting all the etic calls to UTL calls.
//  This will initially be done for the HSIO diags.  It is anticipated additional etics will
//  need this feature as native X-Series instruments are added to Phoenix.  When this happens,
//  there will need to be Unison based DCV to run these.  By being able to use the etic calls,
//  this will be a simpler DCV conversion task.
//
// History: Jul 28, 2011 - SHN - Created

#include <Pgid.hxx>
#include <Multi_Float.hxx>
#include "rtls_bit_codes.h"
#include "Unison.h"
#include <utl_PinML.h>


FloatM envToUni(tr_float_t val) {
  if (val == TR_NO_FLOAT)
	return UTL_VOID;
  else
	return FloatM((float)val);
}

const ev_multi_float & uniToEnv(FloatM1D uniVal) {
  int len = uniVal.GetSize();
  static ev_multi_float envVal = 0.0;
  FloatM mValue;
  SiteIter site_iter;
  SITE site;
  //ev_SiteNumber envSite;
  int siteNum = 0;
  float value;
  envVal = 0.0;
  for (int i = 0; i < len; i++) {
	mValue = uniVal[i];
	for ( site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
	  site = site_iter.GetValue();
	  
	  siteNum = (int)site;
	  const FloatS floatSval = mValue[site];
	  value = (float)floatSval;
	  envVal[siteNum] = value;
	}
  }
  const ev_multi_float & envRet = envVal;
  return envRet;
}

const PinML envToUni(const EV_Pgid &pin_def) {
  return UTL_GetPinMLFromPgid(pin_def);
}

const PinML envToUni(const EV_Pgid &pin_def, bool addRx) {
  const PinML tmpPins = envToUni(pin_def);
  if (!addRx)
	return tmpPins;
  
  utl_IPinML iPins = UTL_GetInternalPinML(tmpPins);
  utl_PinSRec psr;
  int chan;
  int bdChan;
  const int MAXPIN = 2048;
  int allPins[MAXPIN];
  int allPinsCnt = 0;
  bool foundChan = false;
  for (utl_IPinMLIter it = iPins.Begin(); !it.End(); it++) {
	psr = *it;
	chan = psr.GetResource();
	bdChan = psr.GetBoardChannel();
	for (int j = 0; j < allPinsCnt; j++) {
	  if (allPins[j] == chan)
		foundChan = true;
	}
	if (!foundChan) {
	  allPins[allPinsCnt] = chan;
	  allPinsCnt++;
	}
	else
	  foundChan = false;
	if (((bdChan) % 4) == 0) {
	  allPins[allPinsCnt] = chan + 2;
	  allPinsCnt++;
	}
  }
  return UTL_GetPinMLFromResources(allPins, allPinsCnt);
}

FloatM envToUni(const ev_multi_float &val ) {
  const tr_float_t tmpVal = val;
  if ( tmpVal == TR_NO_FLOAT )
	return UTL_VOID;
  else {
	return FloatM(val);
  }
}
