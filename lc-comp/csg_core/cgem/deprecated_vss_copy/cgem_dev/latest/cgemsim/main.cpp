//-----------------------------------------------------------------------------
//
//  Workfile:       main.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           26/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    An entry point to cgemsim application
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           19 Feb, 2005
//  Author:         Armen Margaryan
//  Comment:        Version 1.4
//
//  Date:           26/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "ConLogger.h"
#include "EquipCntl.h"
#include "ALCfgItem.h"
#include "RC2Sim.h"
#include <iostream>

#ifdef WIN32
	#include <direct.h>
#endif


namespace cgem
{
    //GEM configuration XML file, used by default if no
    //command line parameter is given
    const char szDefaultConfigFile[] = "gemsim.xml";

    //Info screen content
    const char  szInfoString[] = 
		"-------------------------------------------------------------------------------\n" \
        "  cgemsim - tester simulator controller application with GEM/SECS support \n" \
		"  ver 1.8\n\n" \

        "  Copyright (c) 2003-2005, Credence Systems Corporation.\n" \
        "  All rights reserved.\n" \
		"-------------------------------------------------------------------------------\n\n";

    const char szUsage[] = 
        "USAGE: cgemsim [ConfigFile]\n\n" \

        "       If config file is omitted, gemcfg.xml located in the \n" \
        "       /ecfg/gemsim/ subdirectory of current directory will be used.";

    const char  szMainCommands[] = 
        "General commands list:\n" \
        "\th - Help  Screen\n" \
        "\tq - Quit  cgemsim\n\n" \
        "\tType 'h' to get more information about available commands\n\n";

    //Help screen content
    const char szHelp[]=
   
		"-------------------------------------------------------------------------------\n"\
        "Communication and Control commands (GEM model):\n" \
        "-------------------------------------------------------------------------------\n"\
        "\tse - Enable  Link \tsr - Go Remote \tsf - Go Offline\n" \
        "\tsd - Disable Link \tsl - Go Local \tsn - Go Online\n\n" \
        
        "-------------------------------------------------------------------------------\n"\
		"Additional Commands:\n" \
        "-------------------------------------------------------------------------------\n"\
        "\tadr       - Request Date/Time\n" \
        "\tats[text] - Send Terminal Text Message\n" \
        "\tata       - Send Terminal Text Message Acknowledge\n" \
        "\tapu[PPID] - Upload Process Program to Host\n" \
        "\tapd[PPID] - Download Process Program from Host\n\n" \
        
        "-------------------------------------------------------------------------------\n"\
		"Startup settings:\n" \
        "-------------------------------------------------------------------------------\n"\
        "Communications:\t\t\tControl:\tOnline Substate:\n" \
        "\tice - Enabled\t\titn - Online\tinl - Local\n" \
        "\ticd - Disabled\t\titf - Offline\tinr - Remote\n\n" \
        
        "Offline Substate:\t\tOnline Failed:\n" \
        "\tife - Equipment Offline\tile - Equipment Offline\n" \
        "\tifa - Attempt Online\tilh - Host Offline\n" \
        "\tifh - Host Offline\n\n" \

        "-------------------------------------------------------------------------------\n"\
		"Simulator main commands:\n" \
        "-------------------------------------------------------------------------------\n"\
        "\tps - START-EXEC\tpt - STOP\n" \
        "\tpx - STOP-EXEC \tpu - PAUSE\n" \
        "\tpp - PP-SELECT \tpe - RESUME\n" \
        "\tpr - START     \tpa - ABORT\n\n" \

        "-------------------------------------------------------------------------------\n"\
		"Simulator additional commands:\n" \
        "-------------------------------------------------------------------------------\n"\
        "\ttas[alname] - Set alarm\n" \
        "\ttac[alname] - Clear alarm\n" \
        "\ttpc[ppid]   - Create process program (Host notification only)\n" \
        "\ttpe[ppid]   - Edit process program   (Host notification only)\n" \
        "\ttpx[ppid]   - Delete process program (Host notification only)\n\n";
}

