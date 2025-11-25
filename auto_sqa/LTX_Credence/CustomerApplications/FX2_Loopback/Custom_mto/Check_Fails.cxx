//******************************************************************************
//
//  Module : Check_Fails.cxx
//  Purpose: Source file for Check_Fails
//
//******************************************************************************

// This code is built for checking Bitmap patterns and reports tester channels 
// that are failed respect to Bitmap patterns.
//
// Author: Kevin Kim LTXC Corporation
// Date:   March 15, 2009
// REV:    o1

// IMPORT LIBRARIES ************************************************************

#include "Check_Fails.hxx"
#include "Check_Fails.mid"
#include <strings.h>
#include <stdlib.h>
#include <MemoryBitMap.hxx>
#include <MemoryDescriptor.hxx>
#define ARRAY_SIZE  1024*1024
#define X_SIZE  256
#define Y_SIZE  64
#define Z_SIZE  4
#define IO_SIZE 16

#define WORDSIZE 32
#define DATASIZE 32768  //ARRAY_SIZE/ WORDSIZE = 32768
#define DEBUG FALSE

extern ev_VMBitMapArray ev_MemDescBitMaps;

 int Check_Fails::
 Check_FailsData(Fail_Struct &Fails, VIntArray &Xaddr,VIntArray &Yaddr,VIntArray &Zaddr,VIntArray &Data,int num_fails,int site) {
  
   int arr_size = ARRAY_SIZE / WORDSIZE;  
   
   VIntArray x,y,z,d;
   x.PreSize(arr_size);
   y.PreSize(arr_size);
   z.PreSize(arr_size);
   d.PreSize(arr_size);
   
   int collected_fails = 0;
   int index=0;

//if(num_fails > 0) {

   for(int i=0; i < num_fails; i++){
     int d_ptr = Data[i];
     int z_ptr = Zaddr[i];
     int y_ptr = Yaddr[i];
     int x_index = 0;
     int word = 0;
     do {
           word = Xaddr[i]/ WORDSIZE;           
	   index = word + (Yaddr[i] << 3) + (Zaddr[i] << 9) + (Data[i] << 11);
	   x[index] = x[index] | (0x80000000 >> (Xaddr[i]% WORDSIZE)) ;
	   y[index] = Yaddr[i];
	   z[index] = Zaddr[i];
	   d[index] = Data[i];
 	   i++;
	   x_index++;
	   
     } while ( d_ptr==Data[i] && z_ptr==Zaddr[i] && y_ptr==Yaddr[i] && x_index < X_SIZE);
     i--;
     collected_fails = i; 
   } //for i	

/*
} else{
   for(int i=0; i < arr_size; i++){
       x[i] = 0;
       y[i] = (i/X_SIZE) % Y_SIZE;
       z[i] = (i/(X_SIZE*Y_SIZE)) % Z_SIZE;
       d[i] = (i/(X_SIZE*Y_SIZE*IO_SIZE)) % IO_SIZE; 
   }
} 
*/       
   unsigned int data1, data2;
   switch (PatternType) {      
      case FullFail:     
	               data1 = 0xFFFFFFFF;
		       data2 = 0xFFFFFFFF;
		       break;
      case CheckerFail: 
	               data1 = 0x55555555;
		       data2 = 0xAAAAAAAA;
		       break;
      case InvCheckerFail:
		       data1 = 0xAAAAAAAA;
	               data2 = 0x55555555;
		       break;
      case NoFails:
		       data1 = 0;
	               data2 = 0;
		       break;
   }

  int num_mismatch = 0;  
  Fails.failed_io =0;
  
  for (int i=0, j=0; i < arr_size; i++){
      int num_of_word = X_SIZE/WORDSIZE;
      unsigned int result = 0;
      unsigned int comp_data = 0;
     
      y[i] % 2 == 0 ? comp_data = data1: comp_data = data2;
      result = comp_data ^ x[i];
      if (result > 0) {
	 for(int kk = 0; kk < WORDSIZE ; kk++) {
	     int mask_bit = 0;
 	     int x_addr = 0;
             mask_bit = result & (0x80000000 >> kk);
	     if (mask_bit) { 
		  
                  Fails.x_data[j] = (i % num_of_word)*WORDSIZE + kk;
                  Fails.y_data[j] = y[i];
                  Fails.z_data[j] = z[i];
                  Fails.d_data[j] = d[i];
		  Fails.failed_io = Fails.failed_io | (0x1 << d[i]);		    		
		  num_mismatch++;
		  j++;
	      }
	  }
      }
   }

   x.Zap();
   y.Zap();
   z.Zap();
   d.Zap();
   
   return(num_mismatch);
}  
  
