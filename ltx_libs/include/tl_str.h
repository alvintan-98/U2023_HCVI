/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/* tl_str.h - Functions used to convert tmu plus opcodes to test list strings
 *
 *  Revision History:
 *
 *  96-11-07  ctucker Created
 */


extern TEXT *edge2str(BYTE edge);
extern TEXT *on2str(BYTE on);
extern TEXT *start_stop2str(BYTE start_stop);
extern TEXT *arm_seq2str(BYTE arm_seq);
extern TEXT *arm_mode2str(BYTE arm_mode);
extern TEXT *func2str(BYTE func);
extern TEXT *channel2str(BYTE channel);
extern TEXT *waveform2str(BYTE waveform);
extern VOID swap(LWORD *f, LWORD n);








