#include <Config.hxx>
#include <tester_config.h>
#include <verilogSim.hxx>
#include  <math.h>
#include <tester_struct.h>
#include <std_cal.h>
#include <Calibration.hxx>
#include <PathResistanceCal.hxx>

#define EVc_PATH_RESISTANCE_REV  "1.00"
#define EVc_PATH_RESISTANCE_HANDLE "PathResistance"
#define EVc_BOARD_HANDLE         "BoardInfo"

evC_PathResistanceCalFile::evC_PathResistanceCalFile (int test_head) : 
    AF (), Head (test_head), FileOpenForRead (FALSE), FileOpenForWrite (FALSE)
{
}

evC_PathResistanceCalFile::~evC_PathResistanceCalFile ()
{
    CloseFile ();
}

enum evc_TokenOrder {
    c_Pin,
    c_PR,
    c_SN,
    c_Valid,
};

static struct evC_CalFileDef PRRec[] = {
    { EVc_Decimal,      c_Pin,      EVc_STOK, 0, "Pin" },
    { EVc_Float,        c_PR,       EVc_STOK, 0, "Path_Resistance" },
    { EVc_Decimal,      c_SN,       EVc_STOK, 0, "Serial_Num" },
    { EVc_Decimal,      c_Valid,    EVc_STOK, 0, "Valid" },
//    { EVc_Decimal,      c_Valid,    EVc_CR | EVc_STOK,  0,   "Valid" },
};