void commAndControlCommands(EquipCntl& gemCntl, ConLogger& logger)
{
    //read user input
    int ch = getchar();
    
    eCGStateErr ret = cgSE_Unknown;
    bool bCommandRecognized = true;
    
	switch (ch)
	{
        case ('d'):
        case ('D'):
        {
            //disables the SECS link to host
            ret = gemCntl.disableLink();
        }
        break;
        
        case ('e'):
        case ('E'):
        {
            //enables the SECS link to host
            ret = gemCntl.enableLink();
        }
        break;

        case ('n'):
        case ('N'):
        {
            //Sets the control state to attempt online. 
            ret = gemCntl.goOnline();
        }
        break;

        case ('f'):
        case ('F'):
        {
            //Sets the control state to equipment offline. 
            ret = gemCntl.goOffline();
        }
        break;

        case ('r'):
        case ('R'):
        {
            //Sets the control state to online remote. 
            ret = gemCntl.goRemote();
        }
        break;
        
        case ('l'):
        case ('L'):
        {
            //Sets the control state to online local. 
            ret = gemCntl.goLocal();
        }
        break;
        default:
        {
            bCommandRecognized = false;
        }
        break;
    }
    
    if (ret != cgSE_OK && bCommandRecognized)
    {
        logger.add(PrgError, "R2SM", 
            CGStatesDesc::getStateErrDesc(ret));
    }

	if(!bCommandRecognized)
	{
		logger.add(PrgError, "R2SM", "Error: no comm. and control command exist");
	}
}

void outputSendStatus(ConLogger& logger, const char* pszMsgDesc, int iErrCode)
{
	switch(iErrCode) 
	{
		case MSG_SEND_OK:
			logger.add(Info, "R2SM", "%s is successfully sent", pszMsgDesc);
			break;
		case MSG_SEND_NOT_ALLOWED:
			logger.add(Warning, "R2SM", "%s sending is not allowed", pszMsgDesc);
			break;
		case MSG_SEND_SPOOLED:
			logger.add(Info, "R2SM", "%s is spooled", pszMsgDesc);
			break;
        case MSG_SEND_PENDING:
			logger.add(Info, "R2SM", "%s send is pending", pszMsgDesc);
			break;
		default:
			logger.add(PrgError, "R2SM", "%s sending error", pszMsgDesc);
	}
}

