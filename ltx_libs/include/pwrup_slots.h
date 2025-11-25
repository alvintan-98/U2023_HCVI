/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 */
/*
 *  include/pwrup_slots.h
 *  
 *  Used to build token table 'slot_numbers' used for parsing the user_config
 *  file during system power up.  Format of comments containing -'s are required
 *  since they define the text string to be found while parsing the user_config
 *  file.
 * 
 *  Revision History:
 *
 *  01-04-27    dlr     Modified TH HF slots for VX4
 *  01-03-08    yam     Added slots for TH_HF_16_MOD
 *  00-12-04    vas     Added slots for VX4 Test Head
 *  99-07-29    yam     Added slots for SCANA II (SLOT_221)
 *  98-04-21    cheil   Added slots for HF head (SLOT_JA01..SLOT_JA35)
 *  05-07-91    TGA     Added SLOT_P400..SLOT_P402 and SLOT_P501...SLOT_P510 for PVI
 *                          test head hardware. 
 *  01-31-91    FLB     Added SLOT_SM1 .. SLOT_SM6 and deleted SLOT_SA0 .. SLOT_SA2
 *                          and SLOT_SB0 .. SLOT_SB3 to handle new configuration method.
 *  10-25-90    FLB     Added SLOT_P999 to contain the HPC's TH Bus Interface card
 *                          which is not actually in a slot but attached to the
 *                          test head elsewhere.  The HMS is the same way but faked
 *                          into the same slot as the SM_AC.
 *  09-05-90    AMM     Changed all HPC slots and backplanes to a 'North/South' reference
 *  08-31-90    AMM     Added multiple swap bloack and socket adapter deifinitions for SMHPCs
 *  08-28-90    AMM     Added slot definitions for SMHPCs
 *  05-22-89    FLB     Moved definitions for SLOT_BP, SLOT_SB, and SLOT_SA from
 *                          pwrup.h since they logically belong here.  Note that
 *                          the special comment delimiters were not used since they
 *                          are not intended to be extracted.
 */

/* Special slot codes which should not appear in user config file.
 */
#define  SLOT_BP            0       /* Backplane */
#define  SLOT_SB         1000       /* Swap block */
#define  SLOT_SA         1001       /* Socket adapter */

#define  SLOT_SM1       1002            /* Socket module 1 */
#define  SLOT_SM2       (SLOT_SM1 + 1)  /* Socket module 2 */
#define  SLOT_SM3       (SLOT_SM1 + 2)  /* Socket module 3 */
#define  SLOT_SM4       (SLOT_SM1 + 3)  /* Socket module 4 */
#define  SLOT_SM5       (SLOT_SM1 + 4)  /* Socket module 5 */
#define  SLOT_SM6       (SLOT_SM1 + 5)  /* Socket module 6 */
#define  SLOT_SM7       (SLOT_SM1 + 6)  /* Socket module 7 */
#define  SLOT_SM8       (SLOT_SM1 + 7)  /* Socket module 8 */
#define  IS_LOADBOARD_SLOT(x)  ( ((x) >= SLOT_SB) && ((x) <= SLOT_SM8) )

#define SLOT_P999         999       /*- P999 -*/ /* for external TH Bus Interfaces */
#define SLOT_P1001      SLOT_SA     /*- P1001 -*/ /* for EX_HF_ADAPTER  */

/* Slot codes
 */

#define SLOT_P1             1       /*- P1 -*/
#define SLOT_P2             2       /*- P2 -*/
#define SLOT_P3             3       /*- P3 -*/
#define SLOT_P4             4       /*- P4 -*/
#define SLOT_P5             5       /*- P5 -*/
#define SLOT_P6             6       /*- P6 -*/
#define SLOT_P7             7       /*- P7 -*/
#define SLOT_P8             8       /*- P8 -*/
#define SLOT_P9             9       /*- P9 -*/
#define SLOT_P10           10       /*- P10 -*/
#define SLOT_P11           11       /*- P11 -*/
#define SLOT_P12           12       /*- P12 -*/
#define SLOT_P13           13       /*- P13 -*/
#define SLOT_P14           14       /*- P14 -*/
#define SLOT_P15           15       /*- P15 -*/
#define SLOT_P16           16       /*- P16 -*/
#define SLOT_P17           17       /*- P17 -*/
#define SLOT_P18           18       /*- P18 -*/
#define SLOT_P19           19       /*- P19 -*/
#define SLOT_P20           20       /*- P20 -*/
#define SLOT_P21           21       /*- P21 -*/
#define SLOT_P22           22       /*- P22 -*/
#define SLOT_P23           23       /*- P23 -*/
#define SLOT_P24           24       /*- P24 -*/
#define SLOT_P25           25       /*- P25 -*/
#define SLOT_P26           26       /*- P26 -*/
#define SLOT_P27           27       /*- P27 -*/
#define SLOT_P28           28       /*- P28 -*/
#define SLOT_P29           29       /*- P29 -*/
#define SLOT_P30           30       /*- P30 -*/
#define SLOT_P31           31       /*- P31 -*/
#define SLOT_P32           32       /*- P32 -*/
#define SLOT_P33           33       /*- P33 -*/
#define SLOT_P34           34       /*- P34 -*/
#define SLOT_P35           35       /*- P35 -*/
#define SLOT_P36           36       /*- P36 -*/
#define SLOT_P37           37       /*- P37 -*/
#define SLOT_P38           38       /*- P38 -*/
#define SLOT_P39           39       /*- P39 -*/
#define SLOT_P40           40       /*- P40 -*/
#define SLOT_P41           41       /*- P41 -*/
#define SLOT_P42           42       /*- P42 -*/
#define SLOT_P43           43       /*- P43 -*/
#define SLOT_P44           44       /*- P44 -*/
#define SLOT_P45           45       /*- P45 -*/
#define SLOT_P46           46       /*- P46 -*/
#define SLOT_P47           47       /*- P47 -*/
#define SLOT_P48           48       /*- P48 -*/
#define SLOT_P49           49       /*- P49 -*/
#define SLOT_P50           50       /*- P50 -*/
#define SLOT_P51           51       /*- P51 -*/
#define SLOT_P52           52       /*- P52 -*/
#define SLOT_P53           53       /*- P53 -*/
#define SLOT_P54           54       /*- P54 -*/
#define SLOT_P55           55       /*- P55 -*/
#define SLOT_P56           56       /*- P56 -*/
#define SLOT_P57           57       /*- P57 -*/
#define SLOT_P58           58       /*- P58 -*/
#define SLOT_P59           59       /*- P59 -*/
#define SLOT_P60           60       /*- P60 -*/ 
#define SLOT_P61           61       /*- P61 -*/
#define SLOT_P62           62       /*- P62 -*/
#define SLOT_P63           63       /*- P63 -*/
#define SLOT_P64           64       /*- P64 -*/
/* For EXTM SLOTS */
#define SLOT_P65           65       /*- P65 -*/
#define SLOT_P66           66       /*- P66 -*/
#define SLOT_P67           67       /*- P67 -*/
#define SLOT_P68           68       /*- P68 -*/
#define SLOT_P69           69       /*- P69 -*/
#define SLOT_P70           70       /*- P70 -*/
#define SLOT_P71           71       /*- P71 -*/
#define SLOT_P72           72       /*- P72 -*/
#define SLOT_P73           73       /*- P73 -*/
#define SLOT_P74           74       /*- P74 -*/
#define SLOT_P75           75       /*- P75 -*/
#define SLOT_P76           76       /*- P76 -*/
#define SLOT_P77           77       /*- P77 -*/
#define SLOT_P78           78       /*- P78 -*/
#define SLOT_P79           79       /*- P79 -*/
#define SLOT_P80           80       /*- P80 -*/
#define SLOT_P81           81       /*- P81 -*/
#define SLOT_P82           82       /*- P82 -*/
#define SLOT_P83           83       /*- P83 -*/
#define SLOT_P84           84       /*- P84 -*/
#define SLOT_P85           85       /*- P85 -*/
#define SLOT_P86           86       /*- P86 -*/
#define SLOT_P87           87       /*- P87 -*/
#define SLOT_P88           88       /*- P88 -*/
#define SLOT_P89           89       /*- P89 -*/
#define SLOT_P90           90       /*- P90 -*/
#define SLOT_P91           91       /*- P91 -*/
#define SLOT_P92           92       /*- P92 -*/
#define SLOT_P93           93       /*- P93 -*/
#define SLOT_P94           94       /*- P94 -*/
#define SLOT_P95           95       /*- P95 -*/
#define SLOT_P96           96       /*- P96 -*/
#define SLOT_P97           97       /*- P97 -*/
#define SLOT_P98           98       /*- P98 -*/
#define SLOT_P99           99       /*- P99 -*/

