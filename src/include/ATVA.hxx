#if !defined (ATVA_HXX)
#define ATVA_HXX

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            
//  The eVt_robot class is used to communicate to the ROBOTIC ARM.  A description is as follows:                        
//                                                                                                                         
//  Public member functions                                                                                                   
//    busy                                Returns TRUE if the ROBOT is busy, FALSE otherwise.                                 
//                                                                                                                           
//    robot_move_arm                      Move robot arm according to user define mode. CONTINUOUS mode required
//                                        starting pin and ending pin. Default to 0 and 256. DEFINED mode will use
//                                        starting pin for input parameter. MANNUAL mode will rely on user to move the
//                                        probe. MUX mode will skip all odd pins.
//                                                                                     
//    get_head                            Returns the head number where robot installed.                                       
//                                                                                                                       
//    identify                            Asks the ROBOT to identify itself.  The revision of the software on the ROBOT  
//                                        The function returns TRUE if the ROBOT is present and functioning, FALSE otherwise.
//                                                                                                                     
//    reset                               Resets the ROBOT to the default configuration for the presently selected head.
//                                                  
//    valid                               Returns TRUE if this object is valid (good), FALSE otherwise.
//
//    Atva_command                        Returns TRUE if robot is not busy and execute gpib command that get pass in.
//                                        FALSE otherwise
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#if !defined (TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#if !defined (GPIB_HXX)
#include <gpib.hxx>
#endif


const int ROBOT_CHANNELS = 1024;
static const int pin_number[8][64] =  //For Delta STE only
{
   {14,15,142,143,270,271,398,399,30,31,158,159,286,287,414,415,46,47,174,175,302,303,430,431,62,63,190,191,318,319,446,447,78,79,206,207,334,335,462,463,94,95,222,223,350,351,478,479,110,111,238,239,366,367,494,495,126,127,254,255,382,383,510,511},
   {12,13,140,141,268,269,396,397,28,29,156,157,284,285,412,413,44,45,172,173,300,301,428,429,60,61,188,189,316,317,444,445,76,77,204,205,332,333,460,461,92,93,220,221,348,349,476,477,108,109,236,237,364,365,492,493,124,125,252,253,380,381,508,509},
   {10,11,138,139,266,267,394,395,26,27,154,155,282,283,410,411,42,43,170,171,298,299,426,427,58,59,186,187,314,315,442,443,74,75,202,203,330,331,458,459,90,91,218,219,346,347,474,475,106,107,234,235,362,363,490,491,122,123,250,251,378,379,506,507},
   {8,9,136,137,264,265,392,393,24,25,152,153,280,281,408,409,40,41,168,169,296,297,424,425,56,57,184,185,312,313,440,441,72,73,200,201,328,329,456,457,88,89,216,217,344,345,472,473,104,105,232,233,360,361,488,489,120,121,248,249,376,377,504,505},
   {6,7,134,135,262,263,390,391,22,23,150,151,278,279,406,407,38,39,166,167,294,295,422,423,54,55,182,183,310,311,438,439,70,71,198,199,326,327,454,455,86,87,214,215,342,343,470,471,102,103,230,231,358,359,486,487,118,119,246,247,374,375,502,503},
   {4,5,132,133,260,261,388,389,20,21,148,149,276,277,404,405,36,37,164,165,292,293,420,421,52,53,180,181,308,309,436,437,68,69,196,197,324,325,452,453,84,85,212,213,340,341,468,469,100,101,228,229,356,357,484,485,116,117,244,245,372,373,500,501},
   {2,3,130,131,258,259,386,387,18,19,146,147,274,275,402,403,34,35,162,163,290,291,418,419,50,51,178,179,306,307,434,435,66,67,194,195,322,323,450,451,82,83,210,211,338,339,466,467,98,99,226,227,354,355,482,483,114,115,242,243,370,371,498,499},
   {0,1,128,129,256,257,384,385,16,17,144,145,272,273,400,401,32,33,160,161,288,289,416,417,48,49,176,177,304,305,432,433,64,65,192,193,320,321,448,449,80,81,208,209,336,337,464,465,96,97,224,225,352,353,480,481,112,113,240,241,368,369,496,497}
};

//These numbers are the first pins of the first four slots in the testhead
static const int pin_seed[4] =
{   
   0, 512, 256, 768
};

//These are the number of motor steps from the inner-most pin in each testhead slot.
const int radii[16]=
{
   375, 350, 325, 300,  //Group channel  0,  1 , 2,  3
   275, 250, 225, 200,  //Group channel  4,  5 , 6,  7
   175, 150, 125, 100,  //Group channel  8,  9, 10, 11
    75,  50,  25,   0   //Group channel 12, 13, 14, 15
};

class eVt_robot
{ // eVt_robot
   public:
      eVt_robot (int32 &status, int head_number = 1);
      ~eVt_robot (void);       // destructor
      boolean    busy                 (void);
      boolean    Atva_command         (const char* gpib_command);
      void       robot_move_arm       (boolean Auto_mode,
                                       boolean wait_for_settle = FALSE,
                                       boolean mux = FALSE,
                                       int tester_channel = 0);
      void       robot_move_arm_HS    (int robotChan, int testerChan);
      void       robot_initialize     (int ref_channel = 0);
      int        get_head             (void) const;
      boolean    identify             (int& major_rev, int& minor_rev);
      boolean    reset                (void);
      boolean    valid                (void) const;
//      void       SetFirmwareFlag       (boolean fflag){new_firmware = fflag;}
      boolean    GetFirmwareFlag      (void){return(new_firmware);}
      boolean    IsATVA2Present       (void){return(ATVA2_present);}
                 
    private:     
                 eVt_robot            (eVt_robot&);   // Declared so the compiler won't generate a default instance
      eVt_robot& operator =           (eVt_robot&);   // Declared so the compiler won't generate a default instance
      eVt_gpib*  robot_gpib;                          // The GPIB object pointer to the ROBOT
      int        object_head_number;                  // This objects head number
      boolean    object_ok;                           // ROBOT object is valid.
      boolean    new_firmware;                        // ROBOT firmware supports pin designation(P:NNN).
      boolean    ATVA2_present;                       // new atva2 robot present; using SMA x10 probe
//      int        temp_pin; 
      int        last_pin;  //Keep track of last pin

      int        last_pin_HS;    //Keep track of last HS pin
      int        last_slotChan;  //Keep track of last HS slot base pin
     
      typedef struct
      {
         int radius;
         double theta;
      } pin_mstep_offsets;

//    pin_mstep_offsets Robot_Pin_Data[MAX_TESTER_PINS_ARRAYSIZE];
    pin_mstep_offsets Robot_Pin_Data[ROBOT_CHANNELS];
};// eVt_robot

#endif
