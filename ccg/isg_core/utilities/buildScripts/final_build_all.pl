#! /usr/bin/perl
# FileName: build_all.pl
# Author: Julio A. Rivera 
# Date:  Oct. 4th, 2007
#
#   NOTE FOR THE USER: PLEASE CHANGE DIRECTORY to /vobs/.
#     Example        Example           Example
#
# Example for a command: ( A WINDOWS BUILT)
#  :perl.exe v:\jrivera_Antler_win\isg\isg_core\utilities\buildScripts\final_build_all.pl -buildWindows 
# Example for a command: ( A LINUX BUILT)
#  :perl.exe v:\jrivera_Antler_win\isg\isg_core\utilities\buildScripts\final_build_all.pl -buildLinux 
use Cwd;
$main::dividerDir = "\/";
$main::AntlerDir = "V:/jrivera_Antler_win/";
$describeLogFile = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "describe_all.log";
$describeTempLogFile = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "describeTemp_all.log";
$main::hostType = $ENV{"OS"};
$main::commandCounter = 0;
$logFile = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all.log";
$logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0.log";
$logFileCounter= 0;
$releaseFlag = 0;
$main::debugMode = 0;
$selectedMakeCommand = "gmake";
$findCommand = "grep -i";
$copyCommand = "cp";
$visualStudio2005CommandPath = "\"C:/Program Files/Microsoft Visual Studio 8/Common7/IDE/";
$visualStudio2003CommandPath = "\"C:/Program Files/Microsoft Visual Studio .NET 2003/Common7/IDE/";
$visualStudio2002CommandPath = "\"C:\Program Files/Microsoft Visual Studio .NET/Common7/IDE/";
$visualStudio6CommandPath = "\"C:/Program Files/Microsoft Visual Studio/COMMON/MSDev98/Bin/";

#### FUNCTION AREA
# FUNCTION: printDebug
# Desc.: This function print debug statements if the debug flag is set. 
#
sub printDebug {
   my($requestedPrint);
   $requestedPrint = $_[0];
   if($main::debugMode == 1)
   {
		print "$requestedPrint";
   }
}

# FUNCTION: MyPushD
# Desc.: This function pushes the current directory of the environment inside a stack
#        and changes the directory to the requested directory if it does exists ONLY
sub MyPushD {
   my($localDirRequest);
   my($currentDir);
   open(OUTPUT, ">>$logFile") or die("$!, stopped");
   $localDirRequest = $_[0];
   $localDirRequest =~ s/(\w)\/(\w)/$1$main::dividerDir$2/g;
   $currentDir = getcwd;
   if( -e $localDirRequest)
   {
      chdir($localDirRequest);
      push(@directoryStack,$currentDir);
      $currentDir = getcwd;
	  printDebug("\n\tPUSHED DIR IS $currentDir.\n");
	  printDebug("\n\tCURRENT IS $localDirRequest.\n");
      $message = "\n\t MyPushD:$localDirRequest.\n";
      print OUTPUT "$message";
      print OUTPUT "\n";
   }
   else
   {
	  $message = "\n\t MyPushD:$localDirRequest\n\t\tRequested directory does not exist.";
	  print OUTPUT "$message";
          print OUTPUT "\n";
         print "$message\n";
	  printDebug($message);
	  printDebug("\n");
          exit(1);
   }
   close(OUTPUT);
}
# FUNCTION: MyPopD
# Desc.: This function pod the top directory of the a local stack
#        and changes the directory to this one directory.
sub MyPopD(){
      my($topDirValue);
	  open(OUTPUT, ">>$logFile") or die("$!, stopped");
      #printDebug("\n\t POP Request");
      #print OUTPUT "\n\t POP Request";
      $topDirValue=pop(@directoryStack);
      print OUTPUT "\n\t POP VALUE:$topDirValue.";
      printDebug("\n\t POP VALUE:$topDirValue.");
      $currentDir = getcwd;
      printDebug("\n\tCURRENT IS $currentDir.\n");
      if( -e $topDirValue)
      {
         chdir($topDirValue);
         $message = "\n\t MyPopD:$localDirRequest\n.";
         print OUTPUT "$message";
         print OUTPUT "\n";
      }
      $currentDir = getcwd;
      printDebug("\n\tCURRENT IS $currentDir.\n");
      printDebug("\n");
      print OUTPUT "\n";
      close(OUTPUT);
}