#define SLOT_P100         100       /*- P100 -*/
#define SLOT_P101         101       /*- P101 -*/
#define SLOT_P102         102       /*- P102 -*/
#define SLOT_P103         103       /*- P103 -*/
#define SLOT_P104         104       /*- P104 -*/
#define SLOT_P105         105       /*- P105 -*/
#define SLOT_P106         106       /*- P106 -*/
#define SLOT_P107         107       /*- P107 -*/
#define SLOT_P108         108       /*- P108 -*/
#define SLOT_P109         109       /*- P109 -*/
#define SLOT_P110         110       /*- P110 -*/
#define SLOT_P111         111       /*- P111 -*/
#define SLOT_P112         112       /*- P112 -*/
#define SLOT_P113         113       /*- P113 -*/
#define SLOT_P114         114       /*- P114 -*/
#define SLOT_P115         115       /*- P115 -*/
#define SLOT_P116         116       /*- P116 -*/
#define SLOT_P117         117       /*- P117 -*/
#define SLOT_P118         118       /*- P118 -*/
#define SLOT_P119         119       /*- P119 -*/
#define SLOT_P120         120       /*- P120 -*/
#define SLOT_P121         121       /*- P121 -*/
#define SLOT_P122         122       /*- P122 -*/
#define SLOT_P123         123       /*- P123 -*/
#define SLOT_P124         124       /*- P124 -*/
#define SLOT_P125         125       /*- P125 -*/
#define SLOT_P126         126       /*- P126 -*/
#define SLOT_P127         127       /*- P127 -*/
#define SLOT_P128         128       /*- P128 -*/
#define SLOT_P192         192       /*- P192 -*/
#define SLOT_P200         200       /*- P200 -*/
#define SLOT_P201         201       /*- P201 -*/
#define SLOT_P202         202       /*- P202 -*/
#define SLOT_P203         203       /*- P203 -*/
#define SLOT_P204         204       /*- P204 -*/
#define SLOT_P205         205       /*- P205 -*/
#define SLOT_P206         206       /*- P206 -*/
#define SLOT_P207         207       /*- P207 -*/
#define SLOT_P208         208       /*- P208 -*/
#define SLOT_P209         209       /*- P209 -*/
#define SLOT_P210         210       /*- P210 -*/
#define SLOT_P211         211       /*- P211 -*/
#define SLOT_P212         212       /*- P212 -*/
#define SLOT_P213         213       /*- P213 -*/
#define SLOT_P214         214       /*- P214 -*/
#define SLOT_P215         215       /*- P215 -*/
#define SLOT_P216         216       /*- P216 -*/
#define SLOT_P217         217       /*- P217 -*/
#define SLOT_P218         218       /*- P218 -*/
#define SLOT_P219         219       /*- P219 -*/
#define SLOT_P220         220       /*- P220 -*/
#define SLOT_P221         221       /*- P221 -*/
#define SLOT_P222         222       /*- P222 -*/
#define SLOT_P223         223       /*- P223 -*/
#define SLOT_P224         224       /*- P224 -*/
#define SLOT_P225         225       /*- P225 -*/
#define SLOT_P226         226       /*- P226 -*/
#define SLOT_P227         227       /*- P227 -*/
#define SLOT_P228         228       /*- P228 -*/
#define SLOT_P229         229       /*- P229 -*/
#define SLOT_P230         230       /*- P230 -*/
#define SLOT_P231         231       /*- P231 -*/
#define SLOT_P232         232       /*- P232 -*/
#define SLOT_P233         233       /*- P233 -*/
#define SLOT_P234         234       /*- P234 -*/
#define SLOT_P235         235       /*- P235 -*/
#define SLOT_P236         236       /*- P236 -*/
#define SLOT_P237         237       /*- P237 -*/
#define SLOT_P238         238       /*- P238 -*/
#define SLOT_P239         239       /*- P239 -*/
#define SLOT_P240         240       /*- P240 -*/
#define SLOT_P241         241       /*- P241 -*/
#define SLOT_P242         242       /*- P242 -*/
#define SLOT_P243         243       /*- P243 -*/
#define SLOT_P244         244       /*- P244 -*/
#define SLOT_P245         245       /*- P245 -*/
#define SLOT_P246         246       /*- P246 -*/
#define SLOT_P247         247       /*- P247 -*/
#define SLOT_P248         248       /*- P248 -*/
#define SLOT_P249         249       /*- P249 -*/
#define SLOT_P250         250       /*- P250 -*/
#define SLOT_P251         251       /*- P251 -*/
#define SLOT_P252         252       /*- P252 -*/
#define SLOT_P253         253       /*- P253 -*/
#define SLOT_P254         254       /*- P254 -*/
#define SLOT_P255         255       /*- P255 -*/
#define SLOT_P256         256       /*- P256 -*/

#define SLOT_P301         301       /*- P301 -*/
#define SLOT_P302         302       /*- P302 -*/
#define SLOT_P303         303       /*- P303 -*/
#define SLOT_P304         304       /*- P304 -*/
#define SLOT_P305         305       /*- P305 -*/
#define SLOT_P306         306       /*- P306 -*/
#define SLOT_P307         307       /*- P307 -*/
#define SLOT_P308         308       /*- P308 -*/
#define SLOT_P309         309       /*- P309 -*/
#define SLOT_P310         310       /*- P310 -*/
#define SLOT_P311         311       /*- P311 -*/
#define SLOT_P312         312       /*- P312 -*/
#define SLOT_P313         313       /*- P313 -*/
#define SLOT_P314         314       /*- P314 -*/
#define SLOT_P315         315       /*- P315 -*/
#define SLOT_P316         316       /*- P316 -*/
#define SLOT_P317         317       /*- P317 -*/
#define SLOT_P318         318       /*- P318 -*/
#define SLOT_P319         319       /*- P319 -*/
#define SLOT_P320         320       /*- P320 -*/
#define SLOT_P400         400       /*- P400 -*/
#define SLOT_P401         401       /*- P401 -*/
#define SLOT_P402         402       /*- P402 -*/
#define SLOT_P501         501       /*- P501 -*/
#define SLOT_P502         502       /*- P502 -*/
#define SLOT_P503         503       /*- P503 -*/
#define SLOT_P504         504       /*- P504 -*/
#define SLOT_P505         505       /*- P505 -*/
#define SLOT_P506         506       /*- P506 -*/
#define SLOT_P507         507       /*- P507 -*/
#define SLOT_P508         508       /*- P508 -*/
#define SLOT_P509         509       /*- P509 -*/
#define SLOT_P510         510       /*- P510 -*/
#define SLOT_P601         601       /*- P601 -*/
#define SLOT_P602         602       /*- P602 -*/
#define SLOT_P603         603       /*- P603 -*/
#define SLOT_P604         604       /*- P604 -*/
                    
/* Define slots for HPC TH crate
 */

#define BPN_SLOT_BASE          0       /*  */
#define BPS_SLOT_BASE       2000       /*  */

/* North backplane
 */

#define SLOT_BPN          (BPN_SLOT_BASE + 0  )  /*- BPN -*/
#define SLOT_N1           (BPN_SLOT_BASE + 1  )  /*- N1 -*/
#define SLOT_N2           (BPN_SLOT_BASE + 2  )  /*- N2 -*/
#define SLOT_N3           (BPN_SLOT_BASE + 3  )  /*- N3 -*/
#define SLOT_N4           (BPN_SLOT_BASE + 4  )  /*- N4 -*/
#define SLOT_N5           (BPN_SLOT_BASE + 5  )  /*- N5 -*/
#define SLOT_N6           (BPN_SLOT_BASE + 6  )  /*- N6 -*/
#define SLOT_N7           (BPN_SLOT_BASE + 7  )  /*- N7 -*/
#define SLOT_N8           (BPN_SLOT_BASE + 8  )  /*- N8 -*/
#define SLOT_N9           (BPN_SLOT_BASE + 9  )  /*- N9 -*/
#define SLOT_N10          (BPN_SLOT_BASE + 10 )  /*- N10 -*/
#define SLOT_N11          (BPN_SLOT_BASE + 11 )  /*- N11 -*/
#define SLOT_N12          (BPN_SLOT_BASE + 12 )  /*- N12 -*/
#define SLOT_N13          (BPN_SLOT_BASE + 13 )  /*- N13 -*/
#define SLOT_N14          (BPN_SLOT_BASE + 14 )  /*- N14 -*/
#define SLOT_N15          (BPN_SLOT_BASE + 15 )  /*- N15 -*/
#define SLOT_N16          (BPN_SLOT_BASE + 16 )  /*- N16 -*/
#define SLOT_N17          (BPN_SLOT_BASE + 17 )  /*- N17 -*/
#define SLOT_N18          (BPN_SLOT_BASE + 18 )  /*- N18 -*/
#define SLOT_N19          (BPN_SLOT_BASE + 19 )  /*- N19 -*/
#define SLOT_N20          (BPN_SLOT_BASE + 20 )  /*- N20 -*/
#define SLOT_N21          (BPN_SLOT_BASE + 21 )  /*- N21 -*/
#define SLOT_N22          (BPN_SLOT_BASE + 22 )  /*- N22 -*/
#define SLOT_N23          (BPN_SLOT_BASE + 23 )  /*- N23 -*/
#define SLOT_N24          (BPN_SLOT_BASE + 24 )  /*- N24 -*/
#define SLOT_N25          (BPN_SLOT_BASE + 25 )  /*- N25 -*/
#define SLOT_N26          (BPN_SLOT_BASE + 26 )  /*- N26 -*/
#define SLOT_N27          (BPN_SLOT_BASE + 27 )  /*- N27 -*/
#define SLOT_N28          (BPN_SLOT_BASE + 28 )  /*- N28 -*/
#define SLOT_N29          (BPN_SLOT_BASE + 29 )  /*- N29 -*/
#define SLOT_N30          (BPN_SLOT_BASE + 30 )  /*- N30 -*/
#define SLOT_N31          (BPN_SLOT_BASE + 31 )  /*- N31 -*/
#define SLOT_N32          (BPN_SLOT_BASE + 32 )  /*- N32 -*/
#define SLOT_N33          (BPN_SLOT_BASE + 33 )  /*- N33 -*/
#define SLOT_N34          (BPN_SLOT_BASE + 34 )  /*- N34 -*/
#define SLOT_N35          (BPN_SLOT_BASE + 35 )  /*- N35 -*/
#define SLOT_N36          (BPN_SLOT_BASE + 36 )  /*- N36 -*/
#define SLOT_N37          (BPN_SLOT_BASE + 37 )  /*- N37 -*/
#define SLOT_N38          (BPN_SLOT_BASE + 38 )  /*- N38 -*/
#define SLOT_N39          (BPN_SLOT_BASE + 39 )  /*- N39 -*/
#define SLOT_N40          (BPN_SLOT_BASE + 40 )  /*- N40 -*/
#define SLOT_N41          (BPN_SLOT_BASE + 41 )  /*- N41 -*/
#define SLOT_N42          (BPN_SLOT_BASE + 42 )  /*- N42 -*/
#define SLOT_N43          (BPN_SLOT_BASE + 43 )  /*- N43 -*/
#define SLOT_N44          (BPN_SLOT_BASE + 44 )  /*- N44 -*/
#define SLOT_N45          (BPN_SLOT_BASE + 45 )  /*- N45 -*/
#define SLOT_N46          (BPN_SLOT_BASE + 46 )  /*- N46 -*/
#define SLOT_N47          (BPN_SLOT_BASE + 47 )  /*- N47 -*/
#define SLOT_N48          (BPN_SLOT_BASE + 48 )  /*- N48 -*/
#define SLOT_N49          (BPN_SLOT_BASE + 49 )  /*- N49 -*/
#define SLOT_N50          (BPN_SLOT_BASE + 50 )  /*- N50 -*/
#define SLOT_N51          (BPN_SLOT_BASE + 51 )  /*- N51 -*/
#define SLOT_N52          (BPN_SLOT_BASE + 52 )  /*- N52 -*/
#define SLOT_N53          (BPN_SLOT_BASE + 53 )  /*- N53 -*/
#define SLOT_N54          (BPN_SLOT_BASE + 54 )  /*- N54 -*/
#define SLOT_N55          (BPN_SLOT_BASE + 55 )  /*- N55 -*/
#define SLOT_N56          (BPN_SLOT_BASE + 56 )  /*- N56 -*/
#define SLOT_N57          (BPN_SLOT_BASE + 57 )  /*- N57 -*/
#define SLOT_N58          (BPN_SLOT_BASE + 58 )  /*- N58 -*/
#define SLOT_N59          (BPN_SLOT_BASE + 59 )  /*- N59 -*/
#define SLOT_N60          (BPN_SLOT_BASE + 60 )  /*- N60 -*/
#define SLOT_N61          (BPN_SLOT_BASE + 61 )  /*- N61 -*/
#define SLOT_N62          (BPN_SLOT_BASE + 62 )  /*- N62 -*/
#define SLOT_N63          (BPN_SLOT_BASE + 63 )  /*- N63 -*/
#define SLOT_N64          (BPN_SLOT_BASE + 64 )  /*- N64 -*/