void additionalCommands(EquipCntl& gemCntl, ConLogger& logger)
{
	bool bCommandRecognized = true;

    try 
    {
        //read user input
        int ch = getchar();
        switch (ch)
	    {
            case ('d'):
            case ('D'):
            {
                ch = getchar();
                if (ch == 'r' || ch == 'R')
                {
                    std::string sHostDateTime;
					int iRet = gemCntl.requestTimeFromHost(sHostDateTime);
					outputSendStatus(logger, "Date/Time request", iRet);
                }
				else
				{
					bCommandRecognized = false;
				}
            }
            break;

            case ('t'):
            case ('T'):
            {
                ch = getchar();
                if (ch == 's' || ch == 'S')
                {
                    //send terminal text message to the host
                    char szText[MAX_TERMINAL_TEXT + 1];
                    if (fgets(szText, MAX_TERMINAL_TEXT, stdin))
                    {
                        int nLength = strlen(szText);
                        if (nLength < MAX_TERMINAL_TEXT)
                            szText[nLength - 1] = 0;
                
                        //perform the actual message send

						SECS_B ACKC10 = 0;  //0 = Accepted for display
                                //1 = Message will not be displayed
                                //2 = Terminal not available
                                //3-63 Reserved

						int iRet = gemCntl.sendTerminalTextMsg(szText, 0, ACKC10);
						outputSendStatus(logger, "Terminal text", iRet);
                    }
                }
                else if (ch == 'a' || ch == 'a')
                {
					int iRet = gemCntl.sendTerminalTextMsgAck();
                    outputSendStatus(logger, "Terminal text ack", iRet);
                }
				else
				{
					bCommandRecognized = false;
				}
            }
            break;

            case ('p'):
            case ('P'):
            {
                ch = getchar();
                if (ch == 'u' || ch == 'U')
                {
                    //upload process program to the host
                    char szPPID[MAX_PPID + 1];
                    if (fgets(szPPID, MAX_PPID, stdin))
                    {
                        int nLength = strlen(szPPID);
                        if (nLength < MAX_PPID)
                            szPPID[nLength - 1] = 0;
                
                        //perform the actual message send
                        SECS_B ACKC7;
						int iRet = gemCntl.uploadPPToHost(szPPID, ACKC7);  

						if(iRet == MSG_SEND_OK)
						{
							std::string sLogMsg;
							if (ACKC7 == 0)
							{
								format(sLogMsg, "'%s' process program has been " \
									"successfully uploaded", szPPID);
							}
							else
							{
								format(sLogMsg, "'%s' process program upload error %s",
									SECSHelper::getACKC7Desc(ACKC7), szPPID);
							}
							logger.add(Info, "R2SM", sLogMsg.c_str());
						}
						else
						{
							outputSendStatus(logger, "PP upload", iRet);
						}
                    }
                }
                else if (ch == 'd' || ch == 'D')
                {
                    //download process program from the host
                    char szPPID[MAX_PPID + 1];
                    if (fgets(szPPID, MAX_PPID, stdin))
                    {
                        int nLength = strlen(szPPID);
                        if (nLength < MAX_PPID)
                            szPPID[nLength - 1] = 0;

                        //perform the actual message send

						bool bWriteStatus = false;
						int iRet = gemCntl.downloadPPFromHost(szPPID, bWriteStatus);
                        if (iRet == MSG_SEND_OK)
						{
							std::string sLogMsg;

							if(bWriteStatus)
							{
								format(sLogMsg, "'%s' process program has been "\
									"successfully downloaded", szPPID);
							}
							else
							{
								format(sLogMsg, "'%s' process program has been " \
									"downloaded unsuccessfully", szPPID);
							}
							logger.add(Info, "R2SM", sLogMsg.c_str());
						}
						else
						{
							outputSendStatus(logger, "PP download", iRet);
						}
                    }
                }
				else
				{
					bCommandRecognized = false;
				}
            }
            break;
                
            default:
            {
				bCommandRecognized = false;						
            }
            break;
        }   
    }
    catch (CGEMErr& E) 
    {
        logger.add(Info, "R2SM", E.what());
    }

	if(!bCommandRecognized)
	{
		logger.add(PrgError, "R2SM", "Error: no additional command exist");
	}
}

