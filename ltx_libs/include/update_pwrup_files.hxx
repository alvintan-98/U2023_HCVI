//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// update_user_config.hxx  --  
//
// this file defines the function prototype to update pwrup files
//////////////////////////////////////////////////////////////////////
#ifndef UPDATE_USER_CONFIG_HXX
#define UPDATE_USER_CONFIG_HXX

#include "/usr/include/linux/limits.h"
#include "include/ltx_std.h"

//define return status
#define UPDATE_OK             0
#define UPDATE_FILE_ERR       1      //error with file open/read/write
#define UPDATE_SYNTAX_ERR     2      //System file board syntax error
#define UPDATE_TESTER_ERR     3      //wrong tester type
#define UPDATE_BASELINE_ERR   4      //Digital baseline error
#define UPDATE_HVDP_ERR       5      //HVDP syntax error
#define UPDATE_SYS_ERR        6      //tester system error - nothing done
#define UPDATE_NOTHING_DONE   7      //no particular error - but nothing done
#define UPDATE_ALREADY_DONE   8      //already done

extern int update_powerup_files(const char * tester_name, const char *real_user_config, char * pmos_user_config, char *SystemFile);

//implement the creating of a unified user_config file wrapped in a class for better
//memory management
class PMOSPwrupFiles
{
private:
    const char *sim_tester_name; //the name of the tester
    const char *real_user_config; //the real user_config file if passed in
    char pmos_user_config[PATH_MAX]; //the temporary unified user_config file used in PMOS
    char systemFile[PATH_MAX];
    int update_sts;  //update status
    //disable default ctor and assignment
    PMOSPwrupFiles();
    PMOSPwrupFiles& operator=(const PMOSPwrupFiles &);
    
public:
    PMOSPwrupFiles(const char *simtester, const char *ruc = NULL) :
        sim_tester_name(simtester), real_user_config(ruc), update_sts(UPDATE_OK) {systemFile[0] = '\0'; pmos_user_config[0] = '\0';}
    //call this to update the pwrup files for this tester
    void update_pwrup_files();
    int get_update_sts() const { return update_sts; }
    const char* get_update_err() const;
    //return the new user_config file
    const char *get_pmos_user_config() const { return pmos_user_config; }
    const char *get_systemFile() const { return systemFile; }
    //destructor takes care of remove file, free memory etc
    ~PMOSPwrupFiles();
};

int map_pmos_config_line_in_user_config(const char *pmos_config, int lineno, int crate, const char *crate_name,
                                            const char *line, const char *config_file);
 
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