#define SLOT_N100          (BPN_SLOT_BASE + 100 ) /*- N100 -*/
#define SLOT_N101          (BPN_SLOT_BASE + 101 ) /*- N101 -*/
#define SLOT_N102          (BPN_SLOT_BASE + 102 ) /*- N102 -*/
#define SLOT_N103          (BPN_SLOT_BASE + 103 ) /*- N103 -*/
#define SLOT_N104          (BPN_SLOT_BASE + 104 ) /*- N104 -*/
#define SLOT_N105          (BPN_SLOT_BASE + 105 ) /*- N105 -*/
#define SLOT_N106          (BPN_SLOT_BASE + 106 ) /*- N106 -*/
#define SLOT_N107          (BPN_SLOT_BASE + 107 ) /*- N107 -*/
#define SLOT_N108          (BPN_SLOT_BASE + 108 ) /*- N108 -*/
#define SLOT_N109          (BPN_SLOT_BASE + 109 ) /*- N109 -*/
#define SLOT_N110          (BPN_SLOT_BASE + 110 ) /*- N110 -*/
#define SLOT_N111          (BPN_SLOT_BASE + 111 ) /*- N111 -*/
#define SLOT_N112          (BPN_SLOT_BASE + 112 ) /*- N112 -*/

/* South backplane
 */

#define SLOT_BPS          (BPS_SLOT_BASE + 0  )  /*- BPS -*/
#define SLOT_S1           (BPS_SLOT_BASE + 1  )  /*- S1 -*/
#define SLOT_S2           (BPS_SLOT_BASE + 2  )  /*- S2 -*/
#define SLOT_S3           (BPS_SLOT_BASE + 3  )  /*- S3 -*/
#define SLOT_S4           (BPS_SLOT_BASE + 4  )  /*- S4 -*/
#define SLOT_S5           (BPS_SLOT_BASE + 5  )  /*- S5 -*/
#define SLOT_S6           (BPS_SLOT_BASE + 6  )  /*- S6 -*/
#define SLOT_S7           (BPS_SLOT_BASE + 7  )  /*- S7 -*/
#define SLOT_S8           (BPS_SLOT_BASE + 8  )  /*- S8 -*/
#define SLOT_S9           (BPS_SLOT_BASE + 9  )  /*- S9 -*/
#define SLOT_S10          (BPS_SLOT_BASE + 10 )  /*- S10 -*/
#define SLOT_S11          (BPS_SLOT_BASE + 11 )  /*- S11 -*/
#define SLOT_S12          (BPS_SLOT_BASE + 12 )  /*- S12 -*/
#define SLOT_S13          (BPS_SLOT_BASE + 13 )  /*- S13 -*/
#define SLOT_S14          (BPS_SLOT_BASE + 14 )  /*- S14 -*/
#define SLOT_S15          (BPS_SLOT_BASE + 15 )  /*- S15 -*/
#define SLOT_S16          (BPS_SLOT_BASE + 16 )  /*- S16 -*/
#define SLOT_S17          (BPS_SLOT_BASE + 17 )  /*- S17 -*/
#define SLOT_S18          (BPS_SLOT_BASE + 18 )  /*- S18 -*/
#define SLOT_S19          (BPS_SLOT_BASE + 19 )  /*- S19 -*/
#define SLOT_S20          (BPS_SLOT_BASE + 20 )  /*- S20 -*/
#define SLOT_S21          (BPS_SLOT_BASE + 21 )  /*- S21 -*/
#define SLOT_S22          (BPS_SLOT_BASE + 22 )  /*- S22 -*/
#define SLOT_S23          (BPS_SLOT_BASE + 23 )  /*- S23 -*/
#define SLOT_S24          (BPS_SLOT_BASE + 24 )  /*- S24 -*/
#define SLOT_S25          (BPS_SLOT_BASE + 25 )  /*- S25 -*/
#define SLOT_S26          (BPS_SLOT_BASE + 26 )  /*- S26 -*/
#define SLOT_S27          (BPS_SLOT_BASE + 27 )  /*- S27 -*/
#define SLOT_S28          (BPS_SLOT_BASE + 28 )  /*- S28 -*/
#define SLOT_S29          (BPS_SLOT_BASE + 29 )  /*- S29 -*/
#define SLOT_S30          (BPS_SLOT_BASE + 30 )  /*- S30 -*/
#define SLOT_S31          (BPS_SLOT_BASE + 31 )  /*- S31 -*/
#define SLOT_S32          (BPS_SLOT_BASE + 32 )  /*- S32 -*/
#define SLOT_S33          (BPS_SLOT_BASE + 33 )  /*- S33 -*/
#define SLOT_S34          (BPS_SLOT_BASE + 34 )  /*- S34 -*/
#define SLOT_S35          (BPS_SLOT_BASE + 35 )  /*- S35 -*/
#define SLOT_S36          (BPS_SLOT_BASE + 36 )  /*- S36 -*/
#define SLOT_S37          (BPS_SLOT_BASE + 37 )  /*- S37 -*/
#define SLOT_S38          (BPS_SLOT_BASE + 38 )  /*- S38 -*/
#define SLOT_S39          (BPS_SLOT_BASE + 39 )  /*- S39 -*/
#define SLOT_S40          (BPS_SLOT_BASE + 40 )  /*- S40 -*/
#define SLOT_S41          (BPS_SLOT_BASE + 41 )  /*- S41 -*/
#define SLOT_S42          (BPS_SLOT_BASE + 42 )  /*- S42 -*/
#define SLOT_S43          (BPS_SLOT_BASE + 43 )  /*- S43 -*/
#define SLOT_S44          (BPS_SLOT_BASE + 44 )  /*- S44 -*/
#define SLOT_S45          (BPS_SLOT_BASE + 45 )  /*- S45 -*/
#define SLOT_S46          (BPS_SLOT_BASE + 46 )  /*- S46 -*/
#define SLOT_S47          (BPS_SLOT_BASE + 47 )  /*- S47 -*/
#define SLOT_S48          (BPS_SLOT_BASE + 48 )  /*- S48 -*/
#define SLOT_S49          (BPS_SLOT_BASE + 49 )  /*- S49 -*/
#define SLOT_S50          (BPS_SLOT_BASE + 50 )  /*- S50 -*/
#define SLOT_S51          (BPS_SLOT_BASE + 51 )  /*- S51 -*/
#define SLOT_S52          (BPS_SLOT_BASE + 52 )  /*- S52 -*/
#define SLOT_S53          (BPS_SLOT_BASE + 53 )  /*- S53 -*/
#define SLOT_S54          (BPS_SLOT_BASE + 54 )  /*- S54 -*/
#define SLOT_S55          (BPS_SLOT_BASE + 55 )  /*- S55 -*/
#define SLOT_S56          (BPS_SLOT_BASE + 56 )  /*- S56 -*/
#define SLOT_S57          (BPS_SLOT_BASE + 57 )  /*- S57 -*/
#define SLOT_S58          (BPS_SLOT_BASE + 58 )  /*- S58 -*/
#define SLOT_S59          (BPS_SLOT_BASE + 59 )  /*- S59 -*/
#define SLOT_S60          (BPS_SLOT_BASE + 60 )  /*- S60 -*/
#define SLOT_S61          (BPS_SLOT_BASE + 61 )  /*- S61 -*/
#define SLOT_S62          (BPS_SLOT_BASE + 62 )  /*- S62 -*/
#define SLOT_S63          (BPS_SLOT_BASE + 63 )  /*- S63 -*/
#define SLOT_S64          (BPS_SLOT_BASE + 64 )  /*- S64 -*/

#define SLOT_S100         (BPS_SLOT_BASE + 100 ) /*- S100 -*/
#define SLOT_S101         (BPS_SLOT_BASE + 101 ) /*- S101 -*/
#define SLOT_S102         (BPS_SLOT_BASE + 102 ) /*- S102 -*/
#define SLOT_S103         (BPS_SLOT_BASE + 103 ) /*- S103 -*/
#define SLOT_S104         (BPS_SLOT_BASE + 104 ) /*- S104 -*/
#define SLOT_S105         (BPS_SLOT_BASE + 105 ) /*- S105 -*/
#define SLOT_S106         (BPS_SLOT_BASE + 106 ) /*- S106 -*/
#define SLOT_S107         (BPS_SLOT_BASE + 107 ) /*- S107 -*/
#define SLOT_S108         (BPS_SLOT_BASE + 108 ) /*- S108 -*/
#define SLOT_S109         (BPS_SLOT_BASE + 109 ) /*- S109 -*/
#define SLOT_S110         (BPS_SLOT_BASE + 110 ) /*- S110 -*/
#define SLOT_S111         (BPS_SLOT_BASE + 111 ) /*- S111 -*/
#define SLOT_S112         (BPS_SLOT_BASE + 112 ) /*- S112 -*/

