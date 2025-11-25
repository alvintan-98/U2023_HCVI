
#ifndef HARDWARE_ANALOGNSTATEHXX
#define HARDWARE_ANALOGNSTATE_HXX

#ifndef SYMTAB_HXX
#endif

#ifndef INT_STACK_HXX
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#endif

#ifndef WACO_HXX_
#include "Waco.hxx"
#endif

#ifndef ZIPPER_TABLE_HXX
#endif

#ifndef OINT_HXX
#endif

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM

class EVO_AnalogNState
{
/*
 *	This class is used by HardwareTool to display the data for pin_state command.  It is
 *  a temporary object, and only exists during the execution of th e pin_state command.
 *
 */

  public:

      EVO_AnalogNState();
      
      ~EVO_AnalogNState();
      
      void PMUDisplay();
      void PSDisplay();
      void LevelsDisplay();
      void StateDisplay();
      
      enum evH_data_type {evH_FLOAT_DATA, evH_INT_DATA};
      struct evH_display_data 
      {
            evH_data_type data_type;
            void *        data_ptr;
      };

  private:
  
    int number_of_pins;
    int error_count;
    int MaxPinNameLen;
    int *pin_list_array;
    EV_Pgid Pin_Group;
    boolean ParallelDisplayMode;
    void PMUDisplayHeader(int PinDefLen);
    void PSDisplayHeader(int PinDefLen);
    void LevelsDisplayHeader(int PinDefLen);
    void StateDisplayHeader(int PinDefLen);


};

#endif				  /* if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM */
#endif				  /* ifndef HARDWARE_ANALOGNSTATE_HXX */

