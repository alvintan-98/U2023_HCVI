 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : HD_Advantest_LH4_RS232.cxx                
        VERSION NO.     : 1.14
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 11/15/12 11:01:53
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.HD_Advantest_LH4_RS232.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  HD_Advantest_LH4_RS232.cxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     12/07/10    Add Advantest LH4                    ***/
/***  dvo   1.2     03/30/11    Update minimum handler sw rev        ***/
/***  dvo   1.3     04/01/11    Add GONE_TO_RETEST_FULL_EVENT to     ***/
/***                            HandlerGetHandlerStatus              ***/
/***  dvo   1.4     05/15/11    Set MaxHandlerBin to 99              ***/
/***  phb   1.5     09/19/11    Remove unused variables in Handler   ***/
/***                            RetractAllDevices and HandlerInsert  ***/
/***                            AllDevices                           ***/
/***  dvo   1.6     10/06/11    Add HandlerSetSiteMapVerifyMode to   ***/
/***                            handle lack of "CZ svc?" command;    ***/
/***                            Change traypitch to inputtraypitch;  ***/
/***                            Add HandlerGetEnabledSites and       ***/
/***                            HandlerChucksEnabled; Eliminate      ***/
/***                            gonetoVR command, no vision on LH4   ***/
/***  dvo   1.7     10/18/11    Add HandlerClearSiteMapVerifyMode to ***/
/***                            handle lack of "CZ svc?" command     ***/
/***  dvo   1.8     10/24/11    Add Door Checks for bits 26 and 29   ***/
/***  dvo   1.9     10/25/11    Reduce "CZ status?" calls in         ***/
/***                            HandlerCheckDoors and add breaks     ***/
/***  phb   1.10    11/09/11    Coverity Fixes                       ***/
/***  phb   1.11    11/17/11    Added HandlerCheckTempEnabled and    ***/
/***                            HandlerCheckLowTempEnabled to allow  ***/
/***                            cold temp settings                   ***/
/***  dvo   1.12    06/13/12    Add PackageDimensionInInches; Change ***/
/***                            min handler SW rev to 1.13; Enable   ***/
/***                            Site Map Verification Early Exit     ***/
/***  dvo   1.13    11/15/12    Change priority of HandlerStatus bits***/
/***  dvo   1.14    11/15/12    Prioritize GTR status higher than JAM***/
/***                                                                 ***/
/***********************************************************************/

#include <std_globs.hxx>
#include "zstr.hxx"
#include "HandlerDriver.hxx"
#include "HD_Advantest_LH4_RS232.hxx"

/* Standard external functions used. Should find a way to separate them out from the */
/* mixed up locations where they are now.                                            */