/***********************************************************/
/*                                                         */
/*  Fusion HF Test Head Slots                              */
/*                                                         */
/***********************************************************/
#define SLOT_JA01      1       /*- JA01 -*/
#define SLOT_JA02      2       /*- JA02 -*/
#define SLOT_JA03      3       /*- JA03 -*/
#define SLOT_JA04      4       /*- JA04 -*/
#define SLOT_JA05      5       /*- JA05 -*/
#define SLOT_JA06      6       /*- JA06 -*/
#define SLOT_JA07      7       /*- JA07 -*/
#define SLOT_JA08      8       /*- JA08 -*/
#define SLOT_JA09      9       /*- JA09 -*/
#define SLOT_JA10     10       /*- JA10 -*/
#define SLOT_JA11     11       /*- JA11 -*/
#define SLOT_JA12     12       /*- JA12 -*/
#define SLOT_JA13     13       /*- JA13 -*/
#define SLOT_JA14     14       /*- JA14 -*/
#define SLOT_JA15     15       /*- JA15 -*/
#define SLOT_JA16     16       /*- JA16 -*/
#define SLOT_JA17     17       /*- JA17 -*/
#define SLOT_JA18     18       /*- JA18 -*/
#define SLOT_JA19     19       /*- JA19 -*/
#define SLOT_JA20     20       /*- JA20 -*/
#define SLOT_JA21     21       /*- JA21 -*/
#define SLOT_JA22     22       /*- JA22 -*/
#define SLOT_JA23     23       /*- JA23 -*/
#define SLOT_JA24     24       /*- JA24 -*/
#define SLOT_JA25     25       /*- JA25 -*/
#define SLOT_JA26     26       /*- JA26 -*/
#define SLOT_JA27     27       /*- JA27 -*/
#define SLOT_JA28     28       /*- JA28 -*/
#define SLOT_JA29     29       /*- JA29 -*/
#define SLOT_JA30     30       /*- JA30 -*/
#define SLOT_JA31     31       /*- JA31 -*/
#define SLOT_JA32     32       /*- JA32 -*/
#define SLOT_JA33     33       /*- JA33 -*/
#define SLOT_JA34     34       /*- JA34 -*/
#define SLOT_JA35     35       /*- JA35 -*/
#define SLOT_JA99     99       /*- JA99 -*/

/* Digital crate slots */
#define SLOT_J01       1       /*- J01 -*/
#define SLOT_J02       2       /*- J02 -*/
#define SLOT_J03       3       /*- J03 -*/
#define SLOT_J04       4       /*- J04 -*/
#define SLOT_J05       5       /*- J05 -*/
#define SLOT_J06       6       /*- J06 -*/
#define SLOT_J07       7       /*- J07 -*/
#define SLOT_J08       8       /*- J08 -*/
#define SLOT_J09       9       /*- J09 -*/
#define SLOT_J10      10       /*- J10 -*/
#define SLOT_J11      11       /*- J11 -*/
#define SLOT_J12      12       /*- J12 -*/
#define SLOT_J13      13       /*- J13 -*/
#define SLOT_J14      14       /*- J14 -*/
#define SLOT_J15      15       /*- J15 -*/
#define SLOT_J16      16       /*- J16 -*/
#define SLOT_J17      17       /*- J17 -*/
#define SLOT_J18      18       /*- J18 -*/
#define SLOT_J19      19       /*- J19 -*/
#define SLOT_J20      20       /*- J20 -*/
#define SLOT_J21      21       /*- J21 -*/
#define SLOT_J22      22       /*- J22 -*/
#define SLOT_J23      23       /*- J23 -*/
#define SLOT_J24      24       /*- J24 -*/
/* End digital crate slots */

#define SLOT_J415    415       /*- J415 -*/
#define SLOT_J425    425       /*- J425 -*/
#define SLOT_J435    435       /*- J435 -*/
#define SLOT_J445    445       /*- J445 -*/
#define SLOT_J455    455       /*- J455 -*/
#define SLOT_J465    465       /*- J465 -*/
#define SLOT_J475    475       /*- J475 -*/
#define SLOT_J485    485       /*- J485 -*/

#define SLOT_J515    515       /*- J515 -*/
#define SLOT_J525    525       /*- J525 -*/
#define SLOT_J535    535       /*- J535 -*/
#define SLOT_J545    545       /*- J545 -*/
#define SLOT_J555    555       /*- J555 -*/
#define SLOT_J565    565       /*- J565 -*/
#define SLOT_J575    575       /*- J575 -*/
#define SLOT_J585    585       /*- J585 -*/

#define SLOT_J2000  2000       /*- J2000 -*/
#define SLOT_J2001  2001       /*- J2001 -*/
#define SLOT_J2002  2002       /*- J2002 -*/
#define SLOT_J2003  2003       /*- J2003 -*/
#define SLOT_J2004  2004       /*- J2004 -*/
#define SLOT_J2005  2005       /*- J2005 -*/
#define SLOT_J2006  2006       /*- J2006 -*/
#define SLOT_J2007  2007       /*- J2007 -*/
#define SLOT_J2008  2008       /*- J2008 -*/
#define SLOT_J2009  2009       /*- J2009 -*/
#define SLOT_J2010  2010       /*- J2010 -*/
#define SLOT_J2011  2011       /*- J2011 -*/
#define SLOT_J2012  2012       /*- J2012 -*/
#define SLOT_J2013  2013       /*- J2013 -*/
#define SLOT_J2014  2014       /*- J2014 -*/
#define SLOT_J2015  2015       /*- J2015 -*/
#define SLOT_J2016  2016       /*- J2016 -*/
#define SLOT_J2017  2017       /*- J2017 -*/
#define SLOT_J2018  2018       /*- J2018 -*/
#define SLOT_J2019  2019       /*- J2019 -*/
#define SLOT_J2020  2020       /*- J2020 -*/
#define SLOT_J2021  2021       /*- J2021 -*/
#define SLOT_J2022  2022       /*- J2022 -*/
#define SLOT_J2023  2023       /*- J2023 -*/
#define SLOT_J2024  2024       /*- J2024 -*/
#define SLOT_J2025  2025       /*- J2025 -*/
#define SLOT_J2026  2026       /*- J2026 -*/
#define SLOT_J2027  2027       /*- J2027 -*/
#define SLOT_J2028  2028       /*- J2028 -*/
#define SLOT_J2029  2029       /*- J2029 -*/
#define SLOT_J2030  2030       /*- J2030 -*/
#define SLOT_J2031  2031       /*- J2031 -*/
#define SLOT_J2032  2032       /*- J2032 -*/
#define SLOT_J2033  2033       /*- J2033 -*/
#define SLOT_J2034  2034       /*- J2034 -*/
#define SLOT_J2035  2035       /*- J2035 -*/
#define SLOT_J2036  2036       /*- J2036 -*/
#define SLOT_J2037  2037       /*- J2037 -*/
#define SLOT_J2038  2038       /*- J2038 -*/
#define SLOT_J2039  2039       /*- J2039 -*/
#define SLOT_J2040  2040       /*- J2040 -*/
#define SLOT_J2041  2041       /*- J2041 -*/
#define SLOT_J2042  2042       /*- J2042 -*/
#define SLOT_J2043  2043       /*- J2043 -*/
#define SLOT_J2044  2044       /*- J2044 -*/
#define SLOT_J2045  2045       /*- J2045 -*/
#define SLOT_J2046  2046       /*- J2046 -*/
#define SLOT_J2047  2047       /*- J2047 -*/
#define SLOT_J2048  2048       /*- J2048 -*/
#define SLOT_J2049  2049       /*- J2049 -*/
#define SLOT_J2050  2050       /*- J2050 -*/
#define SLOT_J2051  2051       /*- J2051 -*/
#define SLOT_J2052  2052       /*- J2052 -*/
#define SLOT_J2053  2053       /*- J2053 -*/
#define SLOT_J2054  2054       /*- J2054 -*/
#define SLOT_J2055  2055       /*- J2055 -*/
#define SLOT_J2056  2056       /*- J2056 -*/
#define SLOT_J2057  2057       /*- J2057 -*/
#define SLOT_J2058  2058       /*- J2058 -*/
#define SLOT_J2059  2059       /*- J2059 -*/
#define SLOT_J2060  2060       /*- J2060 -*/
#define SLOT_J2061  2061       /*- J2061 -*/
#define SLOT_J2062  2062       /*- J2062 -*/
#define SLOT_J2063  2063       /*- J2063 -*/
#define SLOT_J2064  2064       /*- J2064 -*/

/* Added additional Slots for VX5_EPC support */
#define SLOT_J2065  2065       /*- J2065 -*/
#define SLOT_J2066  2066       /*- J2066 -*/
#define SLOT_J2067  2067       /*- J2067 -*/
#define SLOT_J2068  2068       /*- J2068 -*/
#define SLOT_J2069  2069       /*- J2069 -*/
#define SLOT_J2070  2070       /*- J2070 -*/
#define SLOT_J2071  2071       /*- J2071 -*/
#define SLOT_J2072  2072       /*- J2072 -*/
#define SLOT_J2073  2073       /*- J2073 -*/
#define SLOT_J2074  2074       /*- J2074 -*/
#define SLOT_J2075  2075       /*- J2075 -*/
#define SLOT_J2076  2076       /*- J2076 -*/
#define SLOT_J2077  2077       /*- J2077 -*/
#define SLOT_J2078  2078       /*- J2078 -*/
#define SLOT_J2079  2079       /*- J2079 -*/
#define SLOT_J2080  2080       /*- J2080 -*/
#define SLOT_J2081  2081       /*- J2081 -*/
#define SLOT_J2082  2082       /*- J2082 -*/
#define SLOT_J2083  2083       /*- J2083 -*/
#define SLOT_J2084  2084       /*- J2084 -*/
#define SLOT_J2085  2085       /*- J2085 -*/
#define SLOT_J2086  2086       /*- J2086 -*/
#define SLOT_J2087  2087       /*- J2087 -*/
#define SLOT_J2088  2088       /*- J2088 -*/
#define SLOT_J2089  2089       /*- J2089 -*/
#define SLOT_J2090  2090       /*- J2090 -*/
#define SLOT_J2091  2091       /*- J2091 -*/
#define SLOT_J2092  2092       /*- J2092 -*/
#define SLOT_J2093  2093       /*- J2093 -*/
#define SLOT_J2094  2094       /*- J2094 -*/
#define SLOT_J2095  2095       /*- J2095 -*/
#define SLOT_J2096  2096       /*- J2096 -*/
#define SLOT_J2097  2097       /*- J2097 -*/
#define SLOT_J2098  2098       /*- J2098 -*/
#define SLOT_J2099  2099       /*- J2099 -*/
#define SLOT_J2100  2100       /*- J2100 -*/
#define SLOT_J2101  2101       /*- J2101 -*/
#define SLOT_J2102  2102       /*- J2102 -*/
#define SLOT_J2103  2103       /*- J2103 -*/
#define SLOT_J2104  2104       /*- J2104 -*/
#define SLOT_J2105  2105       /*- J2105 -*/
#define SLOT_J2106  2106       /*- J2106 -*/
#define SLOT_J2107  2107       /*- J2107 -*/
#define SLOT_J2108  2108       /*- J2108 -*/
#define SLOT_J2109  2109       /*- J2109 -*/
#define SLOT_J2110  2110       /*- J2110 -*/
#define SLOT_J21  21       /*- J21 -*/
#define SLOT_J21  21       /*- J21 -*/
#define SLOT_J21  21       /*- J21 -*/
#define SLOT_J21  21       /*- J21 -*/

