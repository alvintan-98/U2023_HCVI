gx                          // Purpose: To dump,peek,poke,and execute play scripts
                            //          For specifics see program's help:
                            //              -h --help, help [topic/section]             
                            //              help usage
                            //              help commands  
                            //              ...                              



The directory libs/gx/dumpers contains tsets.py, levels.py, and  ppmu.py scripts. 
These scripts also can be executed as an independent program.  

---------------------------------------------------------------------------
tsets.py                    // Purpose: (a) To dump TG low-speed values and high-speed makers (Drive, IOEnable, Strobe) and period value
                            //              $  -slot=# -st_tch=# -sp_tch=# -st_ts=# -sp_ts=#
                            //          (b) To dump TG_FMT lookup table
                            //              $  -slot=# -st_tch=# -sp_tch=# -tg_fmt
                            //          (c) To dump LTSA to GLTSA map
                            //              $  -slot=# -ltsa_map=1
                            //          (d) To dump PatSelect memory table per pin
                            //              $  -slot=# -pat_sel
                            //          (e) To dump TGCAL/VARN_SPAN/VERN_FIX_SPAN information
                            //              $  -slot=# -st_tch=# -sp_tch=# -tgcal


levels.py                   // Purpose: (a) To dump levels information
                            //              $  -slot=# -st_tch=# -sp_tch=#
                            //          (b) To dump levels calibration table
                            //              $  -slot=# -st_tch=# -sp_tch=# -cal

ppmu.py                     // Purpose: (a) To dump PPMU information
                            //              $  -slot=# -st_tch=# -sp_tch=#
                            //          (b) To dump PPMU calibration table
                            //              $  -slot=# -st_tch=# -sp_tch=# -cal

---------------------------------------------------------------------------
