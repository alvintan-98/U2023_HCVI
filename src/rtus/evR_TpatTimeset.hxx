#ifndef __evR_TpatTimeset_HXX
#define __evR_TpatTimeset_HXX

#include <stdio.h>
#include <rtus_stubs.h>



class evR_TpatTimeset {
	public:
		/* Timeset types and numbers (correspond to locations in the TPAT) */
		enum TimesetType {
			/* Digital */
			DigitalDefault_Read 	= 0,
			DigitalDefault_Write 	= 1,
			VMOD_Read		= 2,
			VMOD_DPM_Write		= 3,
			FARM_PTR_Write		= 4,
			/* Analog */
			AnalogDefault_Read	= 128,
			AnalogDefault_Write	= 130,
			TestHead_Read		= 129,
			TestHead_Write		= 131,
			/* End */
			EndOfList		= 256
		};
			

		/* Markers to determine if the Timeset is for the Analog or Digital bus */
		enum AnalogDigitalType {
			AnalogType	= 0,
			DigitalType	= 1
		};

		/* Markers to determine if the Timeset is for Read or Write cycles */
		enum ReadWriteType {
			ReadType 	= 11,
			WriteType	= 12
		};


		

		AnalogDigitalType	AnalogDigital;
		TimesetType		Timeset;
		int32			Period;
		int32			Cycle;	/* Cycle time */
		ReadWriteType		RW_Type;
		int32			RW_Offset;
		int32			RW_Width;
		int32			TCLK_Offset;
		int32			TCLK_Width;


		evR_TpatTimeset(AnalogDigitalType analogdigital, 
				ReadWriteType rw_type,
				TimesetType timeset, 
				int32 period,
				int32 cycle,
				int32 rw_offset,
				int32 rw_width,
				int32 tclk_offset,
				int32 tclk_width);


		~evR_TpatTimeset();


		int DebugDump(FILE *outfile = stderr);
		

	private:
		enum SizeType {
			TGEN_Size 		= 256,
			TGEN_LocationSize 	= 256
		};

		/* Contains the bytes to be loaded into the TPAT */
		unsigned char TimesetValue[TGEN_Size]; 

		int FindCount(int32 Value);

};



class evR_TpatOverlay {
	private:
		int LoadedToTPAT[MAX_TPAT];	/*  1 == TPAT is loaded */

	public:
		evR_TpatOverlay();
		~evR_TpatOverlay();
		int DebugDump(int instance); /* This is really dumping the hardware content !!! */
};



#endif /* __evR_TpatTimeset_HXX */