#define SLOT_J2101  2101       /*- J2101 -*/
#define SLOT_J2102  2102       /*- J2102 -*/
#define SLOT_J2103  2103       /*- J2103 -*/
#define SLOT_J2104  2104       /*- J2104 -*/
#define SLOT_J2200  2200       /*- J2200 -*/
#define SLOT_J2201  2201       /*- J2201 -*/
#define SLOT_J2202  2202       /*- J2202 -*/
#define SLOT_J2203  2203       /*- J2203 -*/




/* Offset the HSS box number by 1 so box 0 is not confused with the backplane
*  Note: If renumbering, slot numbers must be in order and consecutive
*/
#define SLOT_BOX_0      1      /*- BOX_0    -*/
#define SLOT_BOX_1      2      /*- BOX_1    -*/
#define SLOT_BOX_2      3      /*- BOX_2    -*/
#define SLOT_BOX_3      4      /*- BOX_3    -*/
#define SLOT_BOX_4      5      /*- BOX_4    -*/
#define SLOT_BOX_5      6      /*- BOX_5    -*/
#define SLOT_BOX_6      7      /*- BOX_6    -*/
#define SLOT_BOX_7      8      /*- BOX_7    -*/
#define SLOT_BOX_8      9      /*- BOX_8    -*/
#define SLOT_BOX_9      10     /*- BOX_9    -*/
#define SLOT_BOX_10     11     /*- BOX_10   -*/
#define SLOT_BOX_11     12     /*- BOX_11   -*/
#define SLOT_BOX_12     13     /*- BOX_12   -*/
#define SLOT_BOX_13     14     /*- BOX_13   -*/
#define SLOT_BOX_14     15     /*- BOX_14   -*/
#define SLOT_BOX_15     16     /*- BOX_15   -*/
#define SLOT_BOX_16     17     /*- BOX_16   -*/
#define SLOT_BOX_17     18     /*- BOX_17   -*/
#define SLOT_BOX_18     19     /*- BOX_18   -*/
#define SLOT_BOX_19     20     /*- BOX_19   -*/
#define SLOT_BOX_20     21     /*- BOX_20   -*/
#define SLOT_BOX_21     22     /*- BOX_21   -*/
#define SLOT_BOX_22     23     /*- BOX_22   -*/
#define SLOT_BOX_23     24     /*- BOX_23   -*/
#define SLOT_BOX_24     25     /*- BOX_24   -*/
#define SLOT_BOX_25     26     /*- BOX_25   -*/
#define SLOT_BOX_26     27     /*- BOX_26   -*/
#define SLOT_BOX_27     28     /*- BOX_27   -*/
#define SLOT_BOX_28     29     /*- BOX_28   -*/
#define SLOT_BOX_29     30     /*- BOX_29   -*/
#define SLOT_BOX_30     31     /*- BOX_30   -*/
#define SLOT_BOX_31     32     /*- BOX_31   -*/
#define SLOT_BOX_32     33     /*- BOX_32   -*/
#define SLOT_BOX_33     34     /*- BOX_33   -*/
#define SLOT_BOX_34     35     /*- BOX_34   -*/
#define SLOT_BOX_35     36     /*- BOX_35   -*/
#define SLOT_BOX_36     37     /*- BOX_36   -*/
#define SLOT_BOX_37     38     /*- BOX_37   -*/
#define SLOT_BOX_38     39     /*- BOX_38   -*/
#define SLOT_BOX_39     40     /*- BOX_39   -*/
#define SLOT_BOX_40     41     /*- BOX_40   -*/
#define SLOT_BOX_41     42     /*- BOX_41   -*/
#define SLOT_BOX_42     43     /*- BOX_42   -*/
#define SLOT_BOX_43     44     /*- BOX_43   -*/
#define SLOT_BOX_44     45     /*- BOX_44   -*/
#define SLOT_BOX_45     46     /*- BOX_45   -*/
#define SLOT_BOX_46     47     /*- BOX_46   -*/
#define SLOT_BOX_47     48     /*- BOX_47   -*/
#define SLOT_BOX_48     49     /*- BOX_48   -*/
#define SLOT_BOX_49     50     /*- BOX_49   -*/
#define SLOT_BOX_50     51     /*- BOX_50   -*/
#define SLOT_BOX_51     52     /*- BOX_51   -*/
#define SLOT_BOX_52     53     /*- BOX_52   -*/
#define SLOT_BOX_53     54     /*- BOX_53   -*/
#define SLOT_BOX_54     55     /*- BOX_54   -*/
#define SLOT_BOX_55     56     /*- BOX_55   -*/
#define SLOT_BOX_56     57     /*- BOX_56   -*/
#define SLOT_BOX_57     58     /*- BOX_57   -*/
#define SLOT_BOX_58     59     /*- BOX_58   -*/
#define SLOT_BOX_59     60     /*- BOX_59   -*/
#define SLOT_BOX_60     61     /*- BOX_60   -*/
#define SLOT_BOX_61     62     /*- BOX_61   -*/
#define SLOT_BOX_62     63     /*- BOX_62   -*/
#define SLOT_BOX_63     64     /*- BOX_63   -*/
#define SLOT_BOX_64     65     /*- BOX_64   -*/
#define SLOT_BOX_65     66     /*- BOX_65   -*/
#define SLOT_BOX_66     67     /*- BOX_66   -*/
#define SLOT_BOX_67     68     /*- BOX_67   -*/
#define SLOT_BOX_68     69     /*- BOX_68   -*/
#define SLOT_BOX_69     70     /*- BOX_69   -*/
#define SLOT_BOX_70     71     /*- BOX_70   -*/
#define SLOT_BOX_71     72     /*- BOX_71   -*/
#define SLOT_BOX_72     73     /*- BOX_72   -*/
#define SLOT_BOX_73     74     /*- BOX_73   -*/
#define SLOT_BOX_74     75     /*- BOX_74   -*/
#define SLOT_BOX_75     76     /*- BOX_75   -*/
#define SLOT_BOX_76     77     /*- BOX_76   -*/
#define SLOT_BOX_77     78     /*- BOX_77   -*/
#define SLOT_BOX_78     79     /*- BOX_78   -*/
#define SLOT_BOX_79     80     /*- BOX_79   -*/
#define SLOT_BOX_80     81     /*- BOX_80   -*/
#define SLOT_BOX_81     82     /*- BOX_81   -*/
#define SLOT_BOX_82     83     /*- BOX_82   -*/
#define SLOT_BOX_83     84     /*- BOX_83   -*/
#define SLOT_BOX_84     85     /*- BOX_84   -*/
#define SLOT_BOX_85     86     /*- BOX_85   -*/
#define SLOT_BOX_86     87     /*- BOX_86   -*/
#define SLOT_BOX_87     88     /*- BOX_87   -*/
#define SLOT_BOX_88     89     /*- BOX_88   -*/
#define SLOT_BOX_89     90     /*- BOX_89   -*/
#define SLOT_BOX_90     91     /*- BOX_90   -*/
#define SLOT_BOX_91     92     /*- BOX_91   -*/
#define SLOT_BOX_92     93     /*- BOX_92   -*/
#define SLOT_BOX_93     94     /*- BOX_93   -*/
#define SLOT_BOX_94     95     /*- BOX_94   -*/
#define SLOT_BOX_95     96     /*- BOX_95   -*/
#define SLOT_BOX_96     97     /*- BOX_96   -*/
#define SLOT_BOX_97     98     /*- BOX_97   -*/
#define SLOT_BOX_98     99     /*- BOX_98   -*/
#define SLOT_BOX_99     100    /*- BOX_99   -*/
#define SLOT_BOX_100    101    /*- BOX_100  -*/
#define SLOT_BOX_101    102    /*- BOX_101  -*/
#define SLOT_BOX_102    103    /*- BOX_102  -*/
#define SLOT_BOX_103    104    /*- BOX_103  -*/
#define SLOT_BOX_104    105    /*- BOX_104  -*/
#define SLOT_BOX_105    106    /*- BOX_105  -*/
#define SLOT_BOX_106    107    /*- BOX_106  -*/
#define SLOT_BOX_107    108    /*- BOX_107  -*/
#define SLOT_BOX_108    109    /*- BOX_108  -*/
#define SLOT_BOX_109    110    /*- BOX_109  -*/
#define SLOT_BOX_110    111    /*- BOX_110  -*/
#define SLOT_BOX_111    112    /*- BOX_111  -*/
#define SLOT_BOX_112    113    /*- BOX_112  -*/
#define SLOT_BOX_113    114    /*- BOX_113  -*/
#define SLOT_BOX_114    115    /*- BOX_114  -*/
#define SLOT_BOX_115    116    /*- BOX_115  -*/
#define SLOT_BOX_116    117    /*- BOX_116  -*/
#define SLOT_BOX_117    118    /*- BOX_117  -*/
#define SLOT_BOX_118    119    /*- BOX_118  -*/
#define SLOT_BOX_119    120    /*- BOX_119  -*/
#define SLOT_BOX_120    121    /*- BOX_120  -*/
#define SLOT_BOX_121    122    /*- BOX_121  -*/
#define SLOT_BOX_122    123    /*- BOX_122  -*/
#define SLOT_BOX_123    124    /*- BOX_123  -*/
#define SLOT_BOX_124    125    /*- BOX_124  -*/
#define SLOT_BOX_125    126    /*- BOX_125  -*/
#define SLOT_BOX_126    127    /*- BOX_126  -*/
#define SLOT_BOX_127    128    /*- BOX_127  -*/
#define SLOT_BOX_128    129    /*- BOX_128  -*/
#define SLOT_BOX_129    130    /*- BOX_129  -*/
#define SLOT_BOX_130    131    /*- BOX_130  -*/
#define SLOT_BOX_131    132    /*- BOX_131  -*/
#define SLOT_BOX_132    133    /*- BOX_132  -*/
#define SLOT_BOX_133    134    /*- BOX_133  -*/
#define SLOT_BOX_134    135    /*- BOX_134  -*/
#define SLOT_BOX_135    136    /*- BOX_135  -*/
#define SLOT_BOX_136    137    /*- BOX_136  -*/
#define SLOT_BOX_137    138    /*- BOX_137  -*/
#define SLOT_BOX_138    139    /*- BOX_138  -*/
#define SLOT_BOX_139    140    /*- BOX_139  -*/
#define SLOT_BOX_140    141    /*- BOX_140  -*/
#define SLOT_BOX_141    142    /*- BOX_141  -*/
#define SLOT_BOX_142    143    /*- BOX_142  -*/
#define SLOT_BOX_143    144    /*- BOX_143  -*/
#define SLOT_BOX_144    145    /*- BOX_144  -*/
#define SLOT_BOX_145    146    /*- BOX_145  -*/
#define SLOT_BOX_146    147    /*- BOX_146  -*/
#define SLOT_BOX_147    148    /*- BOX_147  -*/
#define SLOT_BOX_148    149    /*- BOX_148  -*/
#define SLOT_BOX_149    150    /*- BOX_149  -*/
#define SLOT_BOX_150    151    /*- BOX_150  -*/
#define SLOT_BOX_151    152    /*- BOX_151  -*/
#define SLOT_BOX_152    153    /*- BOX_152  -*/
#define SLOT_BOX_153    154    /*- BOX_153  -*/
#define SLOT_BOX_154    155    /*- BOX_154  -*/
#define SLOT_BOX_155    156    /*- BOX_155  -*/
#define SLOT_BOX_156    157    /*- BOX_156  -*/
#define SLOT_BOX_157    158    /*- BOX_157  -*/
#define SLOT_BOX_158    159    /*- BOX_158  -*/
#define SLOT_BOX_159    160    /*- BOX_159  -*/
#define SLOT_BOX_160    161    /*- BOX_160  -*/
#define SLOT_BOX_161    162    /*- BOX_161  -*/
#define SLOT_BOX_162    163    /*- BOX_162  -*/
#define SLOT_BOX_163    164    /*- BOX_163  -*/
#define SLOT_BOX_164    165    /*- BOX_164  -*/
#define SLOT_BOX_165    166    /*- BOX_165  -*/
#define SLOT_BOX_166    167    /*- BOX_166  -*/
#define SLOT_BOX_167    168    /*- BOX_167  -*/
#define SLOT_BOX_168    169    /*- BOX_168  -*/
#define SLOT_BOX_169    170    /*- BOX_169  -*/
#define SLOT_BOX_170    171    /*- BOX_170  -*/
#define SLOT_BOX_171    172    /*- BOX_171  -*/
#define SLOT_BOX_172    173    /*- BOX_172  -*/
#define SLOT_BOX_173    174    /*- BOX_173  -*/
#define SLOT_BOX_174    175    /*- BOX_174  -*/
#define SLOT_BOX_175    176    /*- BOX_175  -*/
#define SLOT_BOX_176    177    /*- BOX_176  -*/
#define SLOT_BOX_177    178    /*- BOX_177  -*/
#define SLOT_BOX_178    179    /*- BOX_178  -*/
#define SLOT_BOX_179    180    /*- BOX_179  -*/
#define SLOT_BOX_180    181    /*- BOX_180  -*/
#define SLOT_BOX_181    182    /*- BOX_181  -*/
#define SLOT_BOX_182    183    /*- BOX_182  -*/
#define SLOT_BOX_183    184    /*- BOX_183  -*/
#define SLOT_BOX_184    185    /*- BOX_184  -*/
#define SLOT_BOX_185    186    /*- BOX_185  -*/
#define SLOT_BOX_186    187    /*- BOX_186  -*/
#define SLOT_BOX_187    188    /*- BOX_187  -*/
#define SLOT_BOX_188    189    /*- BOX_188  -*/
#define SLOT_BOX_189    190    /*- BOX_189  -*/
#define SLOT_BOX_190    191    /*- BOX_190  -*/
#define SLOT_BOX_191    192    /*- BOX_191  -*/
#define SLOT_BOX_192    193    /*- BOX_192  -*/
#define SLOT_BOX_193    194    /*- BOX_193  -*/
#define SLOT_BOX_194    195    /*- BOX_194  -*/
#define SLOT_BOX_195    196    /*- BOX_195  -*/
#define SLOT_BOX_196    197    /*- BOX_196  -*/
#define SLOT_BOX_197    198    /*- BOX_197  -*/
#define SLOT_BOX_198    199    /*- BOX_198  -*/
#define SLOT_BOX_199    200    /*- BOX_199  -*/
#define SLOT_BOX_200    201    /*- BOX_200  -*/
#define SLOT_BOX_201    202    /*- BOX_201  -*/
#define SLOT_BOX_202    203    /*- BOX_202  -*/
#define SLOT_BOX_203    204    /*- BOX_203  -*/
#define SLOT_BOX_204    205    /*- BOX_204  -*/
#define SLOT_BOX_205    206    /*- BOX_205  -*/
#define SLOT_BOX_206    207    /*- BOX_206  -*/
#define SLOT_BOX_207    208    /*- BOX_207  -*/
#define SLOT_BOX_208    209    /*- BOX_208  -*/
#define SLOT_BOX_209    210    /*- BOX_209  -*/
#define SLOT_BOX_210    211    /*- BOX_210  -*/
#define SLOT_BOX_211    212    /*- BOX_211  -*/
#define SLOT_BOX_212    213    /*- BOX_212  -*/
#define SLOT_BOX_213    214    /*- BOX_213  -*/
#define SLOT_BOX_214    215    /*- BOX_214  -*/
#define SLOT_BOX_215    216    /*- BOX_215  -*/
#define SLOT_BOX_216    217    /*- BOX_216  -*/
#define SLOT_BOX_217    218    /*- BOX_217  -*/
#define SLOT_BOX_218    219    /*- BOX_218  -*/
#define SLOT_BOX_219    220    /*- BOX_219  -*/
#define SLOT_BOX_220    221    /*- BOX_220  -*/
#define SLOT_BOX_221    222    /*- BOX_221  -*/
#define SLOT_BOX_222    223    /*- BOX_222  -*/
#define SLOT_BOX_223    224    /*- BOX_223  -*/
#define SLOT_BOX_224    225    /*- BOX_224  -*/
#define SLOT_BOX_225    226    /*- BOX_225  -*/
#define SLOT_BOX_226    227    /*- BOX_226  -*/
#define SLOT_BOX_227    228    /*- BOX_227  -*/
#define SLOT_BOX_228    229    /*- BOX_228  -*/
#define SLOT_BOX_229    230    /*- BOX_229  -*/
#define SLOT_BOX_230    231    /*- BOX_230  -*/
#define SLOT_BOX_231    232    /*- BOX_231  -*/
#define SLOT_BOX_232    233    /*- BOX_232  -*/
#define SLOT_BOX_233    234    /*- BOX_233  -*/
#define SLOT_BOX_234    235    /*- BOX_234  -*/
#define SLOT_BOX_235    236    /*- BOX_235  -*/
#define SLOT_BOX_236    237    /*- BOX_236  -*/
#define SLOT_BOX_237    238    /*- BOX_237  -*/
#define SLOT_BOX_238    239    /*- BOX_238  -*/
#define SLOT_BOX_239    240    /*- BOX_239  -*/
#define SLOT_BOX_256    241    /*- BOX_256  -*/   /* Box 240 - 255 are not available. After this, only */
#define SLOT_BOX_272    242    /*- BOX_272  -*/   /*  every 16th box is available until 512 */
#define SLOT_BOX_288    243    /*- BOX_288  -*/
#define SLOT_BOX_304    244    /*- BOX_304  -*/
#define SLOT_BOX_320    245    /*- BOX_320  -*/
#define SLOT_BOX_336    246    /*- BOX_336  -*/
#define SLOT_BOX_352    247    /*- BOX_352  -*/
#define SLOT_BOX_368    248    /*- BOX_368  -*/
#define SLOT_BOX_384    249    /*- BOX_384  -*/
#define SLOT_BOX_400    250    /*- BOX_400  -*/
#define SLOT_BOX_416    251    /*- BOX_416  -*/
#define SLOT_BOX_432    252    /*- BOX_432  -*/
#define SLOT_BOX_448    253    /*- BOX_448  -*/
#define SLOT_BOX_464    254    /*- BOX_464  -*/
#define SLOT_BOX_480    255    /*- BOX_480  -*/
#define SLOT_BOX_496    256    /*- BOX_496  -*/
#define SLOT_BOX_512    257    /*- BOX_512  -*/  /* These boxes are for the huge crates */
#define SLOT_BOX_768    258    /*- BOX_768  -*/