boolean     OnHardware();
void        HandlerQuery(const char* inquiry, char* result, size_t buflen=HANDLERSTRSIZE, bool emptyOK=TRUE);
void        HandlerSet(const char*);
int         ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst);
extern int  TITestTempValue;  


  // lists of critical (immediate SPC fail) jam codes for handlers; terminate each list with with ""
    const char* HD_Advantest_LH4_RS232::CRIT_JAM_STRS[512]  = { "JH0777","JH0778","JH0779","JH0780","JH0781","JH0782","JH0783","JH0784","JH0785",
                                                                "JH0786","JH0787","JH0788","JH0789","JH0790","JH0791","JH0792","JH0825","JH0826",
                                                                "JH0827","JH0828","JH0829","JH0830","JH0831","JH0832","JH0833","JH0834","JH0835",
                                                                "JH0836","JH0837","JH0838","JH0839","JH0840","JH0857","JH0858","JH0859","JH0860",
                                                                "JH0861","JH0862","JH0863","JH0864","JH0865","JH0866","JH0867","JH0868","JH0869",
                                                                "JH0870","JH0871","JH0872","JH0873","JH0874","JH0875","JH0876","JH0877","JH0878",
                                                                "JH0879","JH0880","JH0881","JH0882","JH0883","JH0884","JH0885","JH0886","JH0887",
                                                                "JH0888","JH0905","JH0906","JH0907","JH0908","JH0909","JH0910","JH0911","JH0912",
                                                                "JH0913","JH0914","JH0915","JH0916","JH0917","JH0918","JH0919","JH0920","JH0921",
                                                                "JH0922","JH0923","JH0924","JH0925","JH0926","JH0927","JH0928","JH0929","JH0930",
                                                                "JH0931","JH0932","JH0933","JH0934","JH0935","JH0936","JJ0977","JJ0978","JJ0979",
                                                                "JJ0980","JJ0981","JJ0982","JJ0983","JJ0984","JJ0985","JJ0986","JJ0987","JJ0988",
                                                                "JJ0989","JJ0990","JJ0991","JJ0992","JJ1025","JJ1026","JJ1027","JJ1028","JJ1029",
                                                                "JJ1030","JJ1031","JJ1032","JJ1033","JJ1034","JJ1035","JJ1036","JJ1037","JJ1038",
                                                                "JJ1039","JJ1040","JJ1057","JJ1058","JJ1059","JJ1060","JJ1061","JJ1062","JJ1063",
                                                                "JJ1064","JJ1065","JJ1066","JJ1067","JJ1068","JJ1069","JJ1070","JJ1071","JJ1072",
                                                                "JJ1073","JJ1074","JJ1075","JJ1076","JJ1077","JJ1078","JJ1079","JJ1080","JJ1081",
                                                                "JJ1082","JJ1083","JJ1084","JJ1085","JJ1086","JJ1087","JJ1088","JJ1105","JJ1106",
                                                                "JJ1107","JJ1108","JJ1109","JJ1110","JJ1111","JJ1112","JJ1113","JJ1114","JJ1115",
                                                                "JJ1116","JJ1117","JJ1118","JJ1119","JJ1120","JJ1121","JJ1122","JJ1123","JJ1124",
                                                                "JJ1125","JJ1126","JJ1127","JJ1128","JJ1129","JJ1130","JJ1131","JJ1132","JJ1133",
                                                                "JJ1134","JJ1135","JJ1136","JF0381","JF0382","JF0383","JF0384","JF0385","JF0386",
                                                                "JF0387","JF0388","JF0389","JF0390","JF0391","JF0392","JF0393","JF0394","JF0395",
                                                                "JF0396","JF0397","JF0398","JF0399","JF0400","JF0401","JF0402","JF0403","JF0404",
                                                                "JF0405","JF0406","JF0407","JF0408","JF0409","JF0410","JF0411","JF0412","JF0413",
                                                                "JF0414","JF0415","JF0416","JF0417","JF0418","JF0419","JF0420","JF0421","JF0422",
                                                                "JF0423","JF0424","JF0425","JF0426","JF0427","JF0428","JF0429","JF0430","JF0431",
                                                                "JF0432","JF0433","JF0434","JF0435","JF0436","JF0437","JF0438","JF0439","JF0440",
                                                                "JF0441","JF0442","JF0443","JF0444","JF0445","JF0446","JF0447","JF0448","JF0449",
                                                                "JF0450","JF0451","JF0452","JF0453","JF0454","JF0455","JF0456","JF0457","JF0458",
                                                                "JF0459","JF0460","JF0461","JF0462","JF0463","JF0464","JF0465","JF0466","JF0467",
                                                                "JF0468","JF0469","JF0470","JF0471","JF0472","JF0473","JF0474","JF0475","JF0476",
                                                                "JF0477","JF0478","JF0479","JF0480","JF0481","JF0482","JF0483","JF0484","JF0485",
                                                                "JF0486","JF0487","JF0488","JF0489","JF0490","JF0491","JF0492","JF0493","JF0494",
                                                                "JF0495","JF0496","JF0497","JF0498","JF0499","JF0500","JF0501","JF0502","JF0503",
                                                                "JF0504","JF0505","JF0506","JF0507","JF0508","JF0509","JF0510","JF0511","JF0512",
                                                                "JF0513","JF0514","JF0515","JF0516","JF0517","JF0518","JF0519","JF0520","JF0521",
                                                                "JF0522","JF0523","JF0524","JF0525","JF0526","JF0527","JF0528","JF0529","JF0530",
                                                                "JF0531","JF0532","JF0533","JF0534","JF0535","JF0536","JF0537","JF0538","JF0539",
                                                                "JF0540","JF0541","JF0542","JF0543","JF0544","JF0545","JF0546","JF0547","JF0548",
                                                                "JF0549","JF0550","JF0551","JF0552","JF0553","JF0554","JF0555","JF0556","JG0657",
                                                                "JG0658","JG0659","JG0660","JG0661","JG0662","JG0663","JG0664","JG0665","JG0666",
                                                                "JG0667","JG0668","JG0669","JG0670","JG0671","JG0672","JG0705","JG0706","JG0707",
                                                                "JG0708","JG0709","JG0710","JG0711","JG0712","JG0713","JG0714","JG0715","JG0716",
                                                                "JG0717","JG0718","JG0719","JG0720","JG0721","JG0722","JG0723","JG0724","JG0725",
                                                                "JG0726","JG0727","JG0728","JG0729","JG0730","JG0731","JG0732","JG0733","JG0734",
                                                                "JG0735","JG0736","JG0737","JG0738","JG0739","JG0740","JG0741","JG0742","JG0743",
                                                                "JG0744","JG0745","JG0746","JG0747","JG0748","JG0749","JG0750","JG0751","JG0752",
                                                                "JF1257","JF1258","JF1259","JF1260","JF1261","JF1262","JF1263","JF1264","JF1265",
                                                                "JF1266","JF1267","JF1268","JF1269","JF1270","JF1271","JF1272","JG1273","JG1274",
                                                                "JG1275","JG1276","JG1277","JG1278","JG1279","JG1280","JG1281","JG1282","JG1283",
                                                                "JG1284","JG1285","JG1286","JG1287","JG1288","" };



  // lists of core jam codes for handlers, must include critical core jams; terminate each list with with ""
    const char* HD_Advantest_LH4_RS232::CORE_JAM_STRS[512]  = { "EH0187","EH0188","EH0189","EH0190","EH0191","EH0192","EH0193","EH0194","EH0195",
                                                                "EH0196","EH0197","EH0198","EH0199","EH0200","EH0201","EH0202","EJ0240","EJ0241",
                                                                "EJ0242","EJ0243","EJ0244","EJ0245","EJ0246","EJ0247","EJ0248","EJ0249","EJ0250",
                                                                "EJ0251","EJ0252","EJ0253","EJ0254","EJ0255","JH0777","JH0778","JH0779","JH0780",
                                                                "JH0781","JH0782","JH0783","JH0784","JH0785","JH0786","JH0787","JH0788","JH0789",
                                                                "JH0790","JH0791","JH0792","JH0825","JH0826","JH0827","JH0828","JH0829","JH0830",
                                                                "JH0831","JH0832","JH0833","JH0834","JH0835","JH0836","JH0837","JH0838","JH0839",
                                                                "JH0840","JH0857","JH0858","JH0859","JH0860","JH0861","JH0862","JH0863","JH0864",
                                                                "JH0865","JH0866","JH0867","JH0868","JH0869","JH0870","JH0871","JH0872","JH0873",
                                                                "JH0874","JH0875","JH0876","JH0877","JH0878","JH0879","JH0880","JH0881","JH0882",
                                                                "JH0883","JH0884","JH0885","JH0886","JH0887","JH0888","JH0905","JH0906","JH0907",
                                                                "JH0908","JH0909","JH0910","JH0911","JH0912","JH0913","JH0914","JH0915","JH0916",
                                                                "JH0917","JH0918","JH0919","JH0920","JH0921","JH0922","JH0923","JH0924","JH0925",
                                                                "JH0926","JH0927","JH0928","JH0929","JH0930","JH0931","JH0932","JH0933","JH0934",
                                                                "JH0935","JH0936","JJ0977","JJ0978","JJ0979","JJ0980","JJ0981","JJ0982","JJ0983",
                                                                "JJ0984","JJ0985","JJ0986","JJ0987","JJ0988","JJ0989","JJ0990","JJ0991","JJ0992",
                                                                "JJ1025","JJ1026","JJ1027","JJ1028","JJ1029","JJ1030","JJ1031","JJ1032","JJ1033",
                                                                "JJ1034","JJ1035","JJ1036","JJ1037","JJ1038","JJ1039","JJ1040","JJ1057","JJ1058",
                                                                "JJ1059","JJ1060","JJ1061","JJ1062","JJ1063","JJ1064","JJ1065","JJ1066","JJ1067",
                                                                "JJ1068","JJ1069","JJ1070","JJ1071","JJ1072","JJ1073","JJ1074","JJ1075","JJ1076",
                                                                "JJ1077","JJ1078","JJ1079","JJ1080","JJ1081","JJ1082","JJ1083","JJ1084","JJ1085",
                                                                "JJ1086","JJ1087","JJ1088","JJ1105","JJ1106","JJ1107","JJ1108","JJ1109","JJ1110",
                                                                "JJ1111","JJ1112","JJ1113","JJ1114","JJ1115","JJ1116","JJ1117","JJ1118","JJ1119",
                                                                "JJ1120","JJ1121","JJ1122","JJ1123","JJ1124","JJ1125","JJ1126","JJ1127","JJ1128",
                                                                "JJ1129","JJ1130","JJ1131","JJ1132","JJ1133","JJ1134","JJ1135","JJ1136","" };


  // lists of output jam codes for handlers, including supercritical jams; terminate each list with with ""
    const char* HD_Advantest_LH4_RS232::OUTP_JAM_STRS[512]  = { "JF0301","JF0302","JF0303","JF0304","JF0305","JF0306","JF0307","JF0308","JF0309",
                                                                "JF0310","JF0311","JF0312","JF0313","JF0314","JF0315","JF0316","JF0317","JF0318",
                                                                "JF0319","JF0320","JF0321","JF0322","JF0323","JF0324","JF0325","JF0326","JF0327",
                                                                "JF0328","JF0329","JF0330","JF0331","JF0332","JF0333","JF0334","JF0335","JF0336",
                                                                "JF0337","JF0338","JF0339","JF0340","JF0341","JF0342","JF0343","JF0344","JF0345",
                                                                "JF0346","JF0347","JF0348","JF0349","JF0350","JF0351","JF0352","JF0353","JF0354",
                                                                "JF0355","JF0356","JF0357","JF0358","JF0359","JF0360","JF0361","JF0362","JF0363",
                                                                "JF0364","JG0561","JG0562","JG0563","JG0564","JG0565","JG0566","JG0567","JG0568",
                                                                "JG0569","JG0570","JG0571","JG0572","JG0573","JG0574","JG0575","JG0576","JG0577",
                                                                "JG0578","JG0579","JG0580","JG0581","JG0582","JG0583","JG0584","JG0585","JG0586",
                                                                "JG0587","JG0588","JG0589","JG0590","JG0591","JG0592","JG0609","JG0610","JG0611",
                                                                "JG0612","JG0613","JG0614","JG0615","JG0616","JG0617","JG0618","JG0619","JG0620",
                                                                "JG0621","JG0622","JG0623","JG0624","JG0625","JG0626","JG0627","JG0628","JG0629",
                                                                "JG0630","JG0631","JG0632","JG0633","JG0634","JG0635","JG0636","JG0637","JG0638",
                                                                "JG0639","JG0640","EF0079","EF0080","EF0081","EF0082","EF0083","EF0084","EF0085",
                                                                "EF0086","EF0087","EF0088","EF0089","EF0090","EF0091","EF0092","EF0093","EF0094",
                                                                "EG0157","EG0158","EG0159","EG0160","EG0161","EG0162","EG0163","EG0164","EG0165",
                                                                "EG0166","EG0167","EG0168","EG0169","EG0170","EG0171","EG0172","JD1163","JD1164",
                                                                "JD1165","JD1166","JD1167","JD1171","JD1172","JD1173","JD1174","JD1175","JD1179",
                                                                "JD1180","JD1181","JD1184","JD1185","JD1186","JD1193","JD1194","JD1195","JD1196",
                                                                "JD1197","JD1198","JD1201","JD1202","JD1203","JD1204","JD1205","JD1206","JD1209",
                                                                "JD1210","JD1211","JD1214","JD1215","JD1216","EC0358","EC0359","EC0360","ED0500",
                                                                "ED0501","ED0502","ED0503", "JF0381","JF0382","JF0383","JF0384","JF0385","JF0386"
                                                                ,"JF0387","JF0388","JF0389","JF0390","JF0391","JF0392","JF0393","JF0394","JF0395"
                                                                ,"JF0396","JF0397","JF0398","JF0399","JF0400","JF0401","JF0402","JF0403","JF0404"
                                                                ,"JF0405","JF0406","JF0407","JF0408","JF0409","JF0410","JF0411","JF0412","JF0413"
                                                                ,"JF0414","JF0415","JF0416","JF0417","JF0418","JF0419","JF0420","JF0421","JF0422"
                                                                ,"JF0423","JF0424","JF0425","JF0426","JF0427","JF0428","JF0429","JF0430","JF0431"
                                                                ,"JF0432","JF0433","JF0434","JF0435","JF0436","JF0437","JF0438","JF0439","JF0440"
                                                                ,"JF0441","JF0442","JF0443","JF0444","JF0445","JF0446","JF0447","JF0448","JF0449"
                                                                ,"JF0450","JF0451","JF0452","JF0453","JF0454","JF0455","JF0456","JF0457","JF0458"
                                                                ,"JF0459","JF0460","JF0461","JF0462","JF0463","JF0464","JF0465","JF0466","JF0467"
                                                                ,"JF0468","JF0469","JF0470","JF0471","JF0472","JF0473","JF0474","JF0475","JF0476"
                                                                ,"JF0477","JF0478","JF0479","JF0480","JF0481","JF0482","JF0483","JF0484","JF0485"
                                                                ,"JF0486","JF0487","JF0488","JF0489","JF0490","JF0491","JF0492","JF0493","JF0494"
                                                                ,"JF0495","JF0496","JF0497","JF0498","JF0499","JF0500","JF0501","JF0502","JF0503"
                                                                ,"JF0504","JF0505","JF0506","JF0507","JF0508","JF0509","JF0510","JF0511","JF0512"
                                                                ,"JF0513","JF0514","JF0515","JF0516","JF0517","JF0518","JF0519","JF0520","JF0521"
                                                                ,"JF0522","JF0523","JF0524","JF0525","JF0526","JF0527","JF0528","JF0529","JF0530"
                                                                ,"JF0531","JF0532","JF0533","JF0534","JF0535","JF0536","JF0537","JF0538","JF0539"
                                                                ,"JF0540","JF0541","JF0542","JF0543","JF0544","JF0545","JF0546","JF0547","JF0548"
                                                                ,"JF0549","JF0550","JF0551","JF0552","JF0553","JF0554","JF0555","JF0556","JG0657"
                                                                ,"JG0658","JG0659","JG0660","JG0661","JG0662","JG0663","JG0664","JG0665","JG0666"
                                                                ,"JG0667","JG0668","JG0669","JG0670","JG0671","JG0672","JG0705","JG0706","JG0707"
                                                                ,"JG0708","JG0709","JG0710","JG0711","JG0712","JG0713","JG0714","JG0715","JG0716"
                                                                ,"JG0717","JG0718","JG0719","JG0720","JG0721","JG0722","JG0723","JG0724","JG0725"
                                                                ,"JG0726","JG0727","JG0728","JG0729","JG0730","JG0731","JG0732","JG0733","JG0734"
                                                                ,"JG0735","JG0736","JG0737","JG0738","JG0739","JG0740","JG0741","JG0742","JG0743"
                                                                ,"JG0744","JG0745","JG0746","JG0747","JG0748","JG0749","JG0750","JG0751","JG0752"
                                                                ,"JF1257","JF1258","JF1259","JF1260","JF1261","JF1262","JF1263","JF1264","JF1265"
                                                                ,"JF1266","JF1267","JF1268","JF1269","JF1270","JF1271","JF1272","JG1273","JG1274"
                                                                ,"JG1275","JG1276","JG1277","JG1278","JG1279","JG1280","JG1281","JG1282","JG1283"
                                                                ,"JG1284","JG1285","JG1286","JG1287","JG1288","" };



