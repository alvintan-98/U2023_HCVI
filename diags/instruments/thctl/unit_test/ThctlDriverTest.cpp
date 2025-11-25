//****************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United
//*  States.  All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,
//*    modification or the distribution of such software programs and
//*    associated documentation.                                                            
//*                                                                              
//****************************************************************************
//*
//* Module:  ThctlDriverTest.cxx
//*
//* Purpose: Test the Unison System drivers for Thctl, and other related
//* driver calls.
//*
//****************************************************************************
#include "ThctlDriverTest.h"
#include "SYSTEMDiag.h"




//**************************************************************************
//*
//**************************************************************************
void
ThctlDriverTest::DCVTaskExecute()        // Used to execute a Task
{
   unsigned int slot = 31;    // THCTL
   bool result = false;
   static bool first_time = true;

   if (first_time) {
      // First test:  when there has been no previous explicit call to use
      // nominal or actual cal values, the default should be actual cal values
      // (false).  This test will fail if run in a loop, because the "use
      // nominal" status persists as long as the driver is loaded.
      result = UTL_SYSTEMDIAG::GetNominalCalValueMode(slot);
      cout << "First time test:  ";
      if (result == false) {
         cout << "PASS";
      }
      else {
         cout << "FAIL";
         TaskPass = false;
      }
      cout << endl;
      first_time = false;
   }

   UTL_SYSTEMDIAG::UseActualCalValues(slot);
   result = UTL_SYSTEMDIAG::GetNominalCalValueMode(slot);
   cout << "UseActualCalValues:  ";
   if (result == false) {
      cout << "PASS";
   }
   else {
      cout << "FAIL";
      TaskPass = false;
   }
   cout << endl;

   //
   UTL_SYSTEMDIAG::UseNominalCalValues(slot);
   result = UTL_SYSTEMDIAG::GetNominalCalValueMode(slot);
   cout << "UseNominalCalValues:  ";
   if (result == true) {
      cout << "PASS";
   }
   else {
      cout << "FAIL";
      TaskPass = false;
   }
   cout << endl;

   // Try to Create a new cal object for THCTL, and get a pointer to it.
   ThctlBoardCalData *ptr = static_cast<ThctlBoardCalData *>(UTL_SYSTEMDIAG::GetCalObject(slot, isCalibration));
   cout << "GetCalObject:  ";
   if (ptr != 0) {
      cout << "PASS";
   }
   else {
      cout << "FAIL";
      TaskPass = false;
   }
   cout << endl;

#if 0
   // loadFile is now tested implicitly by the call to GetCalObject().
   cout << "test loadFile:  " << endl;
   ptr->loadFile(slot);
#endif

   UTL_SYSTEMDIAG::UseActualCalValues(slot);
   result	= TestForceVoltageCal(slot, ptr);
   cout << "TestForceVoltageCal:  ";
   if (result == CAL_PASS) {
      cout << "PASS";
   }
   else {
      cout << "FAIL";
      TaskPass = false;
   }
   cout << endl;

   result	= TestForceCurrentCal(slot, ptr);
   cout << "TestForceCurrentCal:  ";
   if (result == CAL_PASS) {
      cout << "PASS";
   }
   else {
      cout << "FAIL";
      TaskPass = false;
   }
   cout << endl;

   result	= TestMeasureVoltageCal(slot, ptr);
   cout << "TestMeasureVoltageCal:  ";
   if (result == CAL_PASS) {
      cout << "PASS";
   }
   else {
      cout << "FAIL";
      TaskPass = false;
   }
   cout << endl;

   result	= TestResistorCal(slot, ptr);
   cout << "TestResistorCal:  ";
   if (result == CAL_PASS) {
      cout << "PASS";
   }
   else {
      cout << "FAIL";
      TaskPass = false;
   }
   cout << endl;

   cout << "SetXML(slot " << slot << ")" << endl;
   ptr->SetXML(slot);

   cout << "test saveFile:  " << endl;
   ptr->saveFile(slot);

} // end ThctlDriverTest::TaskExecute()