void Check_Fails::Get_TesterCh(int32 failed_io, int site) {
    
     int numofpins = TestPins.NumPins();
     int tester_ch; 
     evc_Pgid pin;
     int io_bit = -1;
     int io_size = int (pow(2.0, double(IO_SIZE)));
     if (failed_io > 0) {
        printf("\nSITE[%d] Failed Channels:\t", site);
        for (int ii = 0; ii < io_size ; ii++) {
          if ((failed_io >> ii) & 0x1)
	    for (int pin_cntr =0 ; pin_cntr < numofpins; pin_cntr++) {
              pin = EVt_next_pin(TestPins, pin_cntr);
              tester_ch = pin.GetTCNum(site);
	      if (ii == pin_cntr)
	         printf("%5d", tester_ch);
            }
        } printf("\n", site);
     }
     else {
        printf(" SITE[%d] All Channels Passed.\n", site);     
     }
}      

//------------------------------------------------------------------------------
ev_multi_int32 Check_Fails::Execute( void )
{
   static char TestProgram[16];
 
   if (EV_CURTP->GetProgName()) strcpy(TestProgram, EV_CURTP->GetProgName());
   
   printf("\n%s\n****** Tester Channel Fail Log *******\n", TestProgram); 
  
   ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
   for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) { 

      VIntArray Xaddr;
      VIntArray Yaddr;
      VIntArray Zaddr;
      VIntArray Data;
      
      Xaddr.PreSize(ARRAY_SIZE);
      Yaddr.PreSize(ARRAY_SIZE);
      Zaddr.PreSize(ARRAY_SIZE);
      Data.PreSize(ARRAY_SIZE);
      
     
      int total_num_fails = 0;
      int fail_count = 0;
      int BId;
      int failed_ch = 0;
      if (!(TestPins.Valid())) {
          EVm_error("No TestPins specified.", __FILE__, __LINE__);
          return(PARAM_FAIL);
      }
      
      EV_BitMapContainer *BMC = (EV_BitMapContainer *) BitmapName;
      if (BMC != NULL)                             
         BId = BMC -> MemoryId ();
      else
         return(FALSE );
                       
      ev_VMBitMap &VMB = ev_MemDescBitMaps[BId];

      int32 total_fails = VMB.NumberOfFails(site -1); 
 
      total_num_fails = VMB.FetchFails(site -1,total_fails,Xaddr,Yaddr,Zaddr,Data,EVM_YDominantFailSort);

      if (total_num_fails != total_fails) {

         printf("LOGIC ERROR... expected %d fails, but VMB.FetchFails(...) only returned %d!!!\n",total_fails,total_num_fails);
         return( -4 );
      }
      
      Fail_Struct FailData;
      FailData.SetSize(ARRAY_SIZE); //logs only 1024 fails
      FailData.failed_io = 0;       
      int num_fails = 0;
      
      if (PatternType != NoFails  && total_num_fails == 0){
          failed_ch = 0xffff;
      }else {
	  num_fails = Check_FailsData(FailData, Xaddr, Yaddr, Zaddr,Data, total_num_fails, site);  
          failed_ch = FailData.failed_io;
      }
 
      if (DataLog) {
          int num_mismatch = num_fails;
	  printf("\nSITE[%d] FAILS : \n", site);
          if (num_fails > 1000) {
              printf("\nNumber of bits not matched  = %d \n", num_fails);
              printf("Only first 1000 mis-matched bits are reported: \n");
	      num_mismatch = 1000;
	  }
	  
          for (int i = 0; i < num_mismatch; i++){
	      printf ("IO: %-3d Z: %-3d Y: %-3d X: %-4d\n", FailData.d_data[i], 
	               FailData.z_data[i], FailData.y_data[i],FailData.x_data[i]);
	  }
      }

      Get_TesterCh(failed_ch, site);
      
      FailData.x_data.Zap();
      FailData.y_data.Zap();
      FailData.z_data.Zap();
      FailData.d_data.Zap();
      Xaddr.Zap();
      Yaddr.Zap();
      Zaddr.Zap();
      Data.Zap();
      
  } //site loop
  
  return( 0 );
  
} // Check_Fails::Execute */

//------------------------------------------------------------------------------
void Check_Fails::StartUp( void )
{
} // Check_Fails::StartUp */

//------------------------------------------------------------------------------
boolean Check_Fails::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Check_Fails::ParamCheck */

//------------------------------------------------------------------------------
void Check_Fails::Reset( void )
{
} // Check_Fails::Reset */

//------------------------------------------------------------------------------
const char* Check_Fails::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Check_Fails::CompileDate */

      
         	 
 