void startupSettings(EquipCntl& gemCntl, ConLogger& logger)
{
	bool bCommandRecognized = true;

    try
    {

        //read user input
        int ch = getchar();

        switch (ch)
	    {
            case ('c'):
            case ('C'):
            {
                SECS_U2   val;  //startup communications: 
                                //0 - disable, 1 - enable
                
                ch = getchar();
                if (ch == 'e' || ch == 'E')
                {
                    val = 1; //enable at startup
                }
                else if (ch == 'd' || ch == 'D')
                {
                    val = 0; //disable at startup
                }
                else
                {
                    bCommandRecognized = false;
                }
                if (val == 0 || val == 1)
                {
                    gemCntl.setVarValue("GemInitCommState", &val);

					
                    logger.add(DiagL01, "R2SM", 
                        "The initial comm. state is set to '%s'",
						val == 0 ? "disabled" : "enabled");
                }
            }
            break;

            case ('t'):
            case ('T'):
            {
                SECS_U1   val;  //startup control state: 
                                //1 - offline 2 - online
                
                ch = getchar();
                if (ch == 'n' || ch == 'N')
                {
                    val = 2; //online at startup
                }
                else if (ch == 'f' || ch == 'F')
                {
                    val = 1; //offline at startup
                }
                else
                {
                    bCommandRecognized = false;
                }
                if (val == 1 || val == 2)
                {
                    gemCntl.setVarValue("GemInitControlState", &val);
                    
                    logger.add(DiagL01, "R2SM", 
                        "The initial control state is set to '%s'",
						val == 1 ? "offline" : "online");
                }
            }
            break;

            case ('n'):
            case ('N'):
            {
                SECS_U1   val;  //startup online substate: 
                                //4 - local 5 - remote
                
                ch = getchar();
                if (ch == 'l' || ch == 'L')
                {
                    val = 4; //online local at startup
                }
                else if (ch == 'r' || ch == 'R')
                {
                    val = 5; //online remote at startup
                }
                else
                {
                    bCommandRecognized = false;
                }
                if (val == 4 || val == 5)
                {
                    gemCntl.setVarValue("GemOnlineSubstate", &val);
                    
                    logger.add(DiagL01, "R2SM", 
                        "The initial online substate is set to '%s'",
						val == 4 ? "local" : "remote");
                }
            }
            break;

            case ('f'):
            case ('F'):
            {
                SECS_U1   val;  //startup offline substate: 
                                //1 - equipment offline, 2 - attempt online,  
                                //3 - host offline
                
                ch = getchar();
                if (ch == 'e' || ch == 'E')
                {
                    val = 1; //equipment offline at startup
                }
                else if (ch == 'a' || ch == 'A')
                {
                    val = 2; //attempt online at startup
                }
                else if (ch == 'h' || ch == 'H')
                {
                    val = 3; //host offline at startup
                }
                else
                {
                    bCommandRecognized = false;
                }
                if (val == 1 || val == 2 || val == 3)
                {
                    gemCntl.setVarValue("GemOfflineSubstate", &val);

					if(val == 1)
					{
						logger.add(DiagL01, "R2SM", 
							"The initial offline substate is set to 'equipment offline'");
					}
					else if (val == 2)
					{
						logger.add(DiagL01, "R2SM", 
							"The initial offline substate is set to 'attempt online'");
					}
					else
					{
						logger.add(DiagL01, "R2SM", 
							"The initial offline substate is set to 'host offline'");
					}
                }
            }
            break;

            case ('l'):
            case ('L'):
            {
                SECS_U1   val;  //startup online failed substate: 
                                //1 - equipment offline, 3 - host offline
                
                ch = getchar();
                if (ch == 'e' || ch == 'E')
                {
                    val = 1; //equipment offline if online failed at startup
                }
                else if (ch == 'h' || ch == 'H')
                {
                    val = 3; //host offline if online failed at startup
                }
                else
                {
                    bCommandRecognized = false;
                }
                if (val == 1 || val == 3)
                {
                    gemCntl.setVarValue("GemOnlineFailed", &val);

					logger.add(DiagL01, "R2SM", 
                        "The initial online failed substate is set to '%s'",
						val == 1 ? "equipment offline" : "host offline");
                }
            }
            break;

			default:
            {
				bCommandRecognized = false;
            }
            break;
        }
    }
    catch (CGEMErr& E) 
    {
        logger.add(PrgError, "R2SM", E.what());
    }

	if(!bCommandRecognized)
	{
		logger.add(PrgError, "R2SM", "Error: no startup settings command exist");
	}
}

    