/* Add hex #'s for boxes per SPR 91758 */

#define SLOT_BOX_0      1      /*- BOX_0x0    -*/
#define SLOT_BOX_1      2      /*- BOX_0x1    -*/
#define SLOT_BOX_2      3      /*- BOX_0x2    -*/
#define SLOT_BOX_3      4      /*- BOX_0x3    -*/
#define SLOT_BOX_4      5      /*- BOX_0x4    -*/
#define SLOT_BOX_5      6      /*- BOX_0x5    -*/
#define SLOT_BOX_6      7      /*- BOX_0x6    -*/
#define SLOT_BOX_7      8      /*- BOX_0x7    -*/
#define SLOT_BOX_8      9      /*- BOX_0x8    -*/
#define SLOT_BOX_9      10     /*- BOX_0x9    -*/
#define SLOT_BOX_10     11     /*- BOX_0xA    -*/
#define SLOT_BOX_11     12     /*- BOX_0xB    -*/
#define SLOT_BOX_12     13     /*- BOX_0xC    -*/
#define SLOT_BOX_13     14     /*- BOX_0xD    -*/
#define SLOT_BOX_14     15     /*- BOX_0xE   -*/
#define SLOT_BOX_15     16     /*- BOX_0xF   -*/
#define SLOT_BOX_16     17     /*- BOX_0x10   -*/
#define SLOT_BOX_17     18     /*- BOX_0x11   -*/
#define SLOT_BOX_18     19     /*- BOX_0x12   -*/
#define SLOT_BOX_19     20     /*- BOX_0x13   -*/
#define SLOT_BOX_20     21     /*- BOX_0x14   -*/
#define SLOT_BOX_21     22     /*- BOX_0x15   -*/
#define SLOT_BOX_22     23     /*- BOX_0x16   -*/
#define SLOT_BOX_23     24     /*- BOX_0x17   -*/
#define SLOT_BOX_24     25     /*- BOX_0x18   -*/
#define SLOT_BOX_25     26     /*- BOX_0x19   -*/
#define SLOT_BOX_26     27     /*- BOX_0x1A   -*/
#define SLOT_BOX_27     28     /*- BOX_0x1B   -*/
#define SLOT_BOX_28     29     /*- BOX_0x1C   -*/
#define SLOT_BOX_29     30     /*- BOX_0x1D   -*/
#define SLOT_BOX_30     31     /*- BOX_0x1E   -*/
#define SLOT_BOX_31     32     /*- BOX_0x1F   -*/
#define SLOT_BOX_32     33     /*- BOX_0x20   -*/
#define SLOT_BOX_33     34     /*- BOX_0x21   -*/
#define SLOT_BOX_34     35     /*- BOX_0x22   -*/
#define SLOT_BOX_35     36     /*- BOX_0x23   -*/
#define SLOT_BOX_36     37     /*- BOX_0x24   -*/
#define SLOT_BOX_37     38     /*- BOX_0x25   -*/
#define SLOT_BOX_38     39     /*- BOX_0x26   -*/
#define SLOT_BOX_39     40     /*- BOX_0x27   -*/
#define SLOT_BOX_40     41     /*- BOX_0x28   -*/
#define SLOT_BOX_41     42     /*- BOX_0x29   -*/
#define SLOT_BOX_42     43     /*- BOX_0x2A   -*/
#define SLOT_BOX_43     44     /*- BOX_0x2B   -*/
#define SLOT_BOX_44     45     /*- BOX_0x2C   -*/
#define SLOT_BOX_45     46     /*- BOX_0x2D   -*/
#define SLOT_BOX_46     47     /*- BOX_0x2E   -*/
#define SLOT_BOX_47     48     /*- BOX_0x2F   -*/
#define SLOT_BOX_48     49     /*- BOX_0x30   -*/
#define SLOT_BOX_49     50     /*- BOX_0x31   -*/
#define SLOT_BOX_50     51     /*- BOX_0x32   -*/
#define SLOT_BOX_51     52     /*- BOX_0x33   -*/
#define SLOT_BOX_52     53     /*- BOX_0x34   -*/
#define SLOT_BOX_53     54     /*- BOX_0x35   -*/
#define SLOT_BOX_54     55     /*- BOX_0x36   -*/
#define SLOT_BOX_55     56     /*- BOX_0x37   -*/
#define SLOT_BOX_56     57     /*- BOX_0x38   -*/
#define SLOT_BOX_57     58     /*- BOX_0x39   -*/
#define SLOT_BOX_58     59     /*- BOX_0x3A   -*/
#define SLOT_BOX_59     60     /*- BOX_0x3B   -*/
#define SLOT_BOX_60     61     /*- BOX_0x3C   -*/
#define SLOT_BOX_61     62     /*- BOX_0x3D   -*/
#define SLOT_BOX_62     63     /*- BOX_0x3E   -*/
#define SLOT_BOX_63     64     /*- BOX_0x3F   -*/
#define SLOT_BOX_64     65     /*- BOX_0x40   -*/
#define SLOT_BOX_65     66     /*- BOX_0x41   -*/
#define SLOT_BOX_66     67     /*- BOX_0x42   -*/
#define SLOT_BOX_67     68     /*- BOX_0x43   -*/
#define SLOT_BOX_68     69     /*- BOX_0x44   -*/
#define SLOT_BOX_69     70     /*- BOX_0x45   -*/
#define SLOT_BOX_70     71     /*- BOX_0x46   -*/
#define SLOT_BOX_71     72     /*- BOX_0x47   -*/
#define SLOT_BOX_72     73     /*- BOX_0x48   -*/
#define SLOT_BOX_73     74     /*- BOX_0x49   -*/
#define SLOT_BOX_74     75     /*- BOX_0x4A   -*/
#define SLOT_BOX_75     76     /*- BOX_0x4B   -*/
#define SLOT_BOX_76     77     /*- BOX_0x4C   -*/
#define SLOT_BOX_77     78     /*- BOX_0x4D   -*/
#define SLOT_BOX_78     79     /*- BOX_0x4E   -*/
#define SLOT_BOX_79     80     /*- BOX_0x4F   -*/
#define SLOT_BOX_80     81     /*- BOX_0x50   -*/
#define SLOT_BOX_81     82     /*- BOX_0x51   -*/
#define SLOT_BOX_82     83     /*- BOX_0x52   -*/
#define SLOT_BOX_83     84     /*- BOX_0x53   -*/
#define SLOT_BOX_84     85     /*- BOX_0x54   -*/
#define SLOT_BOX_85     86     /*- BOX_0x55   -*/
#define SLOT_BOX_86     87     /*- BOX_0x56   -*/
#define SLOT_BOX_87     88     /*- BOX_0x57   -*/
#define SLOT_BOX_88     89     /*- BOX_0x58   -*/
#define SLOT_BOX_89     90     /*- BOX_0x59   -*/
#define SLOT_BOX_90     91     /*- BOX_0x5A   -*/
#define SLOT_BOX_91     92     /*- BOX_0x5B   -*/
#define SLOT_BOX_92     93     /*- BOX_0x5C   -*/
#define SLOT_BOX_93     94     /*- BOX_0x5D   -*/
#define SLOT_BOX_94     95     /*- BOX_0x5E   -*/
#define SLOT_BOX_95     96     /*- BOX_0x5F   -*/
#define SLOT_BOX_96     97     /*- BOX_0x60   -*/
#define SLOT_BOX_97     98     /*- BOX_0x61   -*/
#define SLOT_BOX_98     99     /*- BOX_0x62   -*/
#define SLOT_BOX_99     100    /*- BOX_0x63   -*/
#define SLOT_BOX_100    101    /*- BOX_0x64  -*/
#define SLOT_BOX_101    102    /*- BOX_0x65  -*/
#define SLOT_BOX_102    103    /*- BOX_0x66  -*/
#define SLOT_BOX_103    104    /*- BOX_0x67  -*/
#define SLOT_BOX_104    105    /*- BOX_0x68  -*/
#define SLOT_BOX_105    106    /*- BOX_0x69  -*/
#define SLOT_BOX_106    107    /*- BOX_0x6A  -*/
#define SLOT_BOX_107    108    /*- BOX_0x6B  -*/
#define SLOT_BOX_108    109    /*- BOX_0x6C  -*/
#define SLOT_BOX_109    110    /*- BOX_0x6D  -*/
#define SLOT_BOX_110    111    /*- BOX_0x6E  -*/
#define SLOT_BOX_111    112    /*- BOX_0x6F  -*/
#define SLOT_BOX_112    113    /*- BOX_0x70  -*/
#define SLOT_BOX_113    114    /*- BOX_0x71  -*/
#define SLOT_BOX_114    115    /*- BOX_0x72  -*/
#define SLOT_BOX_115    116    /*- BOX_0x73  -*/
#define SLOT_BOX_116    117    /*- BOX_0x74  -*/
#define SLOT_BOX_117    118    /*- BOX_0x75  -*/
#define SLOT_BOX_118    119    /*- BOX_0x76  -*/
#define SLOT_BOX_119    120    /*- BOX_0x77  -*/
#define SLOT_BOX_120    121    /*- BOX_0x78  -*/
#define SLOT_BOX_121    122    /*- BOX_0x79  -*/
#define SLOT_BOX_122    123    /*- BOX_0x7A  -*/
#define SLOT_BOX_123    124    /*- BOX_0x7B  -*/
#define SLOT_BOX_124    125    /*- BOX_0x7C  -*/
#define SLOT_BOX_125    126    /*- BOX_0x7D  -*/
#define SLOT_BOX_126    127    /*- BOX_0x7E  -*/
#define SLOT_BOX_127    128    /*- BOX_0x7F  -*/
#define SLOT_BOX_128    129    /*- BOX_0x80  -*/
#define SLOT_BOX_129    130    /*- BOX_0x81  -*/
#define SLOT_BOX_130    131    /*- BOX_0x82  -*/
#define SLOT_BOX_131    132    /*- BOX_0x83  -*/
#define SLOT_BOX_132    133    /*- BOX_0x84  -*/
#define SLOT_BOX_133    134    /*- BOX_0x85  -*/
#define SLOT_BOX_134    135    /*- BOX_0x86  -*/
#define SLOT_BOX_135    136    /*- BOX_0x87  -*/
#define SLOT_BOX_136    137    /*- BOX_0x88  -*/
#define SLOT_BOX_137    138    /*- BOX_0x89  -*/
#define SLOT_BOX_138    139    /*- BOX_0x8A  -*/
#define SLOT_BOX_139    140    /*- BOX_0x8B  -*/
#define SLOT_BOX_140    141    /*- BOX_0x8C  -*/
#define SLOT_BOX_141    142    /*- BOX_0x8D  -*/
#define SLOT_BOX_142    143    /*- BOX_0x8E  -*/
#define SLOT_BOX_143    144    /*- BOX_0x8F  -*/
#define SLOT_BOX_144    145    /*- BOX_0x90  -*/
#define SLOT_BOX_145    146    /*- BOX_0x91  -*/
#define SLOT_BOX_146    147    /*- BOX_0x92  -*/
#define SLOT_BOX_147    148    /*- BOX_0x93  -*/
#define SLOT_BOX_148    149    /*- BOX_0x94  -*/
#define SLOT_BOX_149    150    /*- BOX_0x95  -*/
#define SLOT_BOX_150    151    /*- BOX_0x96  -*/
#define SLOT_BOX_151    152    /*- BOX_0x97  -*/
#define SLOT_BOX_152    153    /*- BOX_0x98  -*/
#define SLOT_BOX_153    154    /*- BOX_0x99  -*/
#define SLOT_BOX_154    155    /*- BOX_0x9A  -*/
#define SLOT_BOX_155    156    /*- BOX_0x9B  -*/
#define SLOT_BOX_156    157    /*- BOX_0x9C  -*/
#define SLOT_BOX_157    158    /*- BOX_0x9D  -*/
#define SLOT_BOX_158    159    /*- BOX_0x9E  -*/
#define SLOT_BOX_159    160    /*- BOX_0x9F  -*/
#define SLOT_BOX_160    161    /*- BOX_0xA0  -*/
#define SLOT_BOX_161    162    /*- BOX_0xA1  -*/
#define SLOT_BOX_162    163    /*- BOX_0xA2  -*/
#define SLOT_BOX_163    164    /*- BOX_0xA3  -*/
#define SLOT_BOX_164    165    /*- BOX_0xA4  -*/
#define SLOT_BOX_165    166    /*- BOX_0xA5  -*/
#define SLOT_BOX_166    167    /*- BOX_0xA6  -*/
#define SLOT_BOX_167    168    /*- BOX_0xA7  -*/
#define SLOT_BOX_168    169    /*- BOX_0xA8  -*/
#define SLOT_BOX_169    170    /*- BOX_0xA9  -*/
#define SLOT_BOX_170    171    /*- BOX_0xAA  -*/
#define SLOT_BOX_171    172    /*- BOX_0xAB  -*/
#define SLOT_BOX_172    173    /*- BOX_0xAC  -*/
#define SLOT_BOX_173    174    /*- BOX_0xAD  -*/
#define SLOT_BOX_174    175    /*- BOX_0xAE  -*/
#define SLOT_BOX_175    176    /*- BOX_0xAF  -*/
#define SLOT_BOX_176    177    /*- BOX_0xB0  -*/
#define SLOT_BOX_177    178    /*- BOX_0xB1  -*/
#define SLOT_BOX_178    179    /*- BOX_0xB2  -*/
#define SLOT_BOX_179    180    /*- BOX_0xB3  -*/
#define SLOT_BOX_180    181    /*- BOX_0xB4  -*/
#define SLOT_BOX_181    182    /*- BOX_0xB5  -*/
#define SLOT_BOX_182    183    /*- BOX_0xB6  -*/
#define SLOT_BOX_183    184    /*- BOX_0xB7  -*/
#define SLOT_BOX_184    185    /*- BOX_0xB8  -*/
#define SLOT_BOX_185    186    /*- BOX_0xB9  -*/
#define SLOT_BOX_186    187    /*- BOX_0xBA  -*/
#define SLOT_BOX_187    188    /*- BOX_0xBB  -*/
#define SLOT_BOX_188    189    /*- BOX_0xBC  -*/
#define SLOT_BOX_189    190    /*- BOX_0xBD  -*/
#define SLOT_BOX_190    191    /*- BOX_0xBE  -*/
#define SLOT_BOX_191    192    /*- BOX_0xBF  -*/
#define SLOT_BOX_192    193    /*- BOX_0xC0  -*/
#define SLOT_BOX_193    194    /*- BOX_0xC1  -*/
#define SLOT_BOX_194    195    /*- BOX_0xC2  -*/
#define SLOT_BOX_195    196    /*- BOX_0xC3  -*/
#define SLOT_BOX_196    197    /*- BOX_0xC4  -*/
#define SLOT_BOX_197    198    /*- BOX_0xC5  -*/
#define SLOT_BOX_198    199    /*- BOX_0xC6  -*/
#define SLOT_BOX_199    200    /*- BOX_0xC7  -*/
#define SLOT_BOX_200    201    /*- BOX_0xC8  -*/
#define SLOT_BOX_201    202    /*- BOX_0xC9  -*/
#define SLOT_BOX_202    203    /*- BOX_0xCA  -*/
#define SLOT_BOX_203    204    /*- BOX_0xCB  -*/
#define SLOT_BOX_204    205    /*- BOX_0xCC  -*/
#define SLOT_BOX_205    206    /*- BOX_0xCD  -*/
#define SLOT_BOX_206    207    /*- BOX_0xCE  -*/
#define SLOT_BOX_207    208    /*- BOX_0xCF  -*/
#define SLOT_BOX_208    209    /*- BOX_0xD0  -*/
#define SLOT_BOX_209    210    /*- BOX_0xD1  -*/
#define SLOT_BOX_210    211    /*- BOX_0xD2  -*/
#define SLOT_BOX_211    212    /*- BOX_0xD3  -*/
#define SLOT_BOX_212    213    /*- BOX_0xD4  -*/
#define SLOT_BOX_213    214    /*- BOX_0xD5  -*/
#define SLOT_BOX_214    215    /*- BOX_0xD6  -*/
#define SLOT_BOX_215    216    /*- BOX_0xD7  -*/
#define SLOT_BOX_216    217    /*- BOX_0xD8  -*/
#define SLOT_BOX_217    218    /*- BOX_0xD9  -*/
#define SLOT_BOX_218    219    /*- BOX_0xDA  -*/
#define SLOT_BOX_219    220    /*- BOX_0xDB  -*/
#define SLOT_BOX_220    221    /*- BOX_0xDC  -*/
#define SLOT_BOX_221    222    /*- BOX_0xDD  -*/
#define SLOT_BOX_222    223    /*- BOX_0xDE  -*/
#define SLOT_BOX_223    224    /*- BOX_0xDF  -*/
#define SLOT_BOX_224    225    /*- BOX_0xE0  -*/
#define SLOT_BOX_225    226    /*- BOX_0xE1  -*/
#define SLOT_BOX_226    227    /*- BOX_0xE2  -*/
#define SLOT_BOX_227    228    /*- BOX_0xE3  -*/
#define SLOT_BOX_228    229    /*- BOX_0xE4  -*/
#define SLOT_BOX_229    230    /*- BOX_0xE5  -*/
#define SLOT_BOX_230    231    /*- BOX_0xE6  -*/
#define SLOT_BOX_231    232    /*- BOX_0xE7  -*/
#define SLOT_BOX_232    233    /*- BOX_0xE8  -*/
#define SLOT_BOX_233    234    /*- BOX_0xE9  -*/
#define SLOT_BOX_234    235    /*- BOX_0xEA  -*/
#define SLOT_BOX_235    236    /*- BOX_0xEB  -*/
#define SLOT_BOX_236    237    /*- BOX_0xEC  -*/
#define SLOT_BOX_237    238    /*- BOX_0xED  -*/
#define SLOT_BOX_238    239    /*- BOX_0xEE  -*/
#define SLOT_BOX_239    240    /*- BOX_0xEF  -*/
#define SLOT_BOX_256    241    /*- BOX_0x100  -*/   /* Box 240 - 255 are not available. After this, only */
#define SLOT_BOX_272    242    /*- BOX_0x110  -*/   /*  every 16th box is available until 512 */
#define SLOT_BOX_288    243    /*- BOX_0x120  -*/
#define SLOT_BOX_304    244    /*- BOX_0x130  -*/
#define SLOT_BOX_320    245    /*- BOX_0x140  -*/
#define SLOT_BOX_336    246    /*- BOX_0x150  -*/
#define SLOT_BOX_352    247    /*- BOX_0x160  -*/
#define SLOT_BOX_368    248    /*- BOX_0x170  -*/
#define SLOT_BOX_384    249    /*- BOX_0x180  -*/
#define SLOT_BOX_400    250    /*- BOX_0x190  -*/
#define SLOT_BOX_416    251    /*- BOX_0x1A0  -*/
#define SLOT_BOX_432    252    /*- BOX_0x1B0  -*/
#define SLOT_BOX_448    253    /*- BOX_0x1C0  -*/
#define SLOT_BOX_464    254    /*- BOX_0x1D0  -*/
#define SLOT_BOX_480    255    /*- BOX_0x1E0  -*/
#define SLOT_BOX_496    256    /*- BOX_0x1F0  -*/
#define SLOT_BOX_512    257    /*- BOX_0x200  -*/  /* These boxes are for the huge crates */
#define SLOT_BOX_768    258    /*- BOX_0x300  -*/

