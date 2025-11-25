HUT's
-----
 GxDspParallelCapture.una
 GxDspSerialCapture.una

   Purpose: 
     Runs performance measurements of DSP Send and DSP Capture API's defined in sections of the Digital Syntax Reference.
     The purpose is for monitoring performance DSP Send and DSP Capture drivers. 
     The test doesn't test/check anything.

   Owner: Anatoly Yurstev
   Created: June 17, 2014

   History:
   Date:        Name        Description of change                   
   ==================================================
   Oct 6,  2016 ayurstev    Created
   
   Supported Tester Model: DMDx with GX1 instruments

        Required HW: One GX1 instrument in any slot
        Required Load Board Name: Don't care. Preferable option is none. 
        Associated Adapter Board:
        Simulation Supported: Yes. 

   Measure performance of following APIs:
        GxDspParallelCapture.una - DIGITAL.ReadCapture;  Parallel mode.
        GxDspSerialCapture.una   - DIGITAL.ReadCapture;  Serial mode. 

   Instructions: 
        Load and run GxDspParallelCapture.una or  GxDspSerialCapture.una from launcher.
        Don't run GxDspBenchMarkTestHUT.una.  It is a template for GxDspParallelCapture.una and  GxDspSerialCapture.una files.
   
   At the end,  the test prints performance summary in CSV format, ready to copy/paste into excel spreadsheet:     
   
   Example of summary:
       
   "Read Parallel Capture"
   Words,        ,        ,       1,      10,     100,    1000,   10000,  100000, 1000000, 4000000,
    Pins,   Sites,Channels,    Time (ms)
       8,       1,       8,  0.0581,  0.0808,  0.1062,  0.2461,  1.5131, 13.7215,137.9027,561.3334,
       8,       2,      16,  0.0593,  0.0838,  0.1171,  0.3430,  2.4459, 23.0175,229.8571,934.1566,
       8,       3,      24,  0.0716,  0.1142,  0.1607,  0.3836,  2.7106, 24.6691,249.2885,944.2168,
       8,       4,      32,  0.0720,  0.1182,  0.1653,  0.4066,  2.5586, 24.3745,240.8018,1008.3855,
       8,       5,      40,  0.0849,  0.1501,  0.1793,  0.4633,  3.4229, 26.1384,253.9401,962.6077,
       8,       6,      48,  0.0860,  0.1519,  0.1902,  0.4762,  3.2323, 27.8626,240.0924,1019.8939,
      16,       1,      16,  0.0583,  0.0827,  0.1115,  0.2886,  1.8281, 17.3782,172.5667,704.4942,
      16,       2,      32,  0.0593,  0.0844,  0.1256,  0.4032,  2.9986, 28.3549,283.2521,1146.6039,
      16,       3,      48,  0.0718,  0.1185,  0.1706,  0.5015,  3.5593, 30.1909,287.6568,1164.4912,
      16,       4,      64,  0.0723,  0.1205,  0.1738,  0.4693,  3.1340, 30.5624,309.5133,1323.9641,
      16,       5,      80,  0.0858,  0.1542,  0.1936,  0.5603,  4.1888, 40.1073,329.6850,1183.2905,
      16,       6,      96,  0.0869,  0.1573,  0.2001,  0.6122,  4.2919, 32.4589,309.0830,1216.7783,
      32,       1,      32,  0.0584,  0.0841,  0.1225,  0.3693,  2.6311, 24.7813,247.3613,1002.7575,
      32,       2,      64,  0.0596,  0.0869,  0.1400,  0.5250,  4.1566, 39.9508,399.3492,1612.7030,
      32,       3,      96,  0.0725,  0.1193,  0.1867,  0.6285,  5.0627, 44.5434,419.8630,1631.6342,
      32,       4,     128,  0.0739,  0.1240,  0.1952,  0.5792,  5.4866, 41.6708,409.5518,1644.9528,
      32,       5,     160,  0.0870,  0.1580,  0.2093,  0.8043,  6.5604, 56.3992,420.6201,1666.1776,
      32,       6,     192,  0.0876,  0.1602,  0.2211,  0.8661,  5.4762, 55.9484,423.5549,1745.5585,
   
   
Notes:  Engineering purpose only. Not to be run by SQA.
            


