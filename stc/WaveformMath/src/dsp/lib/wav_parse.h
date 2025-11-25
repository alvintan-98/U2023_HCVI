#ifndef INCLUDED_WAV_PARSE


#ifndef INCLUDED_TEKSPD
#include "tekspd.h"
#ifndef INCLUDED_TEKSPD
#define INCLUDED_TEKSPD
#endif
#endif


#define ADIF_FILE -99	/* error return code local to the .WAV reader */


#define ADIF_TOK	302
#define AMPLITUDE_TOK	304
#define AWG_TOK		306
#define BINARY_TOK	308
#define COMMENT_TOK	310
#define CRECT_TOK	312
#define DATE_TOK	316
#define DEC_TOK		318
#define DOUBLE_TOK	322
#define HEX_TOK		324
#define LENGTH_TOK	326
#define MARKER_TOK	328
#define NAME_TOK	330
#define OFFSET_TOK	331
#define PATTERN_END_TOK	332
#define PATTERN_TOK	334
#define PH_UNITS_TOK	336
#define POLAR_TOK	338
#define RLONG_TOK	340
#define RRECT_TOK	342
#define SAMPLE_INT_TOK	344
#define SCALE_TOK	346
#define SIZE_TOK	348
#define STRING_TOK	350
#define TIME_TOK	352
#define TYPE_TOK	354
#define VERSION_TOK	356
#define WAV_TOK		358
#define X_UNITS_TOK	360
#define Y_UNITS_TOK	362

extern void      wav_action_error();
extern void      wav_action_start();
extern void      wav_action_finish();
extern void      wav_action_setName();
extern void      wav_action_setSize();
extern void      wav_action_setAmplitude();
extern void      wav_action_setOffset();
extern void      wav_action_setNumPackets();
extern void      wav_action_declarePacket();
extern void      wav_action_setPacketName();
extern void      wav_action_setPacketData();
extern void      wav_action_packetRepeat();
extern void      wav_action_packetWait();
extern void      wav_action_packetLoop();
extern void      wav_lexHex();
extern void      wav_lexNormal();

extern WAVSTYPE	*getwavlval();
extern void      wav_syntaxError(char*);

extern ERRORTYPE Wav_parse(FILE*,WAVEFORM*,mk_list**);

#ifndef INCLUDED_WAV_PARSE
#define INCLUDED_WAV_PARSE
#endif
#endif