#define BAD_HSS_BOX_OR_SLOT    0xffff

#define SLOT_TO_HSS_BOX(slot)  ( \
                    ((slot) <= SLOT_BOX_239) ? (slot)-1 : (\
                    ((slot) == SLOT_BOX_256) ? 256  : (\
                    ((slot) == SLOT_BOX_272) ? 272  : (\
                    ((slot) == SLOT_BOX_288) ? 288  : (\
                    ((slot) == SLOT_BOX_304) ? 304  : (\
                    ((slot) == SLOT_BOX_320) ? 320  : (\
                    ((slot) == SLOT_BOX_336) ? 336  : (\
                    ((slot) == SLOT_BOX_352) ? 352  : (\
                    ((slot) == SLOT_BOX_368) ? 368  : (\
                    ((slot) == SLOT_BOX_384) ? 384  : (\
                    ((slot) == SLOT_BOX_400) ? 400  : (\
                    ((slot) == SLOT_BOX_416) ? 416  : (\
                    ((slot) == SLOT_BOX_432) ? 432  : (\
                    ((slot) == SLOT_BOX_448) ? 448  : (\
                    ((slot) == SLOT_BOX_464) ? 464  : (\
                    ((slot) == SLOT_BOX_480) ? 480  : (\
                    ((slot) == SLOT_BOX_496) ? 496  : (\
                    ((slot) == SLOT_BOX_512) ? 512  : (\
                    ((slot) == SLOT_BOX_768) ? 768  : BAD_HSS_BOX_OR_SLOT )))))))))))))))))) )
                    
