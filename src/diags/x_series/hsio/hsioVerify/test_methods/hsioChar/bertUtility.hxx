/**************************************************************************
Version 1.00
Copyright (C) 2003  LTX-Credence      

**************************************************************************/
#define OUR_SCOPE_IP            "10.3.6.146"

#define AGILENT_BERT_SERVER_PORT  1861	/* as defined N4901B */
#define AGILENT_BERT_GPIB_ADDRESS  14   /* as defined by N4901B */
#define AGILENT_N490X_SETTLING_DELAY 50

//BERT
#define MAX_BUF			512
#define GPIB_BERT_ID	        "Agilent Technologies,N4901B"

class StiGpib;

char *itoa(int n, char *s);
char *dtoa(double n, char *s);
int prog_Agilent_Bert_PG(StiGpib* gpib, const char *);
int init_gpib(StiGpib* gpib, int, const char *, const char *);
int prog_Agilent_Bert_PG_UPAT(StiGpib* gpib, const char *);
int setup_Agilent_Bert_PG(StiGpib* gpib, bool coupleflag);
int prog_GPIB(StiGpib* gpib, int, const char *);


#define BERT_EOI_FLAG				0x01
#define AGILENT_BERT_SRQ_FLAG			0x08
#define AGILENT_BERT_CLEAR_FLAG			0x10
#define AGILENT_BERT_LOCKOUT_FLAG		0x20
#define AGILENT_BERT_REMOTE_FLAG		0x40
#define AGILENT_BERT_DATA_FLAG			0x80
#define AGILENT_BERT_READ_TIME_OUT		10