sub MyExecCommand {
   open(OUTPUT, ">>$logFile") or die("$!, stopped");

   %weekdayArray=(
      "0", "Sunday",
      "1", "Monday",
      "2", "Tuesday",
      "3", "Wednesday",
      "4", "Thursday",
      "5", "Friday",
      "6", "Saturday",
      );

   ($sec, $min, $hour, $monthday, $month, $year, $weekday, $yearday, $isdaylight) = gmtime(time);
   $weekdayString  = $weekdayArray{$weekday};
   print OUTPUT "\n\<\<\<\<START: $weekdayString, ";
   print OUTPUT $month+1 . "\/$monthday\/" . ($year+1900) . " at $hour\:$min\:$sec. GMT\n";

   my($requestedCommand);
   $requestedCommand = $_[0];  
   $main::commandCounter ++;
   print "\n*MyExecCommand\{$main::commandCounter\}:\n\t$requestedCommand";
   print "\n";
   printDebug("\n*MyExecCommand\{$main::commandCounter\}:$requestedCommand");
   printDebug("\n");
   print OUTPUT "\n\tMyExecCommand\{$main::commandCounter\}:\n\t\t$requestedCommand";
   print OUTPUT "\n";
   close(OUTPUT);
   system("$requestedCommand");
   open(OUTPUT, ">>$logFile") or die("$!, stopped");
   ($sec, $min, $hour, $monthday, $month, $year, $weekday, $yearday, $isdaylight) = gmtime(time);
   $weekdayString  = $weekdayArray{$weekday};
   print OUTPUT "\n\>\>\>\>END: $weekdayString, ";
   print OUTPUT $month+1 . "\/$monthday\/" . ($year+1900) . " at $hour\:$min\:$sec. GMT\n";
   close(OUTPUT);
}