#define HSS_BOX_TO_SLOT(box)  ( \
                    ((box) <= 239) ? (box)+1 : (\
                    ((box) == 256) ? SLOT_BOX_256  : (\
                    ((box) == 272) ? SLOT_BOX_272  : (\
                    ((box) == 288) ? SLOT_BOX_288  : (\
                    ((box) == 304) ? SLOT_BOX_304  : (\
                    ((box) == 320) ? SLOT_BOX_320  : (\
                    ((box) == 336) ? SLOT_BOX_336  : (\
                    ((box) == 352) ? SLOT_BOX_352  : (\
                    ((box) == 368) ? SLOT_BOX_368  : (\
                    ((box) == 384) ? SLOT_BOX_384  : (\
                    ((box) == 400) ? SLOT_BOX_400  : (\
                    ((box) == 416) ? SLOT_BOX_416  : (\
                    ((box) == 432) ? SLOT_BOX_432  : (\
                    ((box) == 448) ? SLOT_BOX_448  : (\
                    ((box) == 464) ? SLOT_BOX_464  : (\
                    ((box) == 480) ? SLOT_BOX_480  : (\
                    ((box) == 496) ? SLOT_BOX_496  : (\
                    ((box) == 512) ? SLOT_BOX_512  : (\
                    ((box) == 768) ? SLOT_BOX_768  : BAD_HSS_BOX_OR_SLOT )))))))))))))))))) )
                    