void remoteCommands(EquipCntl& gemCntl, RC2Sim& rc2sim, 
                    ConLogger& logger)
{
    //read user input
    int ch = getchar();

	bool bCommandRecognized = true;
    eHCACK ret = HCACK_OTHER;

    if (gemCntl.getControlState() != cgOnlineRemote)
    {
        //local operator can perform commands if 
        //the Control State of equipment is not remote
        switch (ch)
	    {
            case ('s'):
            case ('S'):
            {
                ret = rc2sim.cmdStartExec();
            }
            break; 

            case ('x'):
            case ('X'):
            {
                ret = rc2sim.cmdStopExec();
            }
            break; 

            case ('p'):
            case ('P'):
            {
                char szPPName[MAX_PPID + 1];
                char fmtPPName[10];
                sprintf(fmtPPName, "%%%ds", MAX_PPID);
            
                //Read the Process Program ID from stdin
                if (scanf(fmtPPName, szPPName))
                {
                    ret = rc2sim.cmdPPSelect(szPPName);
                }
            }
            break; 

            case ('r'):
            case ('R'):
            {
                ret = rc2sim.cmdStart();
            }
            break; 

            case ('t'):
            case ('T'):
            {
                ret = rc2sim.cmdStop();
            }
            break; 

            case ('u'):
            case ('U'):
            {
                ret = rc2sim.cmdPause();
            }
            break;

            case ('e'):
            case ('E'):
            {
                ret = rc2sim.cmdResume();
            }
            break;

            case ('a'):
            case ('A'):
            {
                ret = rc2sim.cmdAbort();
            }
            break;

            default:
            {
				bCommandRecognized = false;
            }
            break;
        }
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
        logger.add(Warning, "R2SM", "Commands can be performed only in local state");
		
		bCommandRecognized = false;
    }
    
	if(bCommandRecognized)
	{
		logger.add(Info, "R2SM", SECSHelper::getHCACKDesc((SECS_B)ret));
	}
	else
	{
		logger.add(PrgError, "R2SM", "Error: no remote command exist");
	}
}

void simulatorCommands(EquipCntl& gemCntl, RC2Sim& rc2sim, 
                       ConLogger& logger)
{
	bool bCommandRecognized = true;

    try
    {
        //read user input
        int ch = getchar();

        switch (ch)
	    {
            case ('a'):
            case ('A'):
            {
                ch = getchar();

                char szAlarmName[MAX_ALARM_NAME + 1];
                char fmtAlarmName[10];
                sprintf(fmtAlarmName, "%%%ds", MAX_ALARM_NAME);

				if (ch == 's' || ch == 'S')
                {
					scanf(fmtAlarmName, szAlarmName);

                    const ALCfgItem* pAl = gemCntl.getALCfgItem(szAlarmName);

                    if(pAl->getAlarmStatus() == false)
                    {
                        gemCntl.setAlarm(szAlarmName);
                        logger.add(Info, "R2SM", "Alarm %s is set", szAlarmName);
                    }
                    else
                    {
                        logger.add(Info, "R2SM", "Alarm %s is already set", szAlarmName);
                    }
                }
                else if (ch == 'c' || ch == 'C')
                {
					scanf(fmtAlarmName, szAlarmName);

                    const ALCfgItem* pAl = gemCntl.getALCfgItem(szAlarmName);

                    if(pAl->getAlarmStatus() == true)
                    {
                        gemCntl.clearAlarm(szAlarmName);
                        logger.add(Info, "R2SM", "Alarm %s is cleared", szAlarmName);
                    }
                    else
                    {
                        logger.add(Info, "R2SM", "Alarm %s is already cleared", szAlarmName);
                    }
                }
				else
				{
					bCommandRecognized = false;
				}
            }
			break;

            case ('p'):
            case ('P'):
            {
                ch = getchar();
              
                char szPPName[MAX_PPID + 1];
                char fmtPPName[10];
                sprintf(fmtPPName, "%%%ds", MAX_PPID);
            
                
                if (ch == 'c' || ch == 'C')
                {
					scanf(fmtPPName, szPPName);

                    rc2sim.setPPOperationStatus(szPPName, CreatePP);
                    logger.add(Info, "R2SM", 
                        "The %s process program is created", szPPName);
                }
                else if (ch == 'e' || ch == 'E')
                {
					scanf(fmtPPName, szPPName);

                    rc2sim.setPPOperationStatus(szPPName, EditPP);
                    logger.add(Info, "R2SM", 
                        "The %s process program is edited", szPPName);
                }
                else if (ch == 'x' || ch == 'X')
                {
					scanf(fmtPPName, szPPName);

                    rc2sim.setPPOperationStatus(szPPName, DeletePP);
                    logger.add(Info, "R2SM", 
                        "The %s process program is deleted", szPPName);
                }
				else
				{
					bCommandRecognized = false;
				}
            }
			break;

			default:
            {
				bCommandRecognized = false;
            }
            break;
        }
    }
    catch (CGEMErr& E) 
    {
        logger.add(PrgError, "R2SM", E.what());
    }

	if(!bCommandRecognized)
	{
		logger.add(PrgError, "R2SM", "Error: no simulator command exist");
	}
}


