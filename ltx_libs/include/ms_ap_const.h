/* 
 *  ms_ap_const.h   - contains defines for all constants associated
 *                      with action packets of ms, wm, and ws
 *
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 *
 *  Revision History: 
 *  
 * 	10/21/87   	DST     Made cosmetic changes
 * 	11/21/88    DST     Added WM_DVM constant
 * 	01/11/89    DST     Added new modes: HSNC & HSLW
 * 	03/13/89    DST     Removed unused & old defines
 * 	07/17/89    ALEX    Changed MS_REF_TO_DVM from 1 to 3
 *                          to fix a compiler bug
 *  12-07-89    FLB     Added WS_MTX_KELVIN to fix a muxing bug in the checker.
 */
    
/*---------------------------------*/
/*       General MS stuff          */
/*---------------------------------*/
                       
#define MS_PAGE_A       		0xA
#define MS_PAGE_B       		0xB

#define MS_EOAP         		1


/*-------------------------------------*/
/*     CONNECT WM TO ... Constants     */
/*-------------------------------------*/

#define WM_NONE             	0
#define WM_HV               	1
#define WM_DC_CHAN          	2
#define WM_64V_CHAN         	3
#define WM_AC_CHAN          	4
#define WM_WS_CURRENT       	5
#define WM_DC_WS_VOLTAGE    	6
#define WM_DIR_WS_VOLTAGE   	7
#define WM_DC_MATRIX        	8
#define WM_DIR_MATRIX       	9
#define WM_TH_TEMP          	10
#define WM_TEMP             	11
#define WM_AUX              	12
#define WM_TH               	13 
#define WM_TH_HV            	14 
#define WM_NODE             	15 
#define WM_DC_REF           	16
#define WM_DIR_REF          	17
#define WM_64V_WS_VOLTAGE   	18
#define WM_64V_REF          	19
#define WM_DVM                  20
                            	

/*---------------------------*/
/*     WM MODE Constants     */      
/*---------------------------*/

#define WM_HS           		1
#define WM_HR           		2
#define WM_HA           		3
#define WM_DF           		4
#define WM_DFSN         		5
#define WM_NL           		6
#define WM_NLP2         		7
#define WM_HSNC         		8
#define WM_HSLW         		9
                            	

/*---------------------------*/
/*     WM Data types         */      
/*---------------------------*/

#define WM_RAW_DATA     		1
#define WM_FLOAT_DATA   		2
#define WM_AVG            		0x2
                            	

/*------------------------------*/
/*     MS REF Definitions       */
/*------------------------------*/

                          
#define MS_REF_TO_NONE  		0
#define MS_REF_TO_DVM   		3
#define MS_REF_TO_TH    		2
                            	
#define MS_REF      			0
#define MS_REF_GND  			1
                     

/*---------------------------------*/
/*          WS Types               */
/*---------------------------------*/
   
#define WS_DC       			0x00
#define WS_HS       			0x01
#define WS_HR       			0x02
#define WS_HA       			0x03
#define WS_SUM      			0x04
#define WS_AM       			0x05
#define WS_M        			0x06
#define WS_X        			0x07
#define WS_B        			0x08
#define WS_DC_HA    			0x0e
#define WS_R        			0x0f
#define WS_LPF      			0x10
                            	
#define WS_MAIN_MEM 			0x10  


/*------------------------------*/
/*      Connect WS To ...       */
/*------------------------------*/

#define WS_NONE     	    	0
#define WS_CHAN     	    	1
#define WS_MATRIX   	    	2
#define WS_WM       	    	3
#define WS_DVM      	    	4
#define WS_TEST_HEAD	    	5
                    	    	
#define WS_KELVIN   	    	0
#define WS_NON_KELVIN	    	1
#define WS_MTX_KELVIN           3

