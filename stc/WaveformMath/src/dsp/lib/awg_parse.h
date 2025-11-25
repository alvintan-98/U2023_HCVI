#ifndef INCLUDED_AWG_PARSE


#ifndef INCLUDED_TEKSPD
#include "tekspd.h"	
#ifndef INCLUDED_TEKSPD
#define INCLUDED_TEKSPD
#endif
#endif


#define ADIF_FILE -99	/* error return code local to the .WAV reader */


#define AMPLITUDE_TOK 301
#define AWG_TOK 302	
#define COUNT_TOK 303
#define CYCLE_LENGTH_TOK 304
#define CYCLES_TOK 305
#define LENGTH_TOK 306
#define NAME_TOK 307
#define OFFSET_TOK 308
#define PACKET_TOK 309
#define LOOP_TOK 310
#define REPEAT_TOK 311
#define WAIT_TOK 312
#define SIZE_TOK 313
#define VERSION_TOK 314
#define DEC_TOK 315
#define DOUBLE_TOK 316
#define HEX_TOK 317
#define STRING_TOK 318
#define SCALE_TOK 319
#define NUM_PACKETS_TOK 320
#define SEQUENCE_TOK 321
#define COMMENT_TOK 322

#define TYPE_TOK 323
#define ADIF_TOK 332
#define BINARY_TOK 333
#define DATE_TOK 334
#define TIME_TOK 335
#define PATTERN_TOK 336
#define PATTERN_END_TOK 337



static ERRORTYPE	awg_parse();
static ERRORTYPE	awg_versionProd();
static ERRORTYPE	awg_nameProd();
static ERRORTYPE	awg_sizeProd();
static ERRORTYPE	awg_amplitudeProd();
static ERRORTYPE	awg_offsetProd();
static ERRORTYPE	awg_scaleProd();
static ERRORTYPE	awg_cyclesProd();
static ERRORTYPE	awg_numPacketsProd();
static ERRORTYPE	awg_packetProd();
static ERRORTYPE	awg_sequenceProd();

extern void	awg_action_error();
extern void	awg_action_start();
extern void	awg_action_finish();
extern void	awg_action_setName();
extern void	awg_action_setSize();
extern void	awg_action_setAmplitude();
extern void	awg_action_setOffset();
extern void	awg_action_setScale();
extern void	awg_action_setCycles();
extern void	awg_action_setNumPackets();
extern void	awg_action_declarePacket();
extern void	awg_action_setPacketName();
extern void	awg_action_setPacketData();
extern void	awg_action_packetRepeat();
extern void	awg_action_packetWait();
extern void	awg_action_packetLoop();
extern void	awg_lexHex();
extern void	awg_lexNormal();

extern AWGSTYPE	*getawglval();

extern
void      awg_syntaxError(char*, void(*)(char*));
extern 
ERRORTYPE Awg_parse();
#ifndef INCLUDED_AWG_PARSE
#define INCLUDED_AWG_PARSE
#endif
#endif
