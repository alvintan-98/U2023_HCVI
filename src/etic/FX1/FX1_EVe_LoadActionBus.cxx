/****************************************************************************
  
   Created:   Dinesh Kumar
   
   Module:    FX1_EVe_LoadActionBus.cxx

   Description:

   History:
    
******************************************************************************/
#include <etic/EVe_LoadActionBus.hxx>
#include <math.h>
#ifdef TPA
#include <stdio.h>
#include <pattern_load.h>
#include <tpa_context.h>
#include <tpa_test_context.h>
#include <rtts_stubs.h>
#include <pattern_load.h>
#include <Segments.hxx>
#endif

static unsigned32  EVe_RMW_Masks_VX4[] = {
        0x77777777,
	0xFF777777,
	0xFFFF7777,
	0xFFFFFF77,
};

static unsigned32  EVe_RMW_Masks_VX4_end[] = {
        0x77777777,
	0x77FFFFFF,
	0x7777FFFF,
	0x777777FF,
};

static unsigned32  EVe_Write_Masks_VX4[] = {
    	0x77FFFFFF,
	0xFF77FFFF,
	0xFFFF77FF,
	0xFFFFFF77,
};

#if TPA


#define EVP_ACTION_BIT 0x80000000

void EVe_LoadActionBus::
Execute()
{
    int i = 0;
    TR_DEBUG0 (LOAD_PATTERN, BIT_14, 0, "Execute");

    int num_triggerids = PhysicalBoardIds->LargestDefined()+1;
    if (TR_DEBUG (LOAD_PATTERN, BIT_14, 0)) 
    {
        int num_rows = PhysicalBoardIds->LargestDefined() +1;
	fprintf (stdout, "NumTriggerIds = %d \n", num_rows);
	for (int row = 0; row < num_rows; row++)
	{
	    fprintf (stdout, "PhysicalBoardIds[%d] = ", row);
	    VIntArray& boarids = (*PhysicalBoardIds)[row];
	    int num_boards = boarids.LargestDefined() +1;
	    for (int board_index = 0; board_index < num_boards; board_index++)
	        fprintf (stdout, "%d, ", boarids[board_index]);
	    fprintf (stdout, "\n");
	}
    }


    if (Action == RESET_ACTION)
    {
	// There are 3 actions and each action on a different PEC.
	// Clear each PEC of it's actions.

	int32 phys_addr = PatternManagement::GetPidAddr (PatternID);
	int32 start_vector_address = Reset_Offset + phys_addr;
	int32 end_vector_address = start_vector_address + NumVectors;
	TR_DEBUG5 (LOAD_PATTERN, BIT_14, 0, "Reset_Offset = %d, Base_Load_Offset = %d, NumVectors = %d, start %d, end = %d", 
		   Reset_Offset, Base_Load_Offset, NumVectors, start_vector_address, end_vector_address);	
	if (EVr_VALID_PID (PatternID))
	{
	    //CPM Memory
	    if (cxt -> GpidArray [PatternID] != 0)
	    {
		// Save the current segment enable setting
		int32 cached_SEGEN = evReg.Read (SEGEN, 0) & EVr_SEGEN_DATA_MASK;
		int PatternVSegId = PatternManagement::GetVSegmentId (PatternID);
		if ((PatternVSegId != EVr_PT_SINGLE_SEGMENT_VSEGID) && (PatternVSegId != EVr_PT_INVALID_VSEGID)) {
		    // Set the current VirtualSegmentId for active segment
		    evReg.Write (VSEGEN, 0, PatternVSegId);
		} // if ((PatternVSegId != EVr_PT_SINGLE_SEGMENT_VSEGID) && ...)

		int32 start_addr_mod = start_vector_address & 0x3;
		int32 end_addr_mod = end_vector_address & 0x3;

		TR_DEBUG2 (LOAD_PATTERN, BIT_14, 0, "start_addr_mod=%d end_addr_mod= %d", start_addr_mod, end_addr_mod);
		
		evReg.Write (CBALL, 0, 0xC);  // Turn EXEC ON
		
		for (int trig_index = 0; trig_index < num_triggerids; trig_index++) {
  		    VIntArray& trig_boards = (*PhysicalBoardIds)[trig_index];
		    int num_boards = trig_boards.LargestDefined() +1;
		    for (int board_index = 0; board_index < num_boards; board_index++)
		    {
		        int32 act_resource = trig_boards[board_index];
			//Clear Action Data for each of the four boards
			int ii = 0;
			int vec_count = 0;
			evReg.Write (CPMPTR, 0, start_vector_address & ~0x3);
			if (start_addr_mod != 0) { // RMW 
			    evReg.Write (CBALL, 0, 0x8); // Turn EXEC OFF
			    unsigned32 act_data = evReg.Read (CTCCON, act_resource);
			    evReg.Write (CBALL, 0, 0xC);  // Turn EXEC ON
			    evReg.Write (CTCCON, act_resource, (act_data & EVe_RMW_Masks_VX4[start_addr_mod]));
			    vec_count = 4 - start_addr_mod;
			}

			int vecs_left = (NumVectors - vec_count - end_addr_mod);
			evReg.Write (CPMPTR, 0, (start_vector_address + vec_count));
			for (; ii < vecs_left; ii += 4)
			  {
			    evReg.Write (CBALL, 0, 0x8); // Turn EXEC OFF
			    unsigned32 act_data = evReg.Read (CTCCON, act_resource);
			    evReg.Write (CBALL, 0, 0xC);  // Turn EXEC ON
			    evReg.Write (CTCCON, act_resource, (act_data & EVe_RMW_Masks_VX4[0]));
			  }

			if ((end_addr_mod != 0) && (vec_count < NumVectors)) {  // RMW, check that not done by start mod.
			    evReg.Write (CPMPTR, 0, end_vector_address & ~0x3);
			    evReg.Write (CBALL, 0, 0x8); // Turn EXEC OFF
			    unsigned32 act_data = evReg.Read (CTCCON, act_resource);
			    evReg.Write (CBALL, 0, 0xC);  // Turn EXEC ON
			    evReg.Write (CTCCON, act_resource, (act_data & EVe_RMW_Masks_VX4_end[end_addr_mod]));		    
			}
		    }
		}
    
		//Turn EXEC bit off
		evReg.Write (CBALL, 0, 0x8);
		// Restore back the current segment enable setting
		evReg.Write (SEGEN, 0, cached_SEGEN | EVr_SEGEN_WRITE_BIT);
	    }
	    else
	    {
		//DPM is not setup for the Action Bus
		//DPM Memory
	    }
	} 
    }
    else if (Action == LOAD)
    {
	//Array Method
	if (Load_Offset == NULL)
	{
	    int32 num_offset = Load_Offset_Array->GetNumPoints ();
	    int32 num_actions = Actions_Array->GetNumPoints ();
	    const ev_ArrayInt *load_offset = Load_Offset_Array->GetConstIntArray();
	    const ev_ArrayInt *actions = Actions_Array->GetConstIntArray();
	    
	    //Array of data
	    if ((num_offset > 0) && (Load_Offset_Array != NULL))
	    {
		TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "Array_Execute_NumActions = %d", (int) NumActions);
		for (i = 0; i < NumActions; i++)
		{
		    TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "load_offset = %d", load_offset[i]);
		}
	    }

	    if ((num_actions > 0) && (Actions_Array != NULL))
	    {
		TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "Array_Execute_NumActions = %d", (int) NumActions);
		for (i = 0; i < NumActions; i++)
		{
		    TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "actions = %d", actions[i]);
		}
	    }
	}    

	//Integer Method
	else if (Load_Offset_Array == NULL)   
	{

	    if ((NumActions > 0) && (Load_Offset != NULL))
	    {
		TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "Int_Execute_NumActions = %d", NumActions);
		for (i = 0; i < NumActions; i++)
		{
		    TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "Int_Load_Offset = %d", Load_Offset[i]);
		}
	    }
	    
	    if ((NumActions > 0) && (Actions != NULL))
	    {
		TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "Int_Execute_NumActions = %d", NumActions);
		for (i = 0; i < NumActions; i++)
		{
		    TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "Int_Actions = %X", Actions[i]);
		}
	    }
		
	    //Checking the PatternID value
	    TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "patternID = %d", PatternID);

	    //Base_Load_Offset = offset of the pattern itself in the pattern memory. The sum of this
	    //offset and the load_offset would give you the address of the vector in the pattern memory
	    
	    //Checking the Exec_Mode Value
	    TR_DEBUG1 (LOAD_PATTERN, BIT_14, 0, "exec_mode is %d", Exec_Mode); 
	    
	    if (EVr_VALID_PID (PatternID))  
	    {
		//CPM or DPM Memory
		if (cxt -> GpidArray [PatternID] != 0) 
		{
		    // Save the current segment enable setting
		    int32 cached_SEGEN = evReg.Read (SEGEN, 0) & EVr_SEGEN_DATA_MASK;
		    int PatternVSegId = PatternManagement::GetVSegmentId (PatternID);
		    if ((PatternVSegId != EVr_PT_SINGLE_SEGMENT_VSEGID) && (PatternVSegId != EVr_PT_INVALID_VSEGID)) {
			// Set the current VirtualSegmentId for active segment
			evReg.Write (VSEGEN, 0, PatternVSegId);
		    } // if ((PatternVSegId != EVr_PT_SINGLE_SEGMENT_VSEGID) && ...)

		    int pat_addr = PatternManagement::GetPidAddr (PatternID);
		    int PhyAddr = pat_addr + Base_Load_Offset;
		    //CPM

		    VBitArray* actionbits = NULL;

		    TR_DEBUG0 (LOAD_PATTERN, BIT_14, 0, "CPM");
		    {
  		        int action_index = 0;
			int action_num = 0;
		        while (action_index < NumActions) 
			{
			    TR_DEBUG3 (LOAD_PATTERN, BIT_14, 0, "pat_addr=%d Base_Load_Offset=%d PhyAddr = %d", 
				       pat_addr, Base_Load_Offset, PhyAddr);

			    int32 mod4_addr = 0;
			    int32 mod4_offset = 0;
			    int shift_bits = 0;

			    // Need to get the mod4 address and the mod4 offset
			    // Write the action in the correct vector location.
			    // If DVM then put the action on the even vector always.
			    // Can only have 1 action for a pair of vectors in DVM.
			    mod4_addr = (Exec_Mode >= EVP_ExecuteDVM) ? 
				((PhyAddr + (Load_Offset[action_index] * 2)) & ~0x3) : 	((PhyAddr + Load_Offset[action_index]) & ~0x3);
			    mod4_offset = (Exec_Mode >= EVP_ExecuteDVM) ? 
				((PhyAddr + (Load_Offset[action_index] * 2)) & 0x3) : (PhyAddr + Load_Offset[action_index]) & 0x3;

			    shift_bits = 8 * (3 - mod4_offset);
			    
			    TR_DEBUG4 (LOAD_PATTERN, BIT_14, 0, "mod4_addr=%d mod4_offset=%d PhyAddr=%d Load_Offset=%d", 
				       mod4_addr, mod4_offset, PhyAddr, Load_Offset[action_index]);

			    int action = Actions[action_index];
			    if (action & EVP_EXTEND_BIT)
			      {
				// there are more than 29 actionbits set, fill the bit array with the bits
				actionbits = new VBitArray(&Actions[action_index+1],  (action&EVP_NUM_ELEMENTS_MASK));
				action_index += (action&EVP_NUM_ELEMENTS_MASK) +1; //point to the next entries Actions.
			      }
			    else
			      {
				// There are less than 30 actionbits set all the bits are in this word.
				actionbits = new VBitArray(&action, 1);
				action_index++;  // point to the next entry in the array
			      }

			    unsigned32 new_init= ((action & EVP_INIT_BIT) == EVP_INIT_BIT) ? (0x80 << shift_bits) : 0;
			    // index 0-3 contain resolved boards for action 1..4, index 4 and beyond are user trig/sync refs.
			    unsigned32 trig_offset = ((action & EVP_ACTION_BIT) == EVP_ACTION_BIT || num_triggerids < 4) ? 0 : 4;
			    
			    // process each of the bits that are set in the actionbits array.
			    evReg.Write (CPMPTR, 0, mod4_addr);
			    
			   
			    for (int trig_index = trig_offset; trig_index < num_triggerids; trig_index++) {
			        VIntArray& trig_boards = (*PhysicalBoardIds)[trig_index];
				int num_boards = trig_boards.LargestDefined() +1;
				for (int board_index = 0; board_index < num_boards; board_index++)
				{
				    unsigned32 newaction =  (actionbits->GetBit(trig_index-trig_offset) && new_init == 0) ? (0x8 << shift_bits) : 0;
				    int actresource = trig_boards[board_index];
				    unsigned32 actdata = evReg.Read (CTCCON, actresource) & EVe_Write_Masks_VX4[mod4_offset];
				    evReg.Write (CTCCON, actresource, actdata | newaction | new_init);
				}
			    }
			   
			
			    delete actionbits;

			    if (TR_DEBUG (LOAD_PATTERN, BIT_14, 0)) 
			    {
			        int32 trp = evReg.Read (CPMPTR, 0);
				fprintf (stdout, "Action Num=%d CPMPTR = %d\n", action_num, trp);
				for (int trig_index = 0; trig_index < num_triggerids; trig_index++) {
				    VIntArray& trig_boards = (*PhysicalBoardIds)[trig_index];
				    int num_boards = trig_boards.LargestDefined() +1;
				    for (int board_index = 0; board_index < num_boards; board_index++)
				    {
				        int actresource = trig_boards[board_index];
					int32 tr = evReg.Read (CTCCON, actresource);
					fprintf (stdout, "	CTCCON[%d (%d)] = %08X\n", trig_index, actresource,  tr);
				    }
				}
			    }

			    action_num++;
			}
		    }
		    // Restore back the current segment enable setting
		    evReg.Write (SEGEN, 0, cached_SEGEN | EVr_SEGEN_WRITE_BIT);
		}
		else
	        {
		    //DPM is not setup for the Action Bus
		    //DPM
		    TR_DEBUG0 (LOAD_PATTERN, BIT_14, 0, "DPM"); 
		}
	    }
	}
    }
}
#endif


