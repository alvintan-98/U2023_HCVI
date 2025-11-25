/*
  History:
    06-17-97   vas   Revised for improved register R/W handling (SPR LTXtr11584)
    07-17-97   vas   Revised for Delta NT (SPR LTXtr12059)
*/ 

#include <evR_TpatTimeset.hxx>

/***************** Put exception definitions here **************************/
static struct {
	reg_names Reg;
	evR_TpatTimeset::TimesetType Type;
	evR_TpatTimeset::ReadWriteType RW_Type;
} evR_exceptions[] = {
  // add code here for DeltaNT
    { FIRST_REG         , evR_TpatTimeset::EndOfList     ,  evR_TpatTimeset::WriteType}
};



/* -------------------------- Member functions for evR_TpatTimeset -------------------------- */

int evR_TpatTimeset::
FindCount(int32 Value)
{
	int count = (Value / Period) + ((Value % Period) != 0 ?  1 : 0);
	return count;
}


evR_TpatTimeset::
evR_TpatTimeset( AnalogDigitalType analogdigital, ReadWriteType rw_type, TimesetType timeset, 
	int32 period, int32 cycle, int32 rw_offset, int32 rw_width, int32 tclk_offset, int32 tclk_width)  :
		AnalogDigital(analogdigital),
		RW_Type(rw_type),
		Timeset(timeset),
		Period(period),
		Cycle(cycle),
		RW_Offset(rw_offset),
		RW_Width(rw_width),
		TCLK_Offset(tclk_offset),
		TCLK_Width(tclk_width)
{
	TR_DEBUG9(TR_DWN_TPAT_TIM, BIT_16, 0,
		"evR_TpatTimeset::evR_TpatTimeset(%d, %d, %d, %d, %d, %d, %d, %d, %d) ",
		AnalogDigital, Timeset, Period, Cycle, RW_Type, RW_Offset, RW_Width, 
		TCLK_Offset, TCLK_Width);

	/* Do a brief check of the values to make sure it is right */
	EV_WARNING4( ((RW_Offset + RW_Width) <= Cycle), 
		"evR_TpatTimeset: invalid bus timing: (RW_Offset(%d)+RW_Width(%d))(%d) > Cycle(%d)",
		RW_Offset, RW_Width, RW_Offset+RW_Width, Cycle);
	EV_WARNING4( ((TCLK_Offset + TCLK_Width) <= Cycle), 
		"evR_TpatTimeset: invalid bus timing: (TCLK_Offset(%d)+TCLK_Width(%d))(%d) > Cycle(%d)",
		TCLK_Offset, TCLK_Width, TCLK_Offset+TCLK_Width, Cycle);

	EV_WARNING0( Period > 0, "evR_TpatTimeset: clock period must be greater than 0");
	


	{ /* clear everything off */
		for(int cnt = 0; cnt < TGEN_Size; cnt++) {
			TimesetValue[cnt] = 0;
		}
	}

	{ /* Put the TREAD or TWRITE waveform in */
		int offset = FindCount(	RW_Offset );
		int width = FindCount ( RW_Width );
		
		for(; width > 0; width--) {
			TimesetValue[offset++] |= (unsigned char) (RW_Type == WriteType ? 0x8 : 0x4);
		}
	}

	{ /* Put the TCLK waveform in */
		int offset = FindCount ( TCLK_Offset );
		int width = FindCount ( TCLK_Width );
		
		for(; width > 0; width--) {
			TimesetValue[offset++] |= (unsigned char) 0x2;
		}
	}

	{ /* Put the TMARKER waveform in */
		int offset = FindCount(Cycle);
		
		/* since the cycle ends one period after the TMARKER goes high, */
		/* TMARKER need to be set 3 period before the end of cycle ? */
		TimesetValue[offset-3] |= (unsigned char) 0x1;
	}
	
	TR_DEBUG0(TR_DWN_TPAT_TIM, BIT_16, 0,"evR_TpatTimeset::evR_TpatTimeset() Done");
}


evR_TpatTimeset::
~evR_TpatTimeset()
{
	TR_DEBUG1(TR_DWN_TPAT_TIM, BIT_16, 0,"evR_TpatTimeset::~evR_TpatTimeset() Timeset-%d",Timeset);
	{ /* clear everything off */
		for(int cnt = 0; cnt < TGEN_Size; cnt++) {
			TimesetValue[cnt] = 0;
		}
	}

	Timeset = EndOfList;
}