HD_Advantest_LH4_RS232::HD_Advantest_LH4_RS232(TIHandlerType handlertype) : HandlerDriver(handlertype)     // Constructor
{


}


HD_Advantest_LH4_RS232::~HD_Advantest_LH4_RS232()     // Destructor
{

}


//
//  These are always in the handler-specific driver, must always override the HandlerDriver
//

const char* HD_Advantest_LH4_RS232::GetCoreJam(int idx)
{
  return CORE_JAM_STRS[idx];
}

const char* HD_Advantest_LH4_RS232::GetOutputJam(int idx)
{
  return OUTP_JAM_STRS[idx];
}

const char* HD_Advantest_LH4_RS232::GetCriticalJam(int idx)
{
  return CRIT_JAM_STRS[idx];
}

const char* HD_Advantest_LH4_RS232::HandlerGetSPCTypeString()
{
  return "AD";
}

const char* HD_Advantest_LH4_RS232::HandlerTypeString()    // Used to compare with return string from handler for TestSPC rule check
{
  return "M4841";
}

const char* HD_Advantest_LH4_RS232::HandlerGetStartString()
{
  return "AE start";
}

const char* HD_Advantest_LH4_RS232::HandlerGetStopString()
{
  return "AE stop";
}

const char* HD_Advantest_LH4_RS232::HandlerGetContactorSetPointString()
{
  return "CZ all setpoint?";
}

