/* *****************************************************************************
 * File: 	ev_TM_cbit.cxx
 * Created:	Rajshri Kumar
 * Purpose:	enVision support for CBIT OVICBIT HCOVICBIT.
 * History:
 ******************************************************************************* */

#include <ev_TM_cbit.hxx>
#include <tpa.h>
#include <ev_TM_vi.hxx>

/* ***************************************************************************** */

#if TPA
extern boolean ev_vi_cbit ( int ev_chan, int command );
extern int ev_fpga_cbit( int reg, int data );
extern boolean ev_DVM_connect (evTestCh *chanList, unsigned short chanNum);
extern boolean ev_DVM_disconnect (evTestCh *chanList, unsigned short chanNum);
void eve_GetSSBAslots(EV_Pgid PinDef, evTestCh *ssba_list, unsigned short *chan_num);
#endif
#if defined(TPA)
#include <tpa_context.h>
#include <stdarg.h>
#else
//#include <TestProg.hxx>
#endif

#define EV_CBIT1        3
#define EV_CBIT2        4
#define EV_CBIT3        5
#define EV_CBIT4        6
#define EV_CBIT5        0x0c
#define EV_CBIT6        0x0d
#define EV_CBIT7        0x0e
#define EV_CBIT8        0x0f
#define MAX_CBIT_REGS   8


int cbit_addr[MAX_CBIT_REGS] = {EV_CBIT1,EV_CBIT2,EV_CBIT3,EV_CBIT4,EV_CBIT5,EV_CBIT6,EV_CBIT7,EV_CBIT8};


void ev_SCM_init ()
{
  
}


boolean EVe_TH_Matrix (EVe_DVM_Action action, const EV_Pgid &pins, EVe_SCM_THLine line)
{
     boolean status = FALSE;
#if defined(TPA)
    evTestCh cage_list[MAX_SSBA_SOLT];
    unsigned short chan_num = 0;
    eve_GetSSBAslots(pins, cage_list, &chan_num);
    switch (line){
    case EVe_DVMSingleEnded:
      if (action == EVe_DVMConnect)
	status = ev_DVM_connect(cage_list,chan_num);
      else if (action == EVe_DVMDisconn)
	status = ev_DVM_disconnect(cage_list,chan_num);
    default:
      break;
    }
#endif
     return status;
}
void ev_SCM_reset ()
{
  for (int ii =0; ii < EV_SCM_NUM_REGS; ii++) {
    ev_TC_dpr -> SCMData[ii] = 0;
  }
}


boolean ev_cbit_Write (int reg_num, int data, int mask)
{
  if ((reg_num >= 0) && (reg_num < EV_SCM_NUM_REGS)) {
	data = (data & mask) | (ev_TC_dpr -> SCMData[reg_num] & ~mask);
	ev_TC_dpr -> SCMData[reg_num] = data & EV_SCM_DATA_MASK;
	return TRUE;
  }
  
  return FALSE;
}

