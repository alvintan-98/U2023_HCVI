//--------------------------------------------------------------------------------------------------------------------
// extm_awghr_status.c
//--------------------------------------------------------------------------------------------------------------------
// 
// 2004-05-05 jvf   SPR 81994      - update channel mapping for CXe
// 2003-09-12 jvf   SPR 77890      - change status display handling 
// 2003-02-26 jvf   SPR LTXun25859 - fix inventory implementation
// 2003-02-18 jvf   SPR LTXun25723 - fix generic code
// 2003-01-20 jvf   SPR LTXun25252 - change notch filter to bandpass
// 2003-01-08 jvf   SPR LTXun24980 - add connect marker syntax
// 2002-12-18 jvf   SPR LTXun24985 - fix running waveforms check
//--------------------------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
// C library
#include <math.h>

// wrapper
#include "extm_awghr_driver.h"
#include "extm_tm_types.h"

// core
#include "StepBusIo.h"

// driver
#include "DspHr/AwgHrIDriver.h"
#include "DspHr/DspHrBoard.h"

 
         
//--------------------------------------------------------------------------------------------------------------------
// GLOBAL
//--------------------------------------------------------------------------------------------------------------------
bool                registers_switch   = false;
bool                cal_factors_switch = false;

typedef enum        { EXTM_DRIVER_AWGHR = 12 } EXTM_DRIVERS;



//--------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES 
//--------------------------------------------------------------------------------------------------------------------
extern CHANNEL_MAP  awghr_map[AWGHR_MAX_CHANS];

extern void         IncrementTMCount(void); 



//--------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//--------------------------------------------------------------------------------------------------------------------
int                channel_info(void);
int                running_waveforms_info(void);
int                loaded_waveforms_info(void);
int                registers_info(void);
int                cal_factors_info(void);



