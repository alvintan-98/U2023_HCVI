#ifndef SIMMARKER_HXX
#define SIMMARKER_HXX
/***************************************************************************
 *  Copyright (C) Trillium A Division of LTX 1989.  All rights reserved.
 *
 *  File Name : simmarker.hxx  (tester register data buffer )
 *
 *  Author    : Ivy Chow
 *
 *  Functional Description : This is the include file for class simmarker.
 *             This class defines simulated timing marker memory and its
 *             manipulating methods. The class internal is very similar
 *             to class simreg, please reference simreg.hxx for the description.    
 *
 *  Usage Method :
 *             When simulation mode first turns on, sur_main should call init()
 *             to initialize timing marker memory. When RTLS tries to load
 *             a value to timing value memory, it sets the current tpa first
 *             by calling set_current_tpa(), then it calls write() or read()
 *             to do the memory access. 
 *
 *             Example: 
 *             simmarker timemarker;
 *
 *             timemarker.init();   * called in sur_main()  * 
 *                                
 *             timemarker.set_current_tpa(int index); * called in 
 *                                                       simulation software * 
 *             timemarker.write(int pin, DTINDEX dindex,int mindex, int data);
 *                                 * called in write_f()
 *             timemarker.read(int pin, DTINDEX dindex, int mindex);
 *                                 * called in read_f()
 *
 *             Notice that the read_f and write_f routines don't have to have 
 *             the same class variable as the one in the sur_main().  They can
 *             declare their own local object and use its write and read methods.
 *             This local object has to be simmarker class type.
 *  History:
 *
 *         I.C.  Created : July 26, 1989
 *
 *  Bugs fixed:
 *
 ****************************************************************************/
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

typedef int32 time_value_memory[TOTAL_MARKERS][TOTAL_TIMING_SETS];
typedef time_value_memory *time_memory_ptr;

class simmarker {
 
      private:

          static int prog_count;               // destructor's counter
          static time_memory_ptr timeaddr[PINS_PER_TPA]; 
                                               // 128  memory addresses
                                               // each pointing to 6x64 timing value
                                               // memory  

           
      public:

           simmarker();                    // initialize timeaddr
                                               // Initialize timing value memory
          int32 write(int32 pin, DTINDEX dindex, int32 mindex, int32 data);
                                               // write data to the simulated
                                               // timing value memory. 
                                               // dindex means dt1,dt2,..,ct2.
                                               // mindex means one of the 64 sets 
          int32 read(int32 pin, DTINDEX dindex, int32 mindex);   // read current tpa timing value
                                               // memory data.	 
          ~simmarker();                     // release all marker memory
};

#endif 