boolean EVe_CBIT_Control (const EV_Pgid &pins, int *Data, int DSize)
{
    boolean status = FALSE;
#if defined(TPA)    
    int Masks[EV_SCM_NUM_REGS];
    memset (Masks, char (0), sizeof (Masks));
    int Datas[EV_SCM_NUM_REGS];
    memset (Datas, char (0xFF), sizeof (Datas));
    int Masks_OVI[EV_SCM_NUM_REGS];
    memset (Masks_OVI, char (0), sizeof (Masks_OVI));
    int Datas_OVI[EV_SCM_NUM_REGS];
    memset (Datas_OVI, char (0xFF), sizeof (Datas_OVI));
    int Masks_HCOVI[EV_SCM_NUM_REGS];
    memset (Masks_HCOVI, char (0), sizeof (Masks_HCOVI));
    int Datas_HCOVI[EV_SCM_NUM_REGS];
    memset (Datas_HCOVI, char (0xFF), sizeof (Datas_HCOVI));    
    int NumBits = DSize * 32;
    int bit_num = 0;
    int Pin;
    evTestCh TestPin;
    TPAPinIterator PinLoop (pins);    
    while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
	if (bit_num < NumBits) {
	    int bit_data = (Data[bit_num >> 5] >> (bit_num & 0x1F)) & 1;
	    TR_DEBUG1(EV_SET_CBITS, BIT_1, 0,"\n bit_data to write CBIT %d \n ",bit_data);
            TPASinglePinIterator SLoop (Pin);
            while((TestPin = SLoop.Next ()) != TR_NULL_PIN) {
            	int32 t_pin = TestPin.Get ();
	    	if ((t_pin >= FIRST_CBIT) && (t_pin <= LAST_DSCM_BITS)) {
		    int cbit = t_pin - FIRST_CBIT;
		    int reg_index = cbit_addr[cbit / 8];  // Each reg_index contains one byte of information
		    int bit_mask = 1 << (cbit & 0x7);
		    Masks[reg_index] |= bit_mask;
		    if (bit_data != 0)
		      Datas[reg_index] &= ~bit_mask;
		    TR_DEBUG3(EV_SET_CBITS, BIT_1, 0," Register Data to write CBIT %d, Datas:%8X, Masks: %08X \n",cbit, Datas[reg_index], Masks[reg_index]);
		}
		
		if ((t_pin >= OVICBIT1) && (t_pin <= OVICBIT640)) {
		    int cbit = t_pin - OVICBIT1;
		    int reg_index = cbit / 8;  // Each reg_index contains one byte of information
		    int bit_mask = 1 << (cbit & 0x7);
		    Masks_OVI[reg_index] |= bit_mask;
		    if (bit_data != 0)
		      Datas_OVI[reg_index] &= ~bit_mask; 
		    ev_vi_cbit(cbit+OVI1,bit_data);
		    TR_DEBUG3(EV_SET_CBITS, BIT_1, 0," Register Data to write CBIT %d, Datas:%8X, Masks: %08X \n",cbit, Datas_OVI[reg_index], Masks_OVI[reg_index]);
		}
		
		if ((t_pin >= HCOVICBIT1) && (t_pin <= HCOVICBIT640)) {
		  fprintf (stdout," Register Data to write HCOVICBIT %d ",bit_data);			  
		    int cbit = t_pin - HCOVICBIT1;
		    int reg_index = cbit / 8;  // Each reg_index contains one byte of information
		    int bit_mask = 1 << (cbit & 0x7);
		    Masks_HCOVI[reg_index] |= bit_mask; 
		    if (bit_data != 0)
		      Datas_HCOVI[reg_index] &= ~bit_mask; 
		    ev_vi_cbit(cbit+HCOVI1,bit_data);
		    TR_DEBUG3(EV_SET_CBITS, BIT_1, 0," Register Data to write CBIT %d, Datas:%8X, Masks: %08X \n",cbit, Datas_HCOVI[reg_index], Masks_HCOVI[reg_index]);  
		}	
	    }
	    bit_num++;
    	}
    }
    
    for  (int jj = EV_CBIT1; jj <= EV_CBIT8; jj++){
      if (Masks[jj] != 0) {
	ev_cbit_Write (jj+EV_TC_DPR_CBIT_OFFSET, Datas[jj], Masks[jj]);
        status = TRUE;
      }
      if ((Masks[jj] != 0) && (jj <= EV_CBIT8))
      	ev_fpga_cbit(jj, ev_TC_dpr -> SCMData[jj]); 

    }
    for (int jj = 0; jj <= ((OVICBIT640 - OVICBIT1)/8); jj++)
      if (Masks_OVI[jj] != 0) {
	ev_cbit_Write (jj+EV_TC_DPR_OVICBIT_OFFSET, Datas_OVI[jj], Masks_OVI[jj]);
	status = TRUE;
    }
    for (int jj = 0; jj <= ((HCOVICBIT640 - HCOVICBIT1)/8); jj++)
      if (Masks_HCOVI[jj] != 0) {
	ev_cbit_Write (jj+EV_TC_DPR_HCOVICBIT_OFFSET, Datas_HCOVI[jj], Masks_HCOVI[jj]);
	status = TRUE;
      }
#endif    
    return status;
}

#if defined(TPA)  
void eve_GetSSBAslots(EV_Pgid PinDef, evTestCh *ssba_list, unsigned short *chan_num)
{
    evTestCh chan =0; 
    unsigned short q;
    unsigned short count = 0;
    boolean c1=FALSE,c2=FALSE,c3=FALSE,c4=FALSE;

    if(ssba_list != NULL)
    {
    int Pin;      
    evTestCh TestPin;
    TPAPinIterator PinLoop (PinDef);    
    while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
       TPAChannelIterator SLoop (Pin);
       while((TestPin = SLoop.Next ()) != TR_NULL_PIN) {
	 int32 chan = TestPin.Get ();
            if(chan < MAX_TESTER_PINS)
            {
	      q = ((chan/FX1_PINS_PER_QUAD)&3);
        
                if(count == MAX_SSBA_SOLT)
                    break;
                if(q == 0)
                {
                    if(!c1)
                    {
                        ssba_list[count++] = 1;  //cage1, slot2, chan1 
                        c1 = TRUE;
                    }
                }
                else if(q == 1)
                {
                    if(!c2)
                    {
                        ssba_list[count++] = 33; //cage2, slot2, chan1 
                        c2 = TRUE;
                    }
                }
                else if(q == 2)
                {
                    if(!c3)
                    {
                        ssba_list[count++] = 65 ;//cage3, slot2, chan1 
                        c3 = TRUE;
                    }
                }
                else if(q == 3)
                {
                    if(!c4)
                    {
                        ssba_list[count++] = 97;//cage4, slot2, chan1 
                        c4 = TRUE;
                    }
                }
            }
        }//while
      }
    }
    
    if(chan_num != NULL)
        *chan_num = count;
}
#endif