//--------------------------------------------------------------------------------------------------------------------
// STATUS DISPLAY CALLS
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// INIT_EXTM_STATUS
//--------------------------------------------------------------------------------------------------------------------
int init_extm_status()
{
  // install driver (if simulator)
  if (EXTM_SIM == 1)
    IncrementTMCount();

  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// GET_EXTM_STATUS
//--------------------------------------------------------------------------------------------------------------------
int gen_extm_status()
{
  if (EXTM_PASS != channel_info())
    return AWGHR_DRIVER_ERROR_STS;

  if (EXTM_PASS != running_waveforms_info())
    return AWGHR_DRIVER_ERROR_STS;

  if (EXTM_PASS != loaded_waveforms_info())
    return AWGHR_DRIVER_ERROR_STS;
  
  if (registers_switch)
    if (EXTM_PASS != registers_info())
      return AWGHR_DRIVER_ERROR_STS;
  
  if (cal_factors_switch)
    if (EXTM_PASS != cal_factors_info())
      return AWGHR_DRIVER_ERROR_STS;
  
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// EXTM_SWITCHES
//--------------------------------------------------------------------------------------------------------------------
int extm_switches(char *ap)
{
  // -registers switch
  registers_switch = false;
  if (strstr(ap, " -registers"))
    registers_switch = true;
  
  // -calfactors switch
  cal_factors_switch = false;
  if (strstr(ap, " -calfactors"))
    cal_factors_switch = true;
  
  return EXTM_PASS;
}



//--------------------------------------------------------------------------------------------------------------------
// LOCAL CALLS
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// CHANNEL INFO
//--------------------------------------------------------------------------------------------------------------------
int channel_info(void)
{
  // local variables
  char *clock[]       = {"SCB", "DDS A", "DDS B", "", "", "", "", "", "SYNC1", "SYNC2", "SYNC3", "SYNC4", "SYNC5", "SYNC6", "SYNC7", "SYNC8"};
  char *range[]       = {"6.000V", "3.000V", "1.500V", "0.750V", "0.375V"};
  char *filter[]      = {"OFF", "RECONSTRUCTION", "NOISE REDUCTION", "BANDPASS"};
  char *connection[]  = {"DUT BAL", "DUT SE+ LOC", "DUT SE+ REM", "DUT SE-", 
                         "AUX BAL", "AUX SE+ LOC", "AUX SE+ REM", "AUX SE-", 
                         "ANA BAL", "ANA SE+ LOC", "ANA SE+ REM", "ANA SE-", 
                         "CAL BUS BAL", "CAL BUS SE+ LOC", "CAL BUS SE+ REM", "CAL BUS SE-",
                         "DISCONNECTED"};
  char *trigger[]     = {"CPU", "SYNC1", "SYNC2", "SYNC3", "SYNC4", "SYNC5", "SYNC6", "SYNC7", "SYNC8", "SOFTWARE"};
  char *mode[]        = {"SINEWAVE", "SQUAREWAVE", "OFF"};
  char *marker[]      = {"DISABLED", "1", "2", "BOTH"};

  unsigned short      chan, pin, slot;
  
  // channel info table
  // caption
  sd_printf("<caption>High Resolution Arbitrary Waveform Generator</caption>");

  // table header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Status&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Clock Mode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Sample Frequency&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Gain&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Offset&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Range&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Filter&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Connection&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Trigger&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;PClock Mode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;PClock Frequency&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Marker&nbsp</th>");
  sd_printf("</chan_header>");

  // channel info
  for (chan = 1 ; chan <= AWGHR_MAX_CHANS ; chan++)
  {
    // for available channels
    if (awghr_map[chan-1].slot > 0)
    {
      // get hardware info
      slot = awghr_map[chan-1].slot;
      pin = awghr_map[chan-1].pin;

      // channel number
      sd_printf("<chan id=%d>", chan);

      // status
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", AwgHrBoard(slot)->GetRunning(pin) ? "ACTIVE" : "IDLE");

      // clock mode
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", clock[AwgHrBoard(slot)->GetClock(pin)]);

      // sample frequency
      sd_printf("<td><center>&nbsp;");
      if (DSPHR_CLOCK_A == AwgHrBoard(slot)->GetClock(pin))
        sd_printf("%lfHz", AwgHrBoard(slot)->GetFrequency(DSPHR_DDS_A));
	  else if (DSPHR_CLOCK_B == AwgHrBoard(slot)->GetClock(pin))
        sd_printf("%lfHz", AwgHrBoard(slot)->GetFrequency(DSPHR_DDS_B));
      else if (DSPHR_CLOCK_SCB == AwgHrBoard(slot)->GetClock(pin))
        sd_printf("N/A");
      else
        sd_printf("EXTERNAL");
      sd_printf("&nbsp</center></td>");

      // gain
      sd_printf("<td><center>&nbsp;%f&nbsp</center></td>", AwgHrBoard(slot)->GetGain(pin));
      
      // offset
      sd_printf("<td><center>&nbsp;%fV&nbsp</center></td>", AwgHrBoard(slot)->GetOffset(pin));

      // range
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", range[AwgHrBoard(slot)->GetRange(pin)]);

      // filter
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", filter[AwgHrBoard(slot)->GetFilter(pin)]);

      // connection
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", connection[AwgHrBoard(slot)->GetConnection(pin)]);

      // trigger
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", trigger[AwgHrBoard(slot)->GetTrigger(pin)]);

      // pclock mode
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", mode[AwgHrBoard(slot)->GetMode()]);

      // pclock frequency
      sd_printf("<td><center>&nbsp;%lfHz&nbsp</center></td>", AwgHrBoard(slot)->GetFrequency(DSPHR_DDS_P));

      // markers
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", marker[AwgHrBoard(slot)->GetMarker(pin)]);

      sd_printf("</chan>");
    }
  }
  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// RUNNING WAVEFORMS INFO
//--------------------------------------------------------------------------------------------------------------------
int running_waveforms_info(void)
{
  // local variables
  AwgHrWaveform  *wave;
  unsigned short chan, slot, pin;
  float          maxvolt;
  char           *range[]       = {"6.000V", "3.000V", "1.500V", "0.750V", "0.375V"};

  // channel info table
  // caption
  sd_printf("&nbsp;<br><br><caption>Running Waveforms</caption>");

  // table header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Name&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Points&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Loop&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Gain&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Common Offset&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Range&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Max Waveform Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Min Waveform Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;%% FSR&nbsp</th>");
  sd_printf("</chan_header>");

  // channel info
  for (chan = 1 ; chan <= AWGHR_MAX_CHANS ; chan++)
  {
    // for available channels
    if (awghr_map[chan-1].slot > 0)
    {
      // get hardware info
      slot = awghr_map[chan-1].slot;
      pin = awghr_map[chan-1].pin;

      // check if waveform is running
      if (AwgHrBoard(slot)->GetRunning(pin))
      {
        // get waveforms info
        if (STISTATUS_OK != AwgHrGetWaveform(slot, pin, &wave, AwgHrBoard(slot)->GetWaveform(pin)))
          return AWGHR_DRIVER_ERROR_STS;

        // channel number
        sd_printf("<chan id=%d>", chan);

        // name
        sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", AwgHrBoard(slot)->GetWaveform(pin));

        // points
        sd_printf("<td><center>&nbsp;%d&nbsp</center></td>", AwgHrBoard(slot)->GetPoints(pin));

        // loop
        sd_printf("<td><center>&nbsp;");
        if (0 == AwgHrBoard(slot)->GetLoop(pin))
          sd_printf("FOREVER");
        else
          sd_printf("%d", AwgHrBoard(slot)->GetLoop(pin));
        sd_printf("&nbsp</center></td>");

        // gain
        sd_printf("<td><center>&nbsp;%fV&nbsp</center></td>", AwgHrBoard(slot)->GetGain(pin));

        // common offset
        sd_printf("<td><center>&nbsp;%fV&nbsp</center></td>", AwgHrBoard(slot)->GetOffset(pin));

        // range
        sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", range[AwgHrBoard(slot)->GetRange(pin)]);

        // max waveform value
        sd_printf("<td><center>&nbsp;%fV&nbsp</center></td>", wave->maxvalue * AwgHrBoard(slot)->GetGain(pin) + AwgHrBoard(slot)->GetOffset(pin));

        // min waveform value
        sd_printf("<td><center>&nbsp;%fV&nbsp</center></td>", wave->minvalue * AwgHrBoard(slot)->GetGain(pin) + AwgHrBoard(slot)->GetOffset(pin));

        // % full scale range
        maxvolt = fabs(wave->maxvalue) > fabs(wave->minvalue) ? fabs(wave->maxvalue) : fabs(wave->minvalue);
        sd_printf("<td><center>&nbsp;%7.2f%&nbsp</center></td>", maxvolt * AwgHrBoard(slot)->GetGain(pin) / wave->range * 100.0);

        sd_printf("</chan>");
      }
    }
  }
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// LOADED WAVEFORMS INFO
//---------------------------------------------------------------------------------------------------------------------
int loaded_waveforms_info(void)
{
  // local variables
  AwgHrWaveform *wave;
  short         chan, count;
  float         maxvolt;
  bool          first_line;

  // caption
  sd_printf("&nbsp;<br><br><caption>Loaded Waveforms</caption>");

  // header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Waveform&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Points&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Max Array Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Min Array Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Range&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;%% FSR&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Max Gain&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Max Pos Offset&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Max Neg Offset&nbsp</th>");
  sd_printf("</chan_header>");

  // for each channel
  for (chan = 1 ; chan <= AWGHR_MAX_CHANS ; chan++)
  {
    // check if channel is present and if there are waveforms
    if (awghr_map[chan-1].slot > 0)
    {
      // get number of waveforms
      if (STISTATUS_OK != AwgHrCountWaveform(awghr_map[chan-1].slot, awghr_map[chan-1].pin, &count))
          return AWGHR_DRIVER_ERROR_STS;

      // get waveform
      if (STISTATUS_OK != AwgHrGetWaveform(awghr_map[chan-1].slot, awghr_map[chan-1].pin, &wave))
          return AWGHR_DRIVER_ERROR_STS;

      // for each waveform
      while (wave)
      {
        // check if it is a valid waveform
        if (wave->points > 0)
        {
          // channel info
          sd_printf("<chan id=%d>", chan);

          // name
          sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", wave->name);

          // points
          sd_printf("<td><center>&nbsp;%ld&nbsp</center></td>", wave->points);
          
          // max waveform value
          sd_printf("<td><center>&nbsp;%7.3fV&nbsp</center></td>", wave->maxvalue);
          
          // min waveform value
          sd_printf("<td><center>&nbsp;%7.3fV&nbsp</center></td>", wave->minvalue);
          
          // range
          sd_printf("<td><center>&nbsp;%6.3fV (%s)&nbsp</center></td>", wave->range, wave->maxvolt ? "input" :
                    "auto");
          
          // % full scale range
          sd_printf("<td><center>&nbsp;%7.3f%&nbsp</center></td>", (wave->maxvalue - wave->minvalue) / 
                    (wave->range * 2.0) * 100.0);
          
          // max gain
          maxvolt = fabs(wave->maxvalue) > fabs(wave->minvalue) ? fabs(wave->maxvalue) : fabs(wave->minvalue);
          sd_printf("<td><center>&nbsp;%8.5f&nbsp</center></td>", (wave->range / maxvolt) > AWGHR_MAX_GAIN ? 
                                                                  AWGHR_MAX_GAIN : wave->range / maxvolt);
          
          // max positive offset
          sd_printf("<td><center>&nbsp;%7.4fV&nbsp</center></td>", AWGHR_OFFSET_DAC_LIMIT - (wave->maxvalue <= 0.0 ? 
                    0.0 : wave->maxvalue));
          
          // max negative offset
          sd_printf("<td><center>&nbsp;%7.4fV&nbsp</center></td>", -AWGHR_OFFSET_DAC_LIMIT - (wave->minvalue >= 0.0 ? 
                    0.0 : wave->minvalue));
          
          sd_printf("</chan>");
        }
        wave = wave->next;
      }
    }
  }
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// REGISTERS INFO
//---------------------------------------------------------------------------------------------------------------------
int registers_info(void)
{
  // local variables
  unsigned short  reg;
  short           chan, i, j;
  char            s[20];
  
  struct regmap
  {
    char name[50];
    unsigned short address;
    unsigned short value;
    unsigned short mask;
  };

  struct regmap regs[] = {{"Board ID",                              0x0000, 0x009E, 0xFFFF},
                          {"Board Inventory EEPROM",                0x0001, 0x0000, 0xFF86},
                          {"Board Interrupt Enable",                0x0002, 0x0000, 0x0006},
                          {"Board Interrupt",                       0x0003, 0x0000, 0x0007},
                          {"Board Control",                         0x0008, 0x0000, 0x0101},
                          {"SyncBus Transceiver Direction Control", 0x0009, 0x0000, 0x00FF},
                          {"Waveform Memory",                       0x000A, 0x0000, 0x000F},
                          {"Waveform Memory Data",                  0x000B, 0x0000, 0x00FF},
                          {"Waveform Memory Wait Count Select",     0x000C, 0x000A, 0x001F},
                          {"PLL Configuration",                     0x000D, 0x0000, 0x0107},
                          {"DUT Relay",                             0x0046, 0x003F, 0x003F},
                          {"Analog Bus Relay",                      0x0047, 0x000F, 0x000F},
                          {"Cal Bus Relay",                         0x0048, 0x007F, 0x007F},
                          {"Channel Sample Clock Select",           0x0080, 0x0000, 0x000F},
                          {"Channel DMA Control",                   0x0081, 0x0000, 0x0007},
                          {"Channel DMA Address Low",               0x0082, 0x0000, 0xFFFF},
                          {"Channel DMA Address High",              0x0083, 0x0000, 0x0007},
                          {"Channel DMA Data Low",                  0x0084, 0x0000, 0xFFFF},
                          {"Channel DMA Data High",                 0x0085, 0x0000, 0x0003},
                          {"Channel SyncBus Control",               0x0086, 0x0000, 0x00FF},
                          {"AWGHR Source Code Version",             0x0100, 0x0000, 0x00FF},
                          {"AWGHR Control",                         0x0101, 0x0000, 0x07FF},
                          {"AWGHR Starting Address Low",            0x0102, 0x0000, 0xFFFF},
                          {"AWGHR Starting Address High",           0x0103, 0x0000, 0x0003},
                          {"AWGHR Length Low",                      0x0104, 0x0000, 0xFFFF},
                          {"AWGHR Length High",                     0x0105, 0x0000, 0x0003},
                          {"AWGHR Loop Count",                      0x0106, 0x0000, 0xFFFF},
                          {"AWGHR Status",                          0x0108, 0x0000, 0x0001},
                          {"AWGHR SyncBus Drive Source Select",     0x0109, 0x0000, 0xFFFF},
                          {"AWGHR Force DAC Low",                   0x010A, 0x0000, 0xFFFF},
                          {"AWGHR Force DAC High",                  0x010B, 0x0000, 0x00FF},
                          {"AWGHR Offset DAC",                      0x0142, 0x8000, 0xFFFF},
                          {"AWGHR Relay",                           0x0143, 0x10C7, 0xFFFF},  
                          {"AWGHR Multiplier",                      0x0144, 0x8000, 0xFFFF},  
                          {"AWGHR Adder",                           0x0145, 0x0000, 0xFFFF}};  
  
  // caption
  sd_printf("&nbsp;<br><caption>Registers</caption>");

  // table header
  sd_printf("<header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Channel&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Name&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Address&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Init Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;HEX Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Binary Value&nbsp</th>");
  sd_printf("</header>");

  // for every channel
  for (chan = 1 ; chan <= AWGHR_MAX_CHANS ; chan++)
  {
    // if channel is present
    if (awghr_map[chan-1].slot > 0)
    {
      // channel number
      sd_printf("<tr><td valign=middle rowspan=35><center>&nbsp;%d&nbsp</center></td>", chan);

      // for every register
      for (i = 0 ; i < 35 ; i++)
      {
        // register name
        sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", regs[i].name);

        // register address
        sd_printf("<td><center>&nbsp;%04X&nbsp</center></td>", regs[i].address);

        // default register value
        sd_printf("<td><center>&nbsp;%04X&nbsp</center></td>", regs[i].value);

        // read register
        ReadRegister(awghr_map[chan-1].slot, regs[i].address, &reg);

        // hex value
        sd_printf("<td><center>&nbsp;%04X&nbsp</center></td>", reg);

        // binary value
        strcpy(s, "");
        for (j = 15 ; j >= 0 ; j--)
        {
          strcat(s, (regs[i].mask & (1 << j) ? ((reg & (1 << j)) ? "1" : "0") : "-"));
          if (!(j % 4))
            strcat(s, " ");
        }
        sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", s);

        sd_printf("</tr>");
      }
    }
  }
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// CAL FACTORS INFO
//---------------------------------------------------------------------------------------------------------------------
int cal_factors_info(void)
{
  // local variables
  unsigned short reg;
  short          chan, range, filter, connection;
  char           filter_str[3][20]     = {"none", "ANTIALIAS", "NOISE REDUCTION"};
  char           connection_str[3][30] = {"SINGLE ENDED POSITIVE LOCAL", "SINGLE ENDED NEGATIVE REMOTE",
                                          "DIFFERENTIAL"};
  
  
  // caption
  sd_printf("&nbsp;<br><caption>Cal Factors</caption>");

  // table header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Range&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Filter&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Connection&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Source Offset&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Source Gain&nbsp</th>");
  sd_printf("</chan_header>");

  // for every channel
  for (chan = 1 ; chan <= AWGHR_MAX_CHANS ; chan++)
  {
    // check if channel is available
    if (awghr_map[chan-1].slot > 0)
    {
      // log channel 
      sd_printf("<tr><td valign=middle rowspan=90><center>&nbsp;%d&nbsp</center></td>", chan);

      // for every range
      for (range = 0 ; range < 5 ; range++)
      {
        // log range
        sd_printf("<td valign=middle rowspan=18><center>&nbsp;%6.3f&nbsp</center></td>", AWGHR_SOURCE_DAC_LIMIT / 
                  (1 << range));

        // for every filter
        for (filter = 0 ; filter < 6 ; filter++)
        {
          // log filter
          sd_printf("<td valign=middle rowspan=3><center>&nbsp;%s&nbsp</center></td>", filter_str[filter]);

          // for every connection
          for (connection = 0 ; connection < 3 ; connection++)
          {
            // log connection
            sd_printf("<td valign=middle><center>&nbsp;%s&nbsp</center></td>", connection_str[connection]);

            sd_printf("<td><center>&nbsp;%9.6lf&nbsp</center></td>", 0.0);
            sd_printf("<td><center>&nbsp;%9.6lf&nbsp</center></td>", 1.0);
            sd_printf("</tr>");
          }
        }
      }
    }
  }
  return EXTM_PASS;
}