void evC_PathResistanceCalFile::GenHeader ()
{
    char buff[512];
    int  head= 1;

//    if (ForcePathResistanceCalFileWrite) {
//        sprintf (buff, "Path Resistance Calibration file for test head: %d, Tester type: %s: Override Fail On",
//            head, EV_NS(evR_get_tester_name (ev_ts -> UserConfig.tester_type)));
//    } else {
        sprintf (buff, "Path Resistance Calibration file for test head: %d, Tester type: %s",
            head, EV_NS(evR_get_tester_name (ev_ts -> UserConfig.tester_type)));
//    }
    AF.SetDescription (buff);
    AF.SetRevision (EVc_PATH_RESISTANCE_REV);
    AF.AddGroup (EVc_PATH_RESISTANCE_HANDLE, PRRec, sizeof (PRRec) / sizeof (evC_CalFileDef));
}
                                                                                                          boolean evC_PathResistanceCalFile::OpenForRead (const char *File, const char *Path)
{
    if (File != NULL) {
        char buff[256];
        const char *DefStr = ".";
        sprintf (buff, "%s", File);
        if (Path == NULL)
            Path = getenv (EVk_cal_path);
        if (Path == NULL)
            Path = DefStr;
        if (AF.OpenForRead (buff, Path)) {
            AF.SyncToFile (EVc_PATH_RESISTANCE_HANDLE, PRRec, sizeof (PRRec) / sizeof (evC_CalFileDef));
            FileOpenForRead = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

boolean evC_PathResistanceCalFile::OpenForWrite (const char *File, const char *Path)
{
    if (File != NULL) {
        char buff[256];
        const char *DefStr = ".";
        sprintf (buff, "%s", File);
        if (Path == NULL)
            Path = getenv (EVk_cal_path);
        if (Path == NULL)
            Path = DefStr;
        GenHeader ();
        if (AF.OpenForWrite (buff, Path)) {
            FileOpenForWrite = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

void evC_PathResistanceCalFile::CloseFile ()
{
    if (FileOpenForWrite) {
        AF.CloseFile ();
        FileOpenForWrite = FALSE;
    }
    if (FileOpenForRead) {
        AF.CloseFile ();
        FileOpenForRead = FALSE;
    }
}

void evC_PathResistanceCalFile::SaveData (const EVk_pathResistance_cal_t *cal_table, int num_elements)
{
   int32 range = 0;//for now using the FX card since it has the largest number of ranges

    if (FileOpenForWrite) {
        tr_assert (cal_table != NULL || num_elements < 1);
        evC_CalData CD[EV_DIM (PRRec)];
        int ii = 0;

        for ( ii = 0; ii < EV_DIM (PRRec); ii++)
            CD[ii].Sort = PRRec[ii].Sort;
        for (int t_pin = 0; t_pin < num_elements; t_pin++) {
	    if (!cal_table[t_pin].valid) continue;	// Only write valid pins to file.
            CD[c_Pin].Data   = cal_table[t_pin].pin;
            CD[c_Valid].Data = cal_table[t_pin].valid;
            CD[c_SN].Data    = 0; /*  cal_table[t_pin].serialNum; */
            CD[c_PR].Data    = cal_table[t_pin].pathResistance;
            boolean DoHeader = boolean (((t_pin & 0xF) == 0) && (t_pin > 0));
            AF.SaveData (EVc_PATH_RESISTANCE_HANDLE, CD, EV_DIM (CD), DoHeader);
        }
        CloseFile ();
    }
}
int evC_PathResistanceCalFile::LoadData (EVk_pathResistance_cal_t *cal_table, int max_elements)
{
    tr_assert (cal_table != NULL);
    if (FileOpenForRead) {
    	evC_CalData CD[EV_DIM (PRRec)];
        for (int jj = 0; jj < EV_DIM (PRRec); jj++)
           CD[jj].Sort = -1;
        int NumRead = 0;
	int NumData = 0;
	int GNum = -1;
	int PRGroupNum = AF.GetGroupNum (EVc_PATH_RESISTANCE_HANDLE);
        boolean errorFound = FALSE;
        while ((GNum = AF.LoadData (CD, NumData)) >= 0) {
           if (GNum == PRGroupNum) {
              tr_assert (CD[0].Sort == c_Pin);
              int t_pin = CD[0].Data.IVal;
              if ((t_pin >= 0) && (t_pin < max_elements)) {
                 for (int ii = 1; ii < NumData; ii++) {
                    switch (CD[ii].Sort) {
                        case c_SN:
                            cal_table[t_pin].serialNum = CD[ii].Data.IVal; 
			    break;
                        case c_Pin:
                            cal_table[t_pin].pin = CD[ii].Data.IVal;
			    break;
                        case c_Valid:
                            if (CD[ii].Data.IVal == 0) errorFound = TRUE;  // All pins should be Valid.
                            cal_table[t_pin].valid = CD[ii].Data.IVal;
			    break;
                        case c_PR:
                            cal_table[t_pin].pathResistance = CD[ii].Data.FVal;
                           break;
			default:
                            errorFound = TRUE;  // Unrecognized Token
                        break;
                    }
                 }
                 NumRead++;
              }
           }
	}
        if(errorFound){
           printf("Path Resistance Calibration file corrupt - Please recalibrate system.\n");
           tr_error_handler (ERR_EVERROR , STD_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, 
                             "Path Resistance Calibration file corrupt - Please recalibrate system.");
        }
        CloseFile ();
 	return NumRead;
    }
    return 0;
}

int evC_PathResistanceCalFile::writePathResistanceFile (EVk_pathResistance_cal_t *cal_table, int max_elements)
{
    if ( OpenForWrite ("pathResistance", NULL) ) {
        GenHeader ();
        SaveData (cal_table, max_elements); 
        CloseFile ();
    } else {
        printf ("File Open for Write of pathResistance Cal Failed \n");
    }
    return 1;
}                                                                                                                                                   
int evC_PathResistanceCalFile::readPathResistanceFile (EVk_pathResistance_cal_t *cal_table, int max_elements)
{
    if ( OpenForRead ("pathResistance", NULL) ) {
        printf ("File Open for Read OK: PINS_PER_TPA: %d \n", PINS_PER_TPA);
        memset (cal_table, 0, max_elements * sizeof (EVk_pathResistance_cal_t));
// BJH
#if 0 
        printf ("\nmax_elements: %d, sizeof (EVk_pathResistance_cal_t): %d \n", max_elements, sizeof (EVk_pathResistance_cal_t));
        for (int i = 0; i< 50; i++) {
        printf ("Cal_tbl %d Pin: %d, Valid: %d, Path: %g \n", 
                 i, cal_table[i].pin, cal_table[i].valid, cal_table[i].pathResistance);
        
        }
#endif
        LoadData (cal_table, max_elements);
#if 0
        for (int i = 0; i< 50; i++) {
        printf ("Cal_tbl %d Pin: %d, Valid: %d, Path: %g \n", 
                 i, cal_table[i].pin, cal_table[i].valid, cal_table[i].pathResistance);
        
        }
#endif

        CloseFile ();
    } else {
        printf ("File Open for Read of pathResistance Cal Failed \n");
    }
    return 1;
}                                                                                                                                                   

                           