int ThctlDriverTest::TestForceVoltageCal(int slot, ThctlBoardCalData *ptr )
{
   // Don't use nominal values as a test -- the driver and/or THCTL cal object
   // may use nominal values when creating the data structs and/or the XML
   // doc.  We should test with values that are likely to be unique.
   const double TEST_OFFSET = 0.001;
   const double TEST_GAIN   = 0.999;

   bool result = false;

   // Test the Unison system driver function for forcing voltage.
   // This will also test the code that reads cal values from the XML and
   // applies them, assuming that actual cal values have been selected.

                              // slot, voltage, vrange
   UTL_SYSTEMDIAG::ForceVoltageDAC(slot, 5.0, 16.0);
   cout << "ForceVoltageDAC: 5.0V on 16V range " << endl;

   // Now, test the ability to set and get cal values in the THCTL cal object.
   // This in itself does not force an update to / from the XML document.
   // This code tests only the positive polarity.  That should be enough test
   // coverage.
   ThctlBoardCalData *calObj = ptr;
   double offset = calObj->GetFullList()->m_forceV.getOffset(positive);
   double gain   = calObj->GetFullList()->m_forceV.getGain  (positive);
   cout << "offset = " << offset << ", gain   = " << gain   << endl;
   cout << "   (compare with cal file)" << endl;

   calObj->GetFullList()->m_forceV.setOffset(positive, TEST_OFFSET);
   calObj->GetFullList()->m_forceV.setGain  (positive, TEST_GAIN  );
   offset = calObj->GetFullList()->m_forceV.getOffset(positive);
   gain   = calObj->GetFullList()->m_forceV.getGain  (positive);
   if ((offset == TEST_OFFSET) && (gain == TEST_GAIN)) {
      // PASS: do nothing
   }
   else {
      cout << "ThctlDriverTest::TestForceVoltageCal :  Unexpected Offset / Gain value returned from cal object!" << endl;
      cout << "    Expected (" << TEST_OFFSET << "," <<  TEST_GAIN
                << "),  actual (" << offset << "," << gain << ")" << endl;
      TaskPass = false;
   }

}

int ThctlDriverTest::TestForceCurrentCal(int slot, ThctlBoardCalData *ptr )
{
   // Don't use nominal values as a test -- the driver and/or THCTL cal object
   // may use nominal values when creating the data structs and/or the XML
   // doc.  We should test with values that are likely to be unique.
   const double TEST_OFFSET[NUM_THCTL_I_RANGES] =
         { 0.001, 0.002, 0.003, 0.004, 0.005 };
   const double TEST_GAIN[NUM_THCTL_I_RANGES]   =
         { 0.991, 0.992, 0.993, 0.994, 0.995 }; 
   bool result = false;

   // Test the Unison system driver function for forcing current.
   // This will also test the code that reads cal values from the XML and
   // applies them, assuming that actual cal values have been selected.

   for (unsigned int r=0; r < NUM_THCTL_I_RANGES; r++) {
      double irange  = THCTL_I_RANGE_VALUES[r];
      THCTL_I_RANGES range_e = static_cast<THCTL_I_RANGES>(r);
      // Choose the test current to be 50% of full scale.
      double current = irange * 0.50;
      UTL_SYSTEMDIAG::ForceCurrentDAC(slot, current, irange);
      cout << "ForceCurrentDAC: " << current << " Amp on "
         << irange << " Amp range " << endl;

      // Now, test the ability to set and get cal values in the THCTL cal
      // object.  This in itself does not force an update to / from the XML
      // document.
      ThctlBoardCalData *calObj = ptr;
      double offset = calObj->GetFullList()->m_forceI.getOffset(positive, range_e);
      double gain   = calObj->GetFullList()->m_forceI.getGain  (positive, range_e);
      cout << "offset = " << offset << ", gain   = " << gain   << endl;
      cout << "   (compare with cal file)" << endl;

      calObj->GetFullList()->m_forceI.setOffset(positive, range_e, TEST_OFFSET[r]);
      calObj->GetFullList()->m_forceI.setGain  (positive, range_e, TEST_GAIN[r]  );
      offset = calObj->GetFullList()->m_forceI.getOffset(positive, range_e);
      gain   = calObj->GetFullList()->m_forceI.getGain  (positive, range_e);
      if ((offset == TEST_OFFSET[r]) && (gain == TEST_GAIN[r])) {
         // PASS: do nothing
      }
      else {
         cout << "ThctlDriverTest::TestForceVoltageCal :  Unexpected Offset / Gain value returned from cal object!" << endl;
         cout << "    Expected (" << TEST_OFFSET[r] << "," << TEST_GAIN[r]
                   << "),  actual (" << offset << "," << gain << ")" << endl;
         TaskPass = false;
      }
   }  // for range

}


