#ifndef TR_MAGIC_H
#define TR_MAGIC_H
/***********************************************************
	File: tr_magic.h
	Created: Don Organ, November 14, 1988
	Purpose: Defines the "magic numbers" that are
		used as a means a integrity verification.
		An extra field may be defined in a C struct
		and assigned the appropriate value defined
		below. This field should not be changed by
		any SW. Other routines that are passed this
		struct can check this field to be sure that
		it matches the expected value. (i.e. the
		struct didn't get clobbered, or the wrong
		type of struct wasn't passed).
 *************************************************************/
enum  magic_number {
	TR_FIRST_MAGIC = 0x1234,
	TR_FIFO_MAGIC,
	TR_PACKET_MAGIC,
	TR_LOG_RTLS_MAGIC,
	TR_VERILOG_MAGIC,
	TP_REC_T_MAGIC,
	TPA_CXT_MAGIC,
	TPA_DPR_MAGIC,

	EV_SS_HEAD_MAGIC,	/* for the Stored State header block */
	EV_SB_MAGIC,		/* for the Stored Block header */

	TR_LAST_MAGIC
	};

#endif