const char* HD_Advantest_LH4_RS232::HandlerSetContactorSetPointString()
{
  return "AE all setpoint";
}

const char* HD_Advantest_LH4_RS232::HandlerGetContactorActualTempString()
{
  return "CZ testsite masstemp?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetHighGuardbandString()
{
  return "CZ upperguardband?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetLowGuardbandString()
{
  return "CZ lowerguardband?";
}

const char* HD_Advantest_LH4_RS232::HandlerSetHighGuardbandString()
{
  return "AE upperguardband";
}

const char* HD_Advantest_LH4_RS232::HandlerSetLowGuardbandString()
{
  return "AE lowerguardband";
}

const char* HD_Advantest_LH4_RS232::HandlerGetSoakTimeString()
{
  return "CZ soaktime?";
}

const char* HD_Advantest_LH4_RS232::HandlerSetSoakTimeString()
{
  return "AE soaktime";
}

const char* HD_Advantest_LH4_RS232::HandlerGetIntocontactorString()
{
  return "CZ intocontactor?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetIntocontactorCompareString(boolean expectdisable)
{
  char* offstate = "off";
  char* onstate = "on";
  if (expectdisable) return offstate;
  else return onstate;
}

const char* HD_Advantest_LH4_RS232::HandlerSetIntocontactorString(boolean onoff)
{
  if (onoff) { return "AE intocontactor on"; }
  else       { return "AE intocontactor off"; }
}

boolean HD_Advantest_LH4_RS232::HandlerYieldBinNumFirst()     // Returns TRUE if handler yield string is BINNUM:BINCOUNT, false if reversed
{
  return TRUE;
}

const char* HD_Advantest_LH4_RS232::HandlerGetYieldString()
{
  return "CZ testerbin?";
}

const char* HD_Advantest_LH4_RS232::HandlerClearYieldString()
{
  return "AE total yield 0";
}

const char* HD_Advantest_LH4_RS232::HandlerGetSortYieldString()    
{
  return "CZ total sort?";
}

const char* HD_Advantest_LH4_RS232::HandlerClearSortYieldString()
{
  return "AE total yield 0";
}

const char* HD_Advantest_LH4_RS232::HandlerGetAutoReprobeString()
{
  return "CZ autoreprobe?";
}

const char* HD_Advantest_LH4_RS232::HandlerRetractString()
{
  return "AE retract";
}

const char* HD_Advantest_LH4_RS232::HandlerInsertString()
{
  return "AE contact";
}

const char* HD_Advantest_LH4_RS232::HandlerGetJamNumberString()
{
  return "CZ jamnumber?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetTempEnableString()
{
   return "CZ all heat?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetLowTempEnableString()
{
   return "CZ all cool?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetStatusString()
{
  return "CZ status?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetTypeString()
{
  return "CZ id?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetSiteMapString()
{
  return "CZ sitemap?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetNumSitesString()
{
  return "CZ enablesite?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetIDString()
{
  return "CZ which?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetSWVersionString()
{
  return "CZ version?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetSocketDelayString()
{
  return "CZ testdelay?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetXDimString()
{
  return "CZ x inputtraypitch?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetYDimString()
{
  return "CZ y inputtraypitch?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetPkgString()
{

return "CZ pkg?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetGTRString()
{
  return "CZ gonetoretest?";
}

const char* HD_Advantest_LH4_RS232::HandlerGetGTVRString()
{
  return "";
}

const char* HD_Advantest_LH4_RS232::HandlerGetGTSString()
{
  return "";
}

const char* HD_Advantest_LH4_RS232::HandlerSetGTREnableString()
{
  return "";
}

const char* HD_Advantest_LH4_RS232::HandlerSetGTRDisableString()
{
  return "";
}

const char* HD_Advantest_LH4_RS232::HandlerGetGTREnableString()
{
  return "";
}

const char* HD_Advantest_LH4_RS232::HandlerSetRedLightString(boolean onoff)
{
  if (onoff) { return "AE red light on"; }
  else       { return "AE red light off"; }
}

const char* HD_Advantest_LH4_RS232::HandlerGetSecurityLevelString()
{
  return "";
}

int HD_Advantest_LH4_RS232::HandlerNumberContactorTempZones()
{
  return 3;
}

int HD_Advantest_LH4_RS232::HandlerEmptyStatusCheckValue()
{
  return 4096;
}

int HD_Advantest_LH4_RS232::HandlerDoorsStatusCheckValue()
{
  return 2048;
}

int HD_Advantest_LH4_RS232::GetMaxHandlerBin()
{
  return 99;
}

int HD_Advantest_LH4_RS232::GetMaxLegalHardBin()
{
  return 99;
}

int HD_Advantest_LH4_RS232::GetHandlerRetestBin()
{
  return GetMaxLegalHardBin() + 1;   // AMRIT's notes: Bin identifier is 'RT', not an integer, we will use MaxBin+1;
}

void HD_Advantest_LH4_RS232::HandlerGetMinSWRev(int &major, int &minor)
{
  major = 1;
  minor = 13;
}

//
//  These are rare overrides. Mostly there will be nothing here, only for a few handler types. Non-TestSPC and
//  Probers, mostly
//
int HD_Advantest_LH4_RS232::GetHandlerVisionBin()
{
  return GetMaxLegalHardBin()+2;                         // Use MaxLegalHardBin+1 for RETEST and +2 for Vision
}

boolean HD_Advantest_LH4_RS232::PackageDimensionInInches()   // Return true if package dimension in inches, false is millimeters
{
  return FALSE;
}

int HD_Advantest_LH4_RS232::HandlerOperatorSecurityLevelValue()
{
  return 0;
}

//
// LH4 specific
//



/*                                                                                        */
/* These are overrides when necessary of handler communications functions.                */
/* Only needed when this handler is DIFFERENT from the standard code in HandlerDriver.cxx */
/*                                                                                        */

/*****************************************************************************
* *** HandlerRetractAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerRetractAllDevices(int numloadedsites)
{
    char inquiry[HANDLERSTRSIZE];

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerRetractString(),sizeof(inquiry)-1);
    if (!OnHardware())
    {    fprintf(stdout,  "Retract all Devices will not work in Simulator\n");
        return FALSE;
    }
    HandlerSet(HandlerSetIntocontactorString(TRUE));
    HandlerSet(inquiry);
    HandlerSet(HandlerSetIntocontactorString(FALSE));

    fprintf(stdout,  "Handler to Retract devices for MiniDiags/BoardCheck\n");
    return TRUE;
}


/*****************************************************************************
* *** HandlerInsertAllDevices ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerInsertAllDevices(int numloadedsites, boolean programloaddone)
{
    boolean HandlerInsertAllDevices_result = TRUE;
    char inquiry[HANDLERSTRSIZE];
    int retrycounter = 0;

    memset(inquiry,0x00,sizeof(inquiry));
    strncpy(inquiry, HandlerInsertString(),sizeof(inquiry)-1);
    HandlerSet(HandlerSetIntocontactorString(TRUE));
    HandlerSet(inquiry);
    HandlerSet(HandlerSetIntocontactorString(FALSE));
    while (!HandlerHasParts())
    {   
      if (retrycounter >= 5) 
      {
        HandlerSet(HandlerSetIntocontactorString(TRUE));
        HandlerSet(inquiry);
        HandlerSet(HandlerSetIntocontactorString(FALSE));
        fprintf(stdout, "Handler did not respond to insert command after %d seconds. Trying AGAIN!\n", retrycounter);
        retrycounter = 0;
      }
      fprintf(stdout,  "Waiting for a device to be inserted into the contactor.\n");
      sleep(1);
      retrycounter++;
    }

    fprintf(stdout,  "Handler to Insert device for test after MiniDiags/BoardCheck \n");
    return HandlerInsertAllDevices_result;
}


/*****************************************************************************
* *** HandlerCheckDoors ***
*
*  DESCRIPTION: Returns TRUE if all doors closed, FALSE if any key parts-access
*               door is open
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerCheckDoors()
{
    char      response[HANDLERSTRSIZE] = "";
    int replyint;
    boolean HandlerCheckDoors_result = TRUE;
    int DOORCHECK;

    HandlerQuery("CZ status?", response, HANDLERSTRSIZE, FALSE);
    replyint = atoi(response);

    for (int ii=1; ii<= 7; ii++)
    {
      switch (ii)
      {
        case 1 : DOORCHECK = 2048;      break;
        case 2 : DOORCHECK = 16777216;  break;
        case 3 : DOORCHECK = 33554432;  break;
        case 4 : DOORCHECK = 67108864;  break;
        case 5 : DOORCHECK = 134217728; break;
        case 6 : DOORCHECK = 268435456; break;
        case 7 : DOORCHECK = 536870912; break;
        default: DOORCHECK = 2048;      break;
      }
      if (((replyint / DOORCHECK) % 2) == 1)
      {
        HandlerCheckDoors_result = FALSE;
      }
    }

    return HandlerCheckDoors_result;
}

/*****************************************************************************
* *** HandlerCheckSiteMapEarlyExit ***
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerCheckSiteMapEarlyExit()
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerChucksEnabled ***
*
*  DESCRIPTION:
*****************************************************************************/
int HD_Advantest_LH4_RS232::HandlerChucksEnabled()
{
    int chucks = 0;
    char   response[HANDLERSTRSIZE] = "";
    char   inquiry[HANDLERSTRSIZE] = "";
    char*  respptr;
    strncpy(inquiry, HandlerGetNumSitesString(),sizeof(inquiry)-1);

    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      respptr = strtok(response, ",");
      while (respptr != NULL)
      {
        chucks++;
        respptr = strtok(NULL, ",");
      }
    }
    return chucks;
}

/*****************************************************************************
* *** HandlerGetHandlerStatus ***
*
*  DESCRIPTION:
*****************************************************************************/
TIOEEEventType HD_Advantest_LH4_RS232::HandlerGetHandlerStatus(char *handlerstatusstr)
{
  long replyint;
  char replystring[HANDLERSTRSIZE] = {'\0'};
  char inquiry[HANDLERSTRSIZE];
  memset(inquiry,0x00,sizeof(inquiry));
  strncpy(inquiry, HandlerGetStatusString(),sizeof(inquiry)-1);
  TIOEEEventType HandlerGetHandlerStatus_result = HANDLER_UNKNOWN_EVENT;
  replyint = HandlerReadIntValue(inquiry);
  HandlerQuery(inquiry, replystring, HANDLERSTRSIZE, FALSE);
  if(strlen(replystring)==0) 
  {
    HandlerGetHandlerStatus_result = HANDLER_HANGUP;
  }
  else
  {
    replyint = atoi(replystring);
    if (replyint == 0)                     HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 8192) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_OK_EVENT;
    if (((replyint / 32) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_SORT_OFF_EVENT;
    if (((replyint / 4) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_INPUT_EMPTY_EVENT;
    if (((replyint / 16384) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_LOADING_UNITS;
    if (((replyint / 262144) % 2) == 1)    HandlerGetHandlerStatus_result = HANDLER_AUTO_RESCREEN;
    if (((replyint / 32768) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_SORTING_UNITS;
    if (((replyint / 131072) % 2) == 1)    HandlerGetHandlerStatus_result = CONTACTOR_CLEANING;
    if (replyint  == 1)                    HandlerGetHandlerStatus_result = HANDLER_INITIALIZE;
    if (((replyint / 512) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_STOPPED_EVENT;
    if (((replyint / 2) % 2) == 1)         HandlerGetHandlerStatus_result = HANDLER_OUTPUT_FULL_EVENT;
    if (((replyint / 4096) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_EMPTY_EVENT;
    if (((replyint / 128) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_GUARDBAND_EVENT;
    if (((replyint / 1024) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_SOAK_EVENT;
    if (((replyint / 2048) % 2) == 1)      HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 16777216) % 2) == 1)  HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 33554432) % 2) == 1)  HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 67108864) % 2) == 1)  HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 134217728) % 2) == 1) HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 268435456) % 2) == 1) HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 536870912) % 2) == 1) HandlerGetHandlerStatus_result = HANDLER_DOOR_OPEN_EVENT;
    if (((replyint / 16) % 2) == 1)        HandlerGetHandlerStatus_result = HANDLER_DIAGNOSTICS_EVENT;
    if (((replyint / 256) % 2) == 1)       HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (((replyint / 65536) % 2) == 1)     HandlerGetHandlerStatus_result = HANDLER_JAM_EVENT;
    if (((replyint / 8) % 2) == 1)         HandlerGetHandlerStatus_result = GONE_TO_RETEST_FULL_EVENT;
  }
  strcpy(handlerstatusstr, replystring);
  return HandlerGetHandlerStatus_result;
}



/*****************************************************************************
* *** HandlerGetBinsForSort gets the BINs assigned to each handler SORT category
*
*  DESCRIPTION:
*****************************************************************************/
void HD_Advantest_LH4_RS232::HandlerGetBinsForSort(char sort, boolean *binarray)
{
  zstr query;
  char   response[HANDLERSTRSIZE] = ""; 
  int curr_bin;
  char* curr_bin_str;

  query << "CZ " << sort << " categorylist?";
  HandlerQuery(query, response, HANDLERSTRSIZE, FALSE);
  curr_bin_str = strtok(response, ",");
  while (curr_bin_str)
  {
    if (curr_bin_str[0] == 'R')
    {
      binarray[GetHandlerRetestBin()] = TRUE;
    }
    else
    {
      curr_bin = atoi(curr_bin_str);
      if (curr_bin >= 0)
      {
        binarray[curr_bin] = TRUE; 
      }
    }
    curr_bin_str = strtok(NULL, ",");
  }
}

/*****************************************************************************
* *** HandlerStartAutoRescreen
*
*  DESCRIPTION:
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerStartAutoRescreen(boolean *retestbinarray)
{
    char   response[HANDLERSTRSIZE] = ""; 
    HandlerQuery("CZ startautoretest?", response, HANDLERSTRSIZE, FALSE);
    if ((*response == 'a') || (*response == 'b') || (*response == 'c') || (*response == 'd') || (*response == 'e') || 
        (*response == 'f') || (*response == 'g') || (*response == 'h') || (*response == 'i'))
    {
      HandlerGetAutoRescreenBins(response, retestbinarray);
    }
    else
    {
      fprintf(stdout, "/n/n/n/nWARNING : AUTORESCREEN did not start. Handler responded with %s\n\n\n\n", response);
      return FALSE;
    }
    return TRUE;
}

/*****************************************************************************
* *** HandlerDownloadJamStatistics ***
*
*  DESCRIPTION:
*    Download Handler Jam statistics to file in TI_apps directory
*****************************************************************************/
void HD_Advantest_LH4_RS232::HandlerDownloadJamStatistics(const char* jamstatsfile, char* handlerid)
{
}


/*****************************************************************************
* *** HandlerGetEnabledSites
*
*  DESCRIPTION: set the handler enabled sites array.
*****************************************************************************/
void  HD_Advantest_LH4_RS232::HandlerGetEnabledSites(int &issitemaprfs, int &handlernumsites, char * enabledsites, int &numdisabledsites)
{
    char   response[HANDLERSTRSIZE] = ""; 
    issitemaprfs = 1;
    numdisabledsites = 0;

    HandlerQuery(HandlerGetNumSitesString(), response, HANDLERSTRSIZE, TRUE);
    strcpy(enabledsites,response);
    handlernumsites = HandlerChucksEnabled();
}


/*****************************************************************************
* *** HandlerSetSiteMapVerifyMode
*
*  DESCRIPTION: Initialize handler for site mapping.
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerSetSiteMapVerifyMode(int verifycount)
{
    char inquiry[HANDLERSTRSIZE];
    HandlerSet("@SVCE");
    sprintf(inquiry, "AE svc %d", verifycount);
    HandlerSet(inquiry);
    return TRUE;
}

/*****************************************************************************
* *** HandlerClearSiteMapVerifyMode()
*
*  DESCRIPTION: Turn off site map mode of handler
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerClearSiteMapVerifyMode()
{
    char inquiry[HANDLERSTRSIZE];
    HandlerSet("@SVCO");
    strcpy(inquiry,"AE svc 0");
    HandlerSet(inquiry);
    return TRUE;
}

/*****************************************************************************
* *** HandlerSetGTRMode
*
*  DESCRIPTION:
*    Set up gonetoretest mode of handler if it exists
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerSetGTRMode(boolean onoff)
{
  return TRUE;
}

/*****************************************************************************
* *** HandlerCheckHandlerSetups
*
*  DESCRIPTION: Checks for all handler-specific mode or setup conditions required
*               by the USP. TRUE if all are OK, FALSE if any are wrong. Must 
*               provide screen output of errors so user can fix. 

*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerCheckHandlerSetups()
{
  return TRUE;
}
/*****************************************************************************
* *** HandlerCheckTempEnabled ***
*
*  DESCRIPTION:  Checks for Heater / Cooler enabled  
*****************************************************************************/
boolean HD_Advantest_LH4_RS232::HandlerCheckTempEnabled()
{
    int         handlertemp;
    char        response[HANDLERSTRSIZE] = "";
    boolean     result = TRUE;
    char        inquiry[HANDLERSTRSIZE] = "";

    if (HandlerCheckTemp(AMBIENT_TEMP))
    {
        return TRUE;
    }
    strncpy(inquiry, HandlerGetContactorSetPointString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      handlertemp = HandlerReadIntValue(inquiry);
    }

    strncpy(inquiry, HandlerGetTempEnableString(),sizeof(inquiry)-1);
    if ((strlen(inquiry) > 0) && (handlertemp > 25 ))
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (*response == '0')
      {
         result = FALSE;
      }
      fprintf(stdout,  "HandlerCheckTempEnabled controller enabled returned %s\n", response);
    } else
    strncpy(inquiry, HandlerGetLowTempEnableString(),sizeof(inquiry)-1);
    if (strlen(inquiry) > 0)
    {
      HandlerQuery(inquiry, response, HANDLERSTRSIZE, FALSE);
      if (*response == '0')
      {
         result = FALSE;
      }
      fprintf(stdout,  "HandlerCheckLowTempEnabled controller enabled returned %s\n", response);
    }
    return result;
}