int ThctlDriverTest::TestMeasureVoltageCal(int slot, ThctlBoardCalData *ptr )
{
   // Don't use nominal values as a test -- the driver and/or THCTL cal object
   // may use nominal values when creating the data structs and/or the XML
   // doc.  We should test with values that are likely to be unique.
   const double TEST_VOLTAGE = 3.3;
   const double TEST_OFFSET  = 0.005;
   const double TEST_GAIN    = 0.995;

   bool result = false;

   // Now, test the ability to set and get cal values in the THCTL cal object.
   // This in itself does not force an update to / from the XML document.
   ThctlBoardCalData *calObj = ptr;
   double offset = calObj->GetFullList()->m_measureV.getOffset();
   double gain   = calObj->GetFullList()->m_measureV.getGain  ();
   cout << "offset = " << offset << ", gain   = " << gain   << endl;
   cout << "   (compare with cal file)" << endl;

   calObj->GetFullList()->m_measureV.setOffset(TEST_OFFSET);
   calObj->GetFullList()->m_measureV.setGain  (TEST_GAIN  );
   offset = calObj->GetFullList()->m_measureV.getOffset();
   gain   = calObj->GetFullList()->m_measureV.getGain  ();
   if ((offset == TEST_OFFSET) && (gain == TEST_GAIN)) {
      // PASS: do nothing
   }
   else {
      cout << "ThctlDriverTest::MeasureVoltageCal :  Unexpected Offset / Gain value returned from cal object!" << endl;
      cout << "    Expected (" << TEST_OFFSET << "," <<  TEST_GAIN
                << "),  actual (" << offset << "," << gain << endl;
      TaskPass = false;
   }

   // Test the Unison system driver function for measuring voltage.
   // This will also test the code that reads cal values from the XML and
   // applies them, assuming that actual cal values have been selected.

                              // slot, voltage, vrange
   double vMeas = UTL_SYSTEMDIAG::MeasureVoltage(slot, TEST_VOLTAGE);
   cout << "ForceVoltageDAC: 5.0V on 16V range " << endl;

   if (vMeas == TEST_VOLTAGE) {
      // PASS: do nothing
   }
   else {
      cout << "ThctlDriverTest::MeasureVoltageCal :  Unexpected Vmeas value returned from UTL_SYSTEMDIAG::MeasureVoltage() !" << endl;
      cout << "    Expected " << TEST_VOLTAGE << 
                ",  actual " << vMeas << endl;
      TaskPass = false;
   }

}

int ThctlDriverTest::TestResistorCal(int slot, ThctlBoardCalData *ptr )
{
   // Don't use nominal values as a test -- the driver and/or THCTL cal object
   // may use nominal values when creating the data structs and/or the XML
   // doc.  We should test with values that are likely to be unique.
   const double TEST_RESISTANCE[NUM_THCTL_I_RANGES] =
         { 80001, 10002, 1003, 100.4, 10.05 };
   bool result = false;

   // Test the THCTL cal object member functions for saving / retrieving
   // resistance.

   for (unsigned int rng=0; rng < NUM_THCTL_I_RANGES; rng++) {
      double irange  = THCTL_I_RANGE_VALUES[rng];
      THCTL_I_RANGES range_e = static_cast<THCTL_I_RANGES>(rng);

      // Now, test the ability to set and get cal values in the THCTL cal
      // object.  This in itself does not force an update to / from the XML
      // document.
      ThctlBoardCalData *calObj = ptr;
      double value = calObj->GetFullList()->m_resistors.getValue(range_e);
      cout << "resistance = " << value << endl;
      cout << "   (compare with cal file)" << endl;

      calObj->GetFullList()->m_resistors.setValue(range_e, TEST_RESISTANCE[rng]);
      value = calObj->GetFullList()->m_resistors.getValue(range_e);
      if ((value == TEST_RESISTANCE[rng])) {
         // PASS: do nothing
      }
      else {
         cout << "ThctlDriverTest::TestForceVoltageCal :  Unexpected resistance value returned from cal object!" << endl;
         cout << "    Expected " << TEST_RESISTANCE[rng]
                   << ",  actual " << value << endl;
         TaskPass = false;
      }
   }  // for range

}

