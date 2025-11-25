//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCCalUtil.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//

#ifndef __CSCDCCALUTIL_H__
#define __CSCDCCALUTIL_H__

#include <string>
#include <sstream>

#include "dcInterfaceDef.h"
#include "sstream"
#include "stdarg.h"
#include "CSCInstrumentTypes.h"
#include "cstring"
#include "genericDlog.h"
#include "UDSDiagSupport.h"
#include "cstring"
#include "cstdio"
#include "cstdlib"
#include "DPIN96CalDefs.h"
#include "system/include/services/CPateRegDef.h"

//#include "DMDUnitConvert.h"

class CTaskBase;


// This is NOT a class member function.
extern void TIME_DELAY_us (const unsigned t);


class CSCDCCalUtil  {

public:
   // Special channel value for use with setPass() and getPass().
   // The symbol ALL_CHANNELS was already used in another header file.
   static const unsigned int ALL_CHAN = 0xFFFFFFFF;

   // default xtor.
   CSCDCCalUtil(void);
   ~CSCDCCalUtil(void);

   // The following utilities were adapted from class SPETest.
   //     BJW, 2005-AUG-25
   void         set_dpin(TDpinCard   *dpin);
   std::string& set_name(const char * _name) ;
   std::string& set_desc(const char * _desc) ;
   std::string& set_details(const char * _details) ;
   std::string& add_details(const char * _details) ;
   void set_test_mode(TTestMode mode) ;
   TTestMode get_test_mode() ;
   void setPass(bool f);
   bool getPass(void);
   void setPass(unsigned int channel, bool f);
   bool getPass(unsigned int channel);
   bool runPretest(CTaskBase *DCInterface);
   double getDUT_GND(const unsigned int channel);
   void setDUT_GND(const unsigned int channel, double value);
   bool checkCommit(bool calResult, CTaskBase *DCInterface);
   // Setter and Getter, respectively:
   void useCalValues(bool choice);
   bool useCalValues(void);
   bool use_ppmu_mi_cp1_equ_zero();

   void chartLevel(const char *title,
         const double *y_data, const double *x_data,
         const int size, const double step, bool f_disp,
         CTaskBase *DCInterface);

   int check_correction_value(int id_inc, const char* name, const pate::Level_Type volt_type,
         const unsigned ch, const int val, CTaskBase *DCInterface, bool fullscale = false);

   static const unsigned int NUM_CHAN_GROUPS = NUM_CH_D96 / NUM_PE_GRP_CH_D96;
   bool setPPmuBankRelays(const bool state, csc::UINT32 whichRelays);
   bool PpmuBankRelayClosed(unsigned int channel);
   void initPPmuBankRelays(TDpinCard *dpin);
   void enableDrivers(TDpinCard *dpin);

   double getHalfdata();
   double getCenter();
   double getError();
   double getEdge();

   static int compareVerData2( int id_inc,
			       int ch,
			       std::string regName,
			       STI_UNITS unit,
			       double expectData,
			       double actualData,
			       double highGB,
			       double lowGB,
			       double minlimit,
			       double maxlimit,
			       int &hdrflag,
			       unsigned gbflag,
			       CTaskBase* DCInterface);
   static int compareIVerData2( int id_inc,
		   			int ch,
					std::string regName,
			       STI_UNITS unit,
			       double expectData,
			       double actualData,
			       double highGB,
			       double lowGB,
			       double minlimit,
			       double maxlimit,
			       int &hdrflag,
				unsigned gbflag,
			       CTaskBase* DCInterface);
private:

   TDpinCard        *m_dpin;
   std::string      m_name;
   std::string      m_desc;
   std::string      m_details;
   TTestMode        m_test_mode;
   bool             f_passed;
   bool             *f_passed_per_channel;
   bool             m_useCalValues;
   bool             m_use_ppmu_mi_cp1_equ_zero;
   CTaskBase        *m_DCInterface;

   // TODO:  Replace m_dut_gnd with non-volatile storage (e.g. EEPROM).
   double           *m_dut_gnd;

   // This array is used to cache the status of the 4 PMU bank relays:
   // false == open, true == closed.
   bool          m_bankRelayClosed[4];
   int numPEGrpCh;
   int selChnls;
   csc::UINT32 num_ch;
   double m_halfdata;
   double m_center;
   double m_error;
   double m_edge;
};



#endif  //__CSCDCCALUTIL_H__