int main(int argc, char* argv[])
{
    int iRet = 0;

    const char* pszConfigFile = NULL;

    if (argc == 1)
    {
        pszConfigFile = cgem::szDefaultConfigFile;
    }
    else if (argc == 2)
    {
        if (strcmp(argv[1], "/h") == 0 ||
			strcmp(argv[1], "--help") == 0 ||
			strcmp(argv[1], "/?") == 0)
        {
            std::cout << cgem::szInfoString << cgem::szUsage << std::endl;
            //printing usage screen is not an error, but we are
            //not going to continue the execution
            iRet = 1;
        }
        else 
        {
            pszConfigFile = argv[1];
        }
    }
    else
    {
        std::cerr << "Wrong number of parameters." << std::endl;
        std::cout << cgem::szInfoString << cgem::szUsage << std::endl;
        iRet = 2;
    }

    if (iRet == 0)
    {
        std::cout << cgem::szInfoString << cgem::szMainCommands<< std::endl;

        ConLogger logger;
        try
        {
            #ifdef WIN32
				//Getting the current directory
				char szCurDir[MAX_PATH + 1];
                _getcwd(szCurDir, MAX_PATH);
            #else
				//Getting the current directory
				char szCurDir[PATH_MAX + 1];
                getcwd(szCurDir, PATH_MAX);
            #endif
                
            strcat(szCurDir, "/ecfg/gemsim/");
            std::string sRTPath = szCurDir;

            //create an instance of EquipCntl(GEM engine).
            EquipCntl gemCntl;
            gemCntl.init(sRTPath, sRTPath + pszConfigFile, logger);
        
            //create an instance of RC2Sim which implements equipment
            //dependent functions and EquipCntl callback-s.
            RC2Sim rc2sim;
        
            //Establish bidirectional link between GEM engine and
            //equipment dependent class(RC2Sim), so EquipCntl instance is able to 
            //process SECS messages dependent on equipment and an instance
            //of RC2Sim is able to call GEM engine functions.
            gemCntl.regRC2Instance(&rc2sim);
            rc2sim.regEquipCntl(&gemCntl);
           
            //Run GEM engine
            gemCntl.run();

            //Perform initialization of equipment dependent class
			//Since initialization may include a SECS message sending
			//it should be done after GEM engine is started
            rc2sim.init();


            bool bQuit = false;
		    do
		    {
			    int ch = getchar();
			    switch (ch)
			    {
                    case ('h'):
				    case ('H'):
				    {
					    std::cout << cgem::szHelp << std::endl;
				    }
				    break;

				    case ('q'):
				    case ('Q'):
				    {
					    bQuit = true;
				    }
				    break;

                    case ('s'):
                    case ('S'):
                    {
                        commAndControlCommands(gemCntl, logger);
                    }
                    break;

                    case ('a'):
                    case ('A'):
                    {
                        additionalCommands(gemCntl, logger);
                    }
                    break;

                    case ('i'):
                    case ('I'):
                    {
                        startupSettings(gemCntl, logger);
                    }
                    break;

                    case ('p'):
                    case ('P'):
                    {
                        remoteCommands(gemCntl, rc2sim, logger);
                    }
                    break;

                    case ('t'):
                    case ('T'):
                    {
                        simulatorCommands(gemCntl, rc2sim, logger);
                    }
                    break;

					default:
					break;
                }
               
                fflush(stdin);
            }while (!bQuit);

            gemCntl.done();
        }
        catch(CGEMErr& Err)
        {
            logger.add(PrgError, "R2SM", Err.what());
        }
    }
        
    return iRet;
}


