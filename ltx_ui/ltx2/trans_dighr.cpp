//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// trans_dighr.c
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2009-08-27 jvf   SPR 126546 - created 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "include/trans_dighr.h"
#include <string.h> 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"  
#include "include/trans_expr.h"
#include "include/translator.h"
#include "include/translator_defs.h"
#include "include/globals.h"
#include "include/lex.h"
#include "/vobs/testscape/Extm/extm_opcodes.h"
#include "include/trans_extm.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DECLARATIONS / DEFINITIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
static LWORD status = 0;
static char* pins;
static char* spaces;
static const char *last_wave = "";

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STATEMENTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLEAR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_clear_dighr_waveforms( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
{
  fprintf (prgf, "%s%sDSP.DeleteAllWaveforms();\n", spaces, status ? "//":"");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_connect_dighr_to(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  unsigned long long flag1 = *(unsigned long long *)(&(xlt_fp->elist)->expr->value.vals.dn);

  // look for path and mode
  const char *path = "DUT";
  if (flag1 & flag_connect_dighr_to_aux)
    path = "AUX";
  else if (flag1 & flag_connect_dighr_to_ana)
    path = "ANA";
  else if (flag1 & flag_connect_dighr_to_cal)
  {
    fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable connect dighr to cal syntax found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
    return;
  }
  const char *mode = "SE";
  if (flag1 & flag_connect_dighr_to_bal)
    mode =  "DIFF";

  // generate unison code
  fprintf (prgf, "%s%sDSP.Connect(%s, DSP_TO_%s, DSP_MODE_%s);\n", spaces, status ? "//":"", pins, path, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DISABLE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_disable_dighr_marker(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  unsigned long long flag1 = *(unsigned long long *)(&(xlt_fp->elist)->expr->value.vals.dn);

  // look for marker
  const char *marker = "ALL";
  if (flag1 & flag_enable_dighr_marker_marker1)
    marker = "1";
  else if (flag1 & flag_enable_dighr_marker_marker2)
    marker = "2";

  // generate unison code
  fprintf (prgf, "%s%sDSP.DisableMarker(%s, DSP_MARKER_%s);\n", spaces, status ? "//":"", pins, marker);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DISCONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_disconnect_dighr_disconnect(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // generate unison code
  fprintf (prgf, "%s%s// SUGGESTED SYNTAX - CHOOSE 1 OF THE FOLLOWING 3 POSSIBLE STATEMENTS\n", spaces, status ? "//":"");
  fprintf (prgf, "%s%s//DSP.Disconnect(%s, DSP_TO_DUT);\n", spaces, status ? "//":"", pins);
  fprintf (prgf, "%s%s//DSP.Disconnect(%s, DSP_TO_AUX);\n", spaces, status ? "//":"", pins);
  fprintf (prgf, "%s%s//DSP.Disconnect(%s, DSP_TO_ABUS);\n", spaces, status ? "//":"", pins);
  fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable disconnect dighr syntax found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ENABLE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_enable_dighr_marker(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  unsigned long long flag1 = *(unsigned long long *)(&(xlt_fp->elist)->expr->value.vals.dn);

  // look for marker
  const char *marker = "ALL";
  if (flag1 & flag_enable_dighr_marker_marker1)
    marker = "1";
  else if (flag1 & flag_enable_dighr_marker_marker2)
    marker = "2";

  // generate unison code
  fprintf (prgf, "%s%sDSP.EnableMarker(%s, DSP_MARKER_%s);\n", spaces, status ? "//":"", pins, marker);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_generate_dighr_trigger(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  fprintf (prgf, "%s%sDSP.Start(%s);\n", spaces, status ? "//":"", pins);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_initialize_dighr_hardware(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  fprintf (prgf, "%s%s// SUGGESTED SYNTAX - ADD PINS\n", spaces, status ? "//":"");
  fprintf (prgf, "%s%s//DSP.Initialize(<pins>);\n", spaces, status ? "//":"");
  fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable initialize dighr syntax found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LOAD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_load_dighr_cal_factors(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable load dighr cal factors syntax found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_measure_dighr_for_(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp = xlt_fp->elist;
  unsigned long long flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;
  xel_tmp = xel_tmp->next;

  // look for waveform
  const char *wave = "\"<wave>\"";
  if (flag1 & flag_measure_dighr_for__waveform)
  {
    xel_tmp = xel_tmp->next;
    wave = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;
  }
  last_wave = wave;

  // look for for ... points
  char* points = xel_tmp->expr_str;
  xel_tmp = xel_tmp->next;

  // look for timeout
  const char *timeout = "";
  if (flag1 & flag_measure_dighr_for__timeout)
  {
    timeout = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;
  }

  // look for sync1 - sync8
  if (flag1 & flag_measure_dighr_for__sync)
  {
    fprintf (prgf, "%s%s// SUGGESTED SYNTAX - USE SYNCREF INSTEAD\n", spaces, status ? "//":"");
    fprintf (prgf, "%s%s//DSP.ConnectTrigger(\"<syncref>\", DSP_TRIGGER_START, %s);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%s//DSP.Select(%s, %s);\n", spaces, status ? "//":"", wave, pins);
    fprintf (prgf, "%s%s//DSP.Prepare();\n", spaces, status ? "//":"");
    fprintf (prgf, "%s%s//DSP.Start(%s);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable measure dighr trigger on syncn syntax found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
    return;
  }

  // look for syncref
  const char *syncref = "";
  if (flag1 & flag_measure_dighr_for__syncref)
  {
    xel_tmp = xel_tmp->next;
    syncref = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;
  }

  // look for sync
  if (flag1 & flag_measure_dighr_for__syncnum)
  {
    fprintf (prgf, "%s%s// SUGGESTED SYNTAX - USE SYNCREF INSTEAD\n", spaces, status ? "//":"");
    fprintf (prgf, "%s%s//DSP.ConnectTrigger(\"<syncref>\", DSP_TRIGGER_START, %s);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%s//DSP.Select(%s, %s);\n", spaces, status ? "//":"", wave, pins);
    fprintf (prgf, "%s%s//DSP.Prepare();\n", spaces, status ? "//":"");
    fprintf (prgf, "%s%s//DSP.Start(%s);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable measure dighr trigger on sync syntax found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
    return;
  }

  // generate unison code
  fprintf (prgf, "%s%sDSP.DefineWaveform(%s, %s);\n", spaces, status ? "//":"", wave, pins);
  fprintf (prgf, "%s%sDSP.SetPoints(%s, %s);\n", spaces, status ? "//":"", wave, points);
  if (flag1 & flag_measure_dighr_for__timeout)
    fprintf (prgf, "%s%sDSP.SeTimeout(%s);\n", spaces, status ? "//":"", timeout);
  else if (flag1 & flag_measure_dighr_for__syncref)
    fprintf (prgf, "%s%sDSP.ConnectTrigger(%s, DSP_TRIGGER_START, %s);\n", spaces, status ? "//":"", pins, syncref);
  fprintf (prgf, "%s%sDSP.Select(%s, %s);\n", spaces, status ? "//":"", wave, pins);
  fprintf (prgf, "%s%sDSP.Prepare();\n", spaces, status ? "//":"");
  if (!((flag1 & flag_measure_dighr_for__sw_trigger) || (flag1 & flag_measure_dighr_for__software_trigger)))
    fprintf (prgf, "%s%sDSP.Start(%s);\n", spaces, status ? "//":"", pins);
  if (flag1 & flag_measure_dighr_for__timeout)
  {
    fprintf (prgf, "%s%s%s = DSP.Wait(%s);\n", spaces, status ? "//":"", translate_single_arg((&(s->cont->cont->typ.proc))->args), pins);
    fprintf (prgf, "%s%sDSP.ReadWaveform(%s, %s, %s, UTL_VOID);\n", spaces, status ? "//":"", wave, pins, translate_single_arg((&(s->cont->typ.proc))->args));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_read_dighr_for_(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp = xlt_fp->elist;
  unsigned long long flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;
  xel_tmp = xel_tmp->next;

  // look for points, waveform and timeout
  const char *points = "";
  const char *wave = "\"<wave>\"";
  if (flag1 & flag_read_dighr_for__for_)
    points = xel_tmp->expr_str;
  else if (flag1 & flag_read_dighr_for__waveform)
  {
    xel_tmp = xel_tmp->next;
    wave = xel_tmp->expr_str;
  }
  xel_tmp = xel_tmp->next;
  char* timeout = xel_tmp->expr_str;

  // generate unsion code
  fprintf (prgf, "%s%sDSP.SeTimeout(%s);\n", spaces, status ? "//":"", timeout);
  fprintf (prgf, "%s%s%s = DSP.Wait(%s);\n", spaces, status ? "//":"", translate_single_arg((&(s->cont->cont->typ.proc))->args), pins);
  if (flag1 & flag_read_dighr_for__waveform)
    fprintf (prgf, "%s%sDSP.ReadWaveform(%s, %s, %s, UTL_VOID);\n", spaces, status ? "//":"", wave, pins, translate_single_arg((&(s->cont->typ.proc))->args));
  else
    fprintf (prgf, "%s%sDSP.ReadWaveform(%s, %s, 0, %s, %s, UTL_VOID);\n", spaces, status ? "//":"", wave, pins, points, translate_single_arg((&(s->cont->typ.proc))->args));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// READ MARKER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_read_dighr_marker(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp= xlt_fp->elist;
  unsigned long long flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;
  unsigned long long flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;

  // look for marker, waveform, points and timeout
  const char *marker = "ALL";
  const char *points = "";
  const char *wave = "\"<wave>\"";
  if (flag1 & flag_read_dighr_marker_marker1)
    marker = "1";
  else if (flag1 & flag_read_dighr_marker_marker2)
    marker = "2";
  if (flag1 & flag_read_dighr_marker_for_m)
  {
    points = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;
  }
  else if (flag1 & flag_read_dighr_marker_waveform)
  {
    xel_tmp = xel_tmp->next;
    wave = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;
  }
  char* timeout = xel_tmp->expr_str;

  // generate unison code
  fprintf (prgf, "%s%sDSP.SeTimeout(%s);\n", spaces, status ? "//":"", xel_tmp->expr_str);
  fprintf (prgf, "%s%s%s = DSP.Wait(%s);\n", spaces, status ? "//":"", translate_single_arg((&(s->cont->cont->typ.proc))->args), pins);
  fprintf (prgf, "%s%sDSP.ReadMarkers(%s, %s, DSP_MARKER_%s, %s, UTL_VOID);\n", spaces, status ? "//":"", wave, pins, marker, translate_single_arg((&(s->cont->typ.proc))->args));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET DUT CLOCK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_set_dighr_dut_clock(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp = xlt_fp->elist;
  unsigned long long flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;
  xel_tmp = xel_tmp->next;

  // look for rate and mode
  const char *rate = "";
  const char *mode = "";
  if (flag1 & flag_set_dighr_dut_clock_to)
  {
    rate = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;
    mode = !strcmp(xel_tmp->expr_str, "1") ? (char*)"DSP_CLOCK_MODE_SINE" : (char*)"DSP_CLOCK_MODE_SQUARE";
  }

  // generate unison code
  if (flag1 & flag_set_dighr_dut_clock_off)
    fprintf (prgf, "%s%sDSP.SetOutputClock(%s, DSP_CLOCK_MODE_OFF);\n", spaces, status ? "//":"", pins);
  else
    fprintf (prgf, "%s%sDSP.SetOutputClock(%s, %s, %s);\n", spaces, status ? "//":"", pins, mode, rate);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET FILTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_set_dighr_filter(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  unsigned long long flag1 = *(unsigned long long *)(&(xlt_fp->elist)->expr->value.vals.dn);

  // look for lowpass and bandpass filters
  const char *filter = "BYPASS";
  const char *br_filter = "BYPASS";
  if (flag1 & flag_set_dighr_filter_antialias)
    filter = "LOW_PASS";
  else if (flag1 & flag_set_dighr_filter_noise_reduction)
    filter = "NOISE";
  if (flag1 & flag_set_dighr_filter_notch)
    br_filter = "BAND_REJECT";

  // generate unison code
  fprintf (prgf, "%s%s// PLEASE CHECK WAVEFORM NAME - USING LAST ONE FOUND\n", spaces, status ? "//":"");
  fprintf (prgf, "%s%sDSP.SetFilter(%s, DSP_FILTER_%s, 0.0);\n", spaces, status ? "//":"", last_wave, filter);
  fprintf (prgf, "%s%sDSP.SetBandRejectFilter(%s, DSP_FILTER_%s);\n", spaces, status ? "//":"", last_wave, br_filter);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_set_dighr_offset(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp = xlt_fp->elist;
  xel_tmp = xel_tmp->next;
  unsigned long long flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;

  // look for variable
	if (flag2)
	{
    xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;
  }

  // generate unison code
  fprintf (prgf, "%s%sDSP.SetOffset(%s, %s);\n", spaces, status ? "//":"", last_wave, xel_tmp->expr_str);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET RANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_set_dighr_range(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp = xlt_fp->elist;
  xel_tmp = xel_tmp->next;
  unsigned long long flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;

  // look for range
  if (flag2)
  {
    xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;
  }

  // generate unison code
  fprintf (prgf, "%s%sDSP.SetRange(%s, %s);\n", spaces, status ? "//":"", last_wave, xel_tmp->expr_str);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET SAMPLE CLOCK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_set_dighr_sample_clock(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp = xlt_fp->elist;
  unsigned long long flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;
  xel_tmp = xel_tmp->next;

  // look for syncn, syncref or sync
  if (flag1 & flag_set_dighr_sample_clock_sync)
  {
    fprintf (prgf, "%s%s// SUGGESTED SYNTAX - USE SYNCREF INSTEAD\n", spaces, status ? "//":"");
    fprintf (prgf, "%s%s//DSP.SetClockSource(%s, DSP_CLOCK_SYNCBUS);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%s//DSP.SetClockSourceSyncRef(%s, <syncref>);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable measure dighr trigger on sync found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
    return;
  }
  else if (flag1 & flag_set_dighr_sample_clock_syncref)
    xel_tmp = xel_tmp->next;
  else if (flag1 & flag_set_dighr_sample_clock_syncnum)
  {
    fprintf (prgf, "%s%s// SUGGESTED SYNTAX - USE SYNCREF INSTEAD\n", spaces, status ? "//":"");
    fprintf (prgf, "%s%s//DSP.SetClockSource(%s, DSP_CLOCK_SYNCBUS);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%s//DSP.SetClockSourceSyncRef(%s, <syncref>);\n", spaces, status ? "//":"", pins);
    fprintf (prgf, "%s%sIO.Print(stdout, \"CADXLT: %%s:%%d: Untranslatable measure dighr trigger on sync found\\n\", __FILE__, __LINE__);\n", spaces, status ? "//":"");
    return;
  }

  // generate unison syntax
  fprintf (prgf, "%s%sDSP.SetClockSource(%s, DSP_CLOCK_SYNCBUS);\n", spaces, status ? "//":"", pins);
  fprintf (prgf, "%s%sDSP.SetClockSourceSyncRef(%s, %s);\n", spaces, status ? "//":"", pins, xel_tmp->expr_str);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET SAMPLE RATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_set_dighr_sample_rate(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // get flags
  XLT_E_LIST  *xel_tmp = xlt_fp->elist;
  xel_tmp = xel_tmp->next;
  unsigned long long flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
  xel_tmp = xel_tmp->next;

  // look for range
  if (flag2)
  {
    xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;
  }

  // generate unison code
  fprintf (prgf, "%s%sDSP.SetSampleRate(%s, %s);\n", spaces, status ? "//":"", last_wave, xel_tmp->expr_str);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STOP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void xlt_stop_dighr_stop(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
{
  // generate unsion code
  fprintf (prgf, "%s%sDSP.Stop(%s);\n", spaces, status ? "//":"", pins);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TRANS_DIGHR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void trans_dighr(FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp)
{
  XLT_FP_LIST* fp_ptr = xlt_fp;
  int chans = 0;
  spaces = tm_indent_string;
  status = 0;
  for (fp_ptr = xlt_fp ; fp_ptr; fp_ptr = fp_ptr->next)
  {
    if (fp_ptr->opcode > 1000)
      fprintf (prgf, "%s// %s\n", spaces, s->txt);

    switch (fp_ptr->opcode)
    {
      // EOAP
      //case 1:  
      //  break;

      // CK_REINITIALIZE
      //case 4:  
      //  fprintf (prgf, "// OPCODE RESET (4)\n"); 
      //  break;

      // TM_LOAD_PINMAP
      //case 55:
      //  fprintf (prgf, "// OPCODE LOAD PINMAP (55)\n"); 
      //  //sts = extm_load_pinmap(ap);
      //  //if(sts == EXTM_PASS)
      //  //  sts = dighr_load_program();
      //  break;

      // TM_ACTIVE_SITES
      //case 56: 
      //  fprintf (prgf, "// OPCODE ACTIVE SITES (56)\n"); 
      //  break;

      // EXTM_NEW_STATUS
      //case 64: 
      //  fprintf (prgf, "// OPCODE NEW STATUS (64)\n"); 
      //  break;

      // EXTM_NEW_CHAN_WORD
      case 65:
        {
          char *ans = (char *)calloc(1024, 1);
          strcpy (ans, xlt_fp->elist->expr_str);
          pins = ans;
          const char *err_str = "IO.Print(stdout, \"CADXLT: %%s:%%d: Channel value";
          const char *err_str2 = "found where pin type value required\\n\",  __FILE__, __LINE__);";
          fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
          status = 1;
        }
        break;

      // EXTM_NEW_CHAN_SET
      case 66:
        {
          char *ans = (char *)calloc(1024, 1);
          strcpy (ans, xlt_fp->elist->expr_str);
          pins = ans;
          const char *err_str = "IO.Print(stdout, \"CADXLT: %%s:%%d: Channel set value";
          const char *err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
          fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
          status = 1;
          chans++;
        }
        break;

      // EXTM_NEW_CHAN_LIST_C
      case 67:
        {
          char *ans = (char *)calloc(1024, 1);
          strcpy (ans, xlt_fp->elist->expr_str);
          pins = ans;
          const char *err_str = "IO.Print(stdout, \"CADXLT: %%s:%%d: Channel list value";
          const char *err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
          fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
          status = 1;
          chans++;
        }
        break;

      // EXTM_NEW_CHAN_LIST_V
      case 68:
        {
          char *ans = (char *)calloc(1024, 1);
          strcpy (ans, xlt_fp->elist->expr_str);
          pins = ans;
          const char *err_str = "IO.Print(stdout, \"CADXLT: %%s:%%d: Channel list value";
          const char *err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
          fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
          status = 1;
          chans++;
        }
        break;

      // EXTM_NEW_PIN
      case 73:
        {
          char *ans = (char *)calloc(1024, 1);
          sprintf (ans, "%s", xlt_fp->elist->expr_str);
          pins = ans;
          chans++;
        }
        break;

      // EXTM_NEW_PIN_LIST_C
      case 74:
        {
          char *ans = (char *)calloc(1024, 1);
          sprintf (ans, "%s", xlt_fp->elist->expr_str);
          pins = ans;
          chans++;
        }
        break;

      // EXTM_NEW_PIN_LIST_V
      case 75:
        {
          char *ans = (char *)calloc(1024, 1);
          sprintf (ans, "%s", xlt_fp->elist->expr_str);
          pins = ans;
          chans++;
        }
        break;

      // EXTM_NEW_SWITCHES
      //case 79: 
      //  fprintf (prgf, "// OPCODE NEW SWITCHES (79)\n"); 
      //  break;

      // EXTM_NEW_GET_INVENTORY
      //case 80:
      //  fprintf (prgf, "// OPCODE NEW GET INVENTORY (80)\n"); 
      //  //sts = extm_get_inventory();
      //  break;

      // EXTM_NEW_SEND_USER_CONFIG
      //case 81:
      //  fprintf (prgf, "// OPCODE NEW SEND USER CONFIG (81)\n"); 
      //  //sts = extm_send_user_config();
      //  break;

      // STATEMENTS
      case 32769: xlt_clear_dighr_waveforms(prgf, hdrf, procf, s, fp_ptr);        break;
      case  1001: xlt_connect_dighr_to(prgf, hdrf, procf, s, fp_ptr);             break;
      case  1002: xlt_disable_dighr_marker(prgf, hdrf, procf, s, fp_ptr);         break;
      case  1003: xlt_disconnect_dighr_disconnect(prgf, hdrf, procf, s, fp_ptr);  break;
      case  1004: xlt_enable_dighr_marker(prgf, hdrf, procf, s, fp_ptr);          break;
      case  1005: xlt_generate_dighr_trigger(prgf, hdrf, procf, s, fp_ptr);       break;
      case  1006: xlt_initialize_dighr_hardware(prgf, hdrf, procf, s, fp_ptr);    break;
      case  1101: xlt_load_dighr_cal_factors(prgf, hdrf, procf, s, fp_ptr);       break;
      case  1007: xlt_measure_dighr_for_(prgf, hdrf, procf, s, fp_ptr);           break;
      case  1008: xlt_read_dighr_for_(prgf, hdrf, procf, s, fp_ptr);              break;
      case  1009: xlt_read_dighr_marker(prgf, hdrf, procf, s, fp_ptr);            break;
      case  1010: xlt_set_dighr_dut_clock(prgf, hdrf, procf, s, fp_ptr);          break;
      case  1011: xlt_set_dighr_filter(prgf, hdrf, procf, s, fp_ptr);             break;
      case  1012: xlt_set_dighr_offset(prgf, hdrf, procf, s, fp_ptr);             break;
      case  1013: xlt_set_dighr_range(prgf, hdrf, procf, s, fp_ptr);              break;
      case  1014: xlt_set_dighr_sample_clock(prgf, hdrf, procf, s, fp_ptr);       break;
      case  1015: xlt_set_dighr_sample_rate(prgf, hdrf, procf, s, fp_ptr);        break;
      case  1016: xlt_stop_dighr_stop(prgf, hdrf, procf, s, fp_ptr);              break;
       
      //default:
      //  fprintf (prgf, "// ERROR OPCODE %d\n", int(fp_ptr->opcode));
    }
  }
}

