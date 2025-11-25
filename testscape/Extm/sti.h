#ifndef STI_H
#define STI_H


static const char sti_sccsid[] = "%Z%\t%M% - %I% - %G%";

#define STI_INSTRUMENT_OVI   0
#define STI_INSTRUMENT_AWG   1
#define STI_INSTRUMENT_DIG   2
#define STI_INSTRUMENT_RF    3
#define STI_INSTRUMENT_RFDIG 5
#define STI_INSTRUMENT_DDP   4
#define STI_INSTRUMENT_DTMU  6
#define STI_INSTRUMENT_PMU   7
#define STI_INSTRUMENT_CX    8

/* Allow for 4096 opcodes in each instrument
   Just picked number out of air. Need to make
   sure we have plenty so when we add a new one, we
   don't have compatability issues with binary
   version of old programs
   */
#define STI_GLOBAL_OPCODES  (EXTM_FIRST_API_OPCODE)
#define OVI_FIRST_OPCODE    (STI_GLOBAL_OPCODES+1024) 
#define DSP_FIRST_OPCODE    (OVI_FIRST_OPCODE+1024)
#define RF_FIRST_OPCODE     (DSP_FIRST_OPCODE+1024)
#define DDP_FIRST_OPCODE    (RF_FIRST_OPCODE+1024)
#define DTMU_FIRST_OPCODE   (DDP_FIRST_OPCODE+1024)
#define CX_FIRST_OPCODE     (DTMU_FIRST_OPCODE+1024)
#define PPVI_FIRST_OPCODE   (CX_FIRST_OPCODE+1024)
#define WDS_FIRST_OPCODE    (PPVI_FIRST_OPCODE+1024)
#define AWGHS_FIRST_OPCODE  (WDS_FIRST_OPCODE+1024)
#define HVVI_FIRST_OPCODE   (AWGHS_FIRST_OPCODE+1024)
#define FCS_FIRST_OPCODE    (HVVI_FIRST_OPCODE+1024)
#endif