int evR_TpatTimeset::
DebugDump(FILE *outfile)
{
	fprintf(outfile,"\nevR_TpatTimeset:: Timeset = %3d for %7s bus ",  Timeset, 
		EV_NS((AnalogDigital == AnalogType ? "Analog" : 
			(AnalogDigital == DigitalType ? "Digital": "-NA-"))));
	fprintf(outfile,"clock period = %3d ns\n", Period);

	fprintf(outfile,"\t(%5d %5d %5d %5d %5d)\n",Cycle,RW_Offset,RW_Width,TCLK_Offset,TCLK_Width);

	fprintf(outfile,"Cycle = %5d ns %5s line starts %5d ns into cycle and lasts %5d ns\n", 
		FindCount(Cycle) * Period, 
		EV_NS((RW_Type == WriteType ? "Write" : (RW_Type == ReadType ? "Read" : "-NA-"))),
		FindCount(RW_Offset) * Period , FindCount(RW_Width) * Period);
	fprintf(outfile,"\tTCLK starts %5d ns into cycle and lasts %5d ns wide\n",
		FindCount(TCLK_Offset) * Period, FindCount(TCLK_Width) * Period);

	int length = FindCount(Cycle);
	{ /* Put the numbers in */
		fprintf(outfile, "          ");
		for(int cnt = 0; cnt < length + 10 ; cnt++) {
			fprintf(outfile,"%1X",cnt & 0xF);
		}
		fprintf(outfile,"\n");
	}

	{ /* Put the TREAD waveform in */
		fprintf(outfile, "TREAD   : ");
		for(int cnt = 0; cnt < length + 10 ; cnt++) {
			fprintf(outfile,"%c", ((TimesetValue[cnt] & 0x4) ? 'T' : '_'));
		}
		fprintf(outfile,"\n");
	}

	{ /* Put the TWRITE waveform in */
		fprintf(outfile, "TWRITE  : ");
		for(int cnt = 0; cnt < length + 10 ; cnt++) {
			fprintf(outfile,"%c", ((TimesetValue[cnt] & 0x8) ? 'T' : '_'));
		}
		fprintf(outfile,"\n");
	}

	{ /* Put the TCLK waveform in */
		fprintf(outfile, "TCLK    : ");
		for(int cnt = 0; cnt < length + 10 ; cnt++) {
			fprintf(outfile,"%c", ((TimesetValue[cnt] & 0x2) ? 'T' : '_'));
		}
		fprintf(outfile,"\n");
	}

	{ /* Put the TMARKER waveform in */
		fprintf(outfile, "TMARKER : ");
		for(int cnt = 0; cnt < length + 10 ; cnt++) {
			fprintf(outfile,"%c", ((TimesetValue[cnt] & 0x1) ? 'T' : '_'));
		}
		fprintf(outfile,"\n");
	}
	

	return 0;
}


/* -------------------------- End Member functions for evR_TpatTimeset -------------------------- */



/* -------------------------- Member functions for evR_TpatOverlay -------------------------- */



evR_TpatOverlay::
evR_TpatOverlay()
{
	
	TR_DEBUG0(TR_DWN_TPAT_TIM, BIT_16, 0,"evR_TpatOverlay::evR_TpatOverlay()");
	for(int cnt = 0; cnt < MAX_TPAT; cnt++) {
		LoadedToTPAT[cnt] = 0;
	}
	TR_DEBUG0(TR_DWN_TPAT_TIM, BIT_16, 0,"evR_TpatOverlay::evR_TpatOverlay() Done");
}

evR_TpatOverlay::
~evR_TpatOverlay()
{
	
	TR_DEBUG0(TR_DWN_TPAT_TIM, BIT_16, 0,"evR_TpatOverlay::~evR_TpatOverlay()");
	for(int cnt = 0; cnt < MAX_TPAT; cnt++) {
		LoadedToTPAT[cnt] = 0;
	}
	TR_DEBUG0(TR_DWN_TPAT_TIM, BIT_16, 0,"evR_TpatOverlay::~evR_TpatOverlay() Done");
}
extern uintptr_t ev_TPAT_Register_Pointer; // Hack need to be in tpa.h
extern uintptr_t ev_TLBD_Pointer; // Hack need to be in tpa.h
extern uintptr_t ev_TPAT_Memory_Pointer; // Hack need to be in tpa.h  



/* -------------------------- End Member functions for evR_TpatOverlay -------------------------- */