package main;
{ # bracket for MAIN : better structure

      # Path isg\isg_core\utilities\buildScripts
      #use strict;
      #use warnings;
      #	system("cleartool lsstream");
      $main::vs6Build= 1;
      $main::vs2002Build= 0;
      $main::vs2003Build= 0;
      $main::vs2005Build= 0;
      $main::linuxClearMake= 0;
      $main::linuxGMake= 0;
      $main::flagsForMakeCommand = "\/rebuild release \/out c:\/temp\/Results.txt";

      print "WE";
      	if(length($ENV{"TEMP_BUILD_LOG"}) == 0)
      	{
      		print "\n*** There is no \"TEMP_BUILD_LOG\" environment variable to indicate where to";
      		print "\n*** store the temporary files to run the script. Please, create one.";
      		print "\n";
      		exit(1);
      	}
      	else
      	{
      		  $tempPath =  $ENV{"TEMP_BUILD_LOG"};
      		  printDebug("\nTEMP DIRECTORY is $tempPath.");
                  MyPushD($tempPath);
                  MyPopD();
      	}

        if(length($ENV{"MY_ANTLER_PATH"}) == 0)
        {
                print "\n*** There is no \"MY_ANTLER_PATH\" environment variable to indicate where to";
                print "\n*** store the temporary files to run the script. Please, create one.";
                print "\n";
                exit(1);
        }
        else
        {
                  $Antler_Path =  $ENV{"MY_ANTLER_PATH"};
                  printDebug("MY_ANTLER_PATH DIRECTORY is $Antler_Path.");
                  print "MY_ANTLER_PATH DIRECTORY is $Antler_Path.\n";
                  MyPushD($Antler_Path);
                  #MyPopD();
        }

        if(length($ENV{"MY_CURI_PATH"}) == 0)
        {
                print "\n*** There is no \"MY_CURI_PATH\" environment variable to indicate where to";
                print "\n*** store the temporary files to run the script. Please, create one.";
                print "\n";
                exit(1);
        }
        else
        {
                  $Curi_Path =  $ENV{"MY_CURI_PATH"};
                  printDebug("\MY_CURI_PATH DIRECTORY is $Curi_Path.");
                  print "MY_CURI_PATH DIRECTORY is $Curi_Path.\n";
                  MyPushD($Curi_Path);
                  #MyPopD();
        }

        printDebug "\nList of Selected Arguments";
      	# To evaluate the list of arguments
      	for($argv_count=0; $argv_count < $#ARGV+1;$argv_count++)
      	{
      			if ($ARGV[$argv_count] =~ /-cfg=release/i) 
      			{
      				$releaseFlag = 1;		
      				# print "\nCFG:DD";
      			}
      			elsif ("$ARGV[$argv_count]" eq "-debug") 
      			{
      				$main::debugMode = 1;		
      				# print "\nCFG:DebugMode";
      			}
      			elsif ($ARGV[$argv_count] =~ "-logfile=(.*)") 
      			{
      				$logFile = $1;
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-clearmake") 
      			{
      				$main::linuxClearMake = 1;
      				$selectedMakeCommand = "clearmake";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-gmake") 
      			{
      				$main::linuxGMake = 1;
      				$selectedMakeCommand = "clearmake";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-buildLinux") 
      			{
      				$main::buildSelection = "buildLinux";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-testBuilt") 
      			{
      				$main::buildSelection = "testBuilt";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-buildWindows") 
      			{
      				$main::buildSelection = "buildWindows";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-winvs6") 
      			{
      				$main::vs6Build= 1;
      				$selectedMakeCommand = "msdev.exe"; 
      # /MAKE ALL /REBUILD /OUT c:\temp\Results.txt";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-winvs2002") 
      			{
      				$main::vs2002Build= 1;
      				$selectedMakeCommand = "devenv.exe"; 
      #" /rebuild release /out c:\temp\Results.txt";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-winvs2003") 
      			{
      				$main::vs2003Build= 1;
      				$selectedMakeCommand = "devenv.exe"; 
      # " /rebuild release /out c:\temp\Results.txt";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-winvs2005") 
      			{
      				$main::vs2005Build= 1;
      				$selectedMakeCommand = "devenv.exe";
      			}			
      			elsif ("$ARGV[$argv_count]" eq "-help"
                               || "$ARGV[$argv_count]" eq "-HELP"
                               || "$ARGV[$argv_count]" eq "-h"
                               || "$ARGV[$argv_count]" eq "-H") 
      			{
      			    print "\nHELP OPTION.\nList of Options.";
      			    print "\n YOU NEED TO BE AT THE ROOT DIRECTORY OF THE VIEW TO RUN THE SCRIPT.";
      			    print "\n i.e.: FOR WINDOWS: You need to be at \"V:/jrivera_CURI_v1_win/.\".\n";
                            print "\n i.e.: FOR LINUX:   You need to be at \"/vobs/.\".\n";
      			    print "\n-debug: To execute print statements to debug script.";
      			    print "\n-logfile=filename: To set an alternative log file.";
      			    print "\n-clearmake: To use the clearmake command for this build.";
      			    print "\n-gmake: To use the clearmake command for this build.";
      			    print "\n-buildLinux: To make a ASL Linux built..";
      			    print "\n-buildWindows: To make a ASL Windows built..";
      			    print "\n-help: To display this information and exit without execution.";
      			    print "\n* * * * * COMMAND WAS NOT EXECUTED! * * * * *\n";
      			    exit(1);
      			}			
      			else
      			{
      				print "\n******Unknown Argument: ARG[$argv_count] = $ARGV[$argv_count].";
                                exit(1);
      				next; #// TO AVOID the next print Statement to accept the parameter
      			}
      			print "\nARG[$argv_count] = $ARGV[$argv_count].";			
      	}
      
      if( $main::hostType =~ /windows/i)
      {
         $copyCommand = "copy";
         $main::dividerDir = "\\";
         $findCommand = "findstr";
      }
      
      printDebug("\n $currentDir \nINFO:\t HOSTTYPE: $main::hostType\n\t COPY COMMAND:$copyCommand\n\t FIND COMMAND:$findCommand\n\t LOGFILE: $logFile.");
      printDebug("\n\t LOG FILE:$logFile.\n");
      open(OUTPUT, ">$logFile") or die("$!, stopped. LOG FILE WAS NOT OPENED");
      %weekdayArray=(
         "0", "Sunday",
         "1", "Monday",
         "2", "Tuesday",
         "3", "Wednesday",
         "4", "Thursday",
         "5", "Friday",
         "6", "Saturday",
         );
      
      
      ($sec, $min, $hour, $monthday, $month, $year, $weekday, $yearday, $isdaylight) = gmtime(time);
      $weekdayString  = $weekdayArray{$weekday};
      $timeStamp01 = $weekdayString . "_" . ($month+1) . "_" . $monthday . "_" . ($year+1900) . "_" . $hour . "_" . $min . "_" . $sec;
      print OUTPUT "\n********LOG FILE*********\n";
      print OUTPUT "\nLOG FILE for final_build_all.pl FILE.\n";
      print OUTPUT "\nDATE: $timeStamp01 $weekdayString, ";
      print OUTPUT $month+1 . "\/$monthday\/" . ($year+1900) . " at $hour\:$min\:$sec. GMT\n";
      if($main::buildSelection eq "buildWindows")
      {
         print OUTPUT "\n\tOS: Windows \t$ENV{$OS} \t$ENV{$OSTYPE}\n";
      }
      if($main::buildSelection eq "buildLinux")
      {
         print OUTPUT "\n\tOS: Linux \t$ENV{$OS} \t$ENV{$OSTYPE}\n";
      }
      printDebug("\n\tDayLight: $isdaylight.");
      close(OUTPUT);
      # INIT. STACK FOR THE NAMES OF DIRECTORY
      @directoryStack = ();
      
      #ENTRIES for each build
      @testBuiltWindows = ();
      %testBuiltWindows = 
      	(
      #	("0010:::build_vs2005:::test1.sln",		"c:/DATA2/Rebuild2005/Test1/"),
      	("00111:::ct_lsstream:::NONE",		"./isg/curi/drivers/"),
              ("00119:::ct_label_list:::NONE",		"./isg/curi/drivers/"),
      #   ("00105:::build_vs2002:::CURI_win.sln",		"./isg/curi/build/controller/xtos2curi/ide/"),
      	);
      	
      @aslEntryListForWindows = ();
      %aslEntryListForWindows = 
      	(
      # THIS BUILDS ALL CURI SOURCE VERSIONS
      # PLEASE READ THE FOLLOWING FORMAT COMMENT LINE
      ####
      # FORMAT: STEP#:::BUILD_COMMAND:::PROJECT_FILE:::PROJECT_NAME:::PATH_VAR,"EXTENSION_OF_PATH_TO_LOCATE_PROJ_DIR"
      ####
               ("00101:::build_vs6:::curi.dsw:::debug:::CURI_PATH",
                         "isg/curi/build/distro/win32/vs6"),
# #########################################################################################
                 ("00101:::build_vs6:::curi.dsw:::release:::CURI_PATH",                   #
                           "isg/curi/build/distro/win32/vs6"),    #
                 ("00201:::build_vs2003:::cmos_curi.vcproj:::debug:::CURI_PATH",          #
                           "isg/curi/build/distro/win32/vs2003"), #
                 ("00201:::build_vs2003:::cmos_curi.vcproj:::release:::CURI_PATH",        #
                           "isg/curi/build/distro/win32/vs2003"), #
                 ("00301:::build_vs2005:::cmos_curi.vcproj:::debug:::CURI_PATH",          #
                           "isg/curi/build/distro/win32/vs2005"), #
                 ("00301:::build_vs2005:::cmos_curi.vcproj:::release:::CURI_PATH",        #
                           "isg/curi/build/distro/win32/vs2005"), #
# # #       #THIS BUILDS HANDLER DLL FILES                                                  #
                 ("00401:::build_vs6:::handler_nt.dsp:::debug::::::ANTLER_PATH",            #
                           "isg/isg_core/ui/VATE_Handler"),        #
                 ("00501:::build_vs2003:::handler_600.vcproj:::asl_600:::ANTLER_PATH",      #
                           "isg/isg_core/ui/VATE_Handler"),        #
                ("00601:::build_vs2005:::handler.vcproj:::asl_610:::ANTLER_PATH",          #
                          "isg/isg_core/ui/VATE_Handler"),        #
#                ("00701:::ct_lsstream:::NONE:::not_used",                               #
#                         "isg/curi/drivers/"),                  #
                ("00801:::ct_label_list:::NONE:::not_used",                               #
                          "isg/curi/drivers/"),                  #
# #########################################################################################
      	);
      	
      @aslEntryListForLinux = ();
      %aslEntryListForLinux = 
      	(
      	#drivers
        ("10010:::build_linux:::diamond",	"./isg/curi/build/distro/diamond"),
      	("10181:::ct_lsstream:::NONE",		"./isg/curi/drivers/"),
        ("10185:::ct_label_list:::NONE",		"./isg/curi/drivers/"),
      );
      	
      	print "\n";
      	if($main::buildSelection =~ /buildLinux/)
      	{
      		%selectedListOfCommands = %aslEntryListForLinux;
      		print "\n***Linux Built in Process.";
      	}
      	elsif($main::buildSelection =~ /testBuilt/)
      	{
      		%selectedListOfCommands = %testBuiltWindows;
      		print "\n***DEBUG Windows Built in Process.";
      	}
      	elsif($main::buildSelection =~ /buildWindows/)
      	{
      		%selectedListOfCommands = %aslEntryListForWindows;
      		print "\n*** Windows Built in Process.";
      	}
      	else
      	{
      		print "\n\nERROR REPORT.";
      		print "\nUser needs to select either -buildLinux or -buildWindows to select built.\n";
      		exit(1);
      	}
      	
      	foreach $key ( sort keys %selectedListOfCommands)
      	{
      		printDebug("LIST:$key -> $selectedListOfCommands{$key}.\n");
      		$theOtherKey = $selectedListOfCommands{$key};
      		$theOriginalKey = $key;
                if($theOriginalKey =~ /build/i)
                {
                   $key =~ s/(\d+):::(.+):::(.+):::(.+):::(.+)/$3/g;
                   $commandType = $2;
                   $targetFile = $key;
                   $projectToBeBuilt = $4;
                   $specialPathNumber = $5;
                   if($specialPathNumber =~/ANTLER_PATH/i)
                   {
                       $thisPath   = $Antler_Path . $theOtherKey;
                       $theOtherKey = $thisPath;
                   }
                   elsif($specialPathNumber =~/CURI_PATH/i)
                   {
                      $thisPath   = $Curi_Path . $theOtherKey;
                      $theOtherKey = $thisPath;
                   }
                }
                else
                {
                   print "\nKEY $key.\n";
                   $key =~ s/(\d+):::(.+):::(.+)/$3/g;
                   print "\nKEY $key.\n";
                   $commandType = $2;
                   $targetFile = $key;
                   $projectToBeBuilt = " ";
                   $specialPathNumber = " ";
                }
                $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                $resultsFile = $logFile2;
      		printDebug("\nDEBUG LINE:FOR EACH:: $theOtherKey $theOriginalKey  $commandType.\n");
      		if($commandType =~ /build_vs/i) # ANY BUILD TYPE
      		{
                     if( $main::hostType =~ /windows/i)
                     {
                       if($commandType =~ /build_vs2003/i)
                       { # build command
                            $selectedMakeCommand  = $visualStudio2003CommandPath . "devenv.exe\"";
                            MyPushD($theOtherKey);
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;         
                            MyExecCommand("$selectedMakeCommand $targetFile /clean $projectToBeBuilt /out $resultsFile");
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;      	       
                            MyExecCommand("$selectedMakeCommand $targetFile /rebuild $projectToBeBuilt /out $resultsFile");
                            MyPopD();			
                       }
                       elsif($commandType =~ /build_vs2005/i)
                       { # build command
                            $selectedMakeCommand  = $visualStudio2005CommandPath . "devenv.exe\"";
                            MyPushD($theOtherKey);
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;         
                            MyExecCommand("$selectedMakeCommand $targetFile /clean $projectToBeBuilt /out $resultsFile");
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;      	       
                            MyExecCommand("$selectedMakeCommand $targetFile /rebuild $projectToBeBuilt /out $resultsFile");
                            MyPopD();			
                       }
                       elsif($commandType =~ /build_vs2002/i)
                       { # build command
                            $selectedMakeCommand  = $visualStudio2002CommandPath . "devenv.exe\"";
                            MyPushD($theOtherKey);
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;         
                            MyExecCommand("$selectedMakeCommand $targetFile /clean $projectToBeBuilt /out $resultsFile");
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;      	       
                            MyExecCommand("$selectedMakeCommand $targetFile /rebuild $projectToBeBuilt /out $resultsFile");
                            MyPopD();			
                       }
                       elsif($commandType =~ /build_vs6/i)
                       { # build command
                            $selectedMakeCommand  = $visualStudio6CommandPath . "msdev.exe\"";
                            MyPushD($theOtherKey);
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;         
                            MyExecCommand("$selectedMakeCommand $targetFile /MAKE /CLEAN $projectToBeBuilt /OUT $resultsFile");
                            $logFile2 = $ENV{"TEMP_BUILD_LOG"} . $main::dividerDir . "build_all_MS_STUDIO_0" . ($logFileCounter+1) . "_" . ($timeStamp01)  . ".log";
                            $resultsFile = $logFile2;
                            $logFileCounter=$logFileCounter+1;      	       
                            MyExecCommand("$selectedMakeCommand $targetFile /MAKE /REBUILD $projectToBeBuilt /OUT $resultsFile");
                            MyPopD();			
                       }
                     }
                }
      		elsif($commandType =~ /build_linux/i) # ANY BUILD TYPE
      		{
      			MyPushD($theOtherKey);
      			$selectedMakeCommand = "gmake";
      			if($main::linuxClearMake == 1)
      			{
      				$selectedMakeCommand = "clearmake";
      				$selectedMakeCommand = "clearmake";
      			}
      			MyPushD($theOtherKey);
      			MyExecCommand("$selectedMakeCommand CFG=Debug >> $logFile");
      			MyExecCommand("$selectedMakeCommand CFG=Release >> $logFile");
      			MyPopD();
      		}		
      		elsif($commandType =~ /ct_label_list/i)
      		{
                        #	("00109:::ct_label_list:::NONE",		"./isg/curi/drivers/"),		
                        # LIST ALL THE FILES FROM THE CURRENT DIRECTORY
      			MyPushD("$Curi_Path");
                        MyPushD("isg");
#     			$status = MyExecCommand("cleartool ls -vob_only -r ./isg > $describeTempLogFile"); 
                        print "\nFOUND ENTRY $localElement.\n";
                        print "\n\tcleartool $logFile";
                        print "\n\tcleartool ls -vob_only $element >> $logFile";
                        MyExecCommand("cleartool ls -vob_only -r . >> $logFile");				

                        MyPushD("$Antler_Path");
                        MyPushD("isg");
#     			$status = MyExecCommand("cleartool ls -vob_only -r ./isg > $describeTempLogFile"); 
                        print "\nFOUND ENTRY $localElement.\n";
                        print "\n\tcleartool $logFile";
                        print "\n\tcleartool ls -vob_only $element >> $logFile";
                        MyExecCommand("cleartool ls -vob_only -r . >> $logFile");				

                        MyPopD();
      		}
      		elsif($commandType =~ /ct_lsstream/i)
      		{
      		#	("00109:::ct_label_list:::NONE",		"./isg/curi/drivers/"),		
      		# LIST ALL THE FILES FROM THE CURRENT DIRECTORY
                         MyPushD("$Curi_Path");
                         MyPushD("isg");
      			MyExecCommand("cleartool lsstream -l >> $logFile");
      			MyPopD();
      		}
      		elsif($commandType =~ /popd/i)
      		{
      			MyPopD();
      		}
      		elsif($commandType =~ /pushd/i)
      		{
      			MyPushD($theOtherKey);
      		}
      	}                                         
     	print "\nResults inside the $logFile.";
      	print "\nScript was completed.\n";
}
 
