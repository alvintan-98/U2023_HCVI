CGEM & Technical Intervention Test README.txt

0:
Make a local copy of the /vobs/lc-comp/csg_platform/unison/CGEM_SQA

1:
In the directory "launch" are the test program directories used for GEM and TI tests.
Compile each of the directories (BinCheckerNoLoad is empty on purpose. Nothing to compile).
 Example how to compile:
  cd BinChecker/Program
  MethodCompiler -f BinChecker.una
 After it is compiled, there will be files in the BinChecker/Libraries directory
  
Need to tar each of the directories and create a .tar file of the same name.
 Example how to tar:
 In the launch directory:
  tar -cvf BinChecker.tar BinChecker
 Repeat for all below:

BinChecker.tar
BinCheckerBadLoad.tar
BinCheckerNoLoad.tar 
BinCheckerRunTimeError.tar

2:
Open a new xterm and CD into the directory "files" are the XTRF files I used to create recipes to load.
You will need to make recipes and copy the contents of these files.


In Optool->Tester->GEM->Process Program Managment.

For each PPID listed below:
Select Create.From PPM popup
traverse to:  /u/sqa/CGEM_SQA_DIR_U1709/launch/BinChecker/Program/Binchecker.una 

In the PPID field enter a name from below.

From Process Program Management panel select the PPID just created and press Edit, this opens the "Recipe Editor".
Delete the contents of the editor.

In the "files" directory open the *.txt file that corresponds with the PPID ie; open binchecker_xtrf.txt for binchecker_xtrf 

Copy the contents of the .txt file into the Recipe Editor. Press Save then Dismiss from the Editor panel.

Close the .txt file 

Repeat for all PPIDs


Name the PPIDs the following:
BinChecker_xtrf
BinCheckerBadLoad_xtrf
BinCheckerNeverLoad_xtrf
BinCheckerNoLoad_xtrf
BinCheckerRunTimeError_xtrf
STDFContextUpdate_xtrf

3:
In the same Process Program Managment popup do the following:

For each PPID listed below:
Select Create.From PPM popup

Create PPIDs for each of the test programs by traversing to each of the program directories and select the program.

Make sure that the PPID matches the program name.

Repeat for each program listed below.


BinChecker.una
BinCheckerBadLoad.una
BinCheckerRunTimeError.una.

Dismiss the popup when done.

4:
In the directory "recipeHandler" is the latest recipeHandler.
Look in the recipeHandler directory for recipHandler_config.xml.
You will need to add a Configuration for your setup.
Make necessary directories to match what you put in the configuration.
Add if necessary locallib
Add if necessary test-program
Make sure the two directories exist and are empty.
Then set the CurrentSiteConfiguration to your new Configuration.


To compile recipHandler
Need to have CURI installed on the workstation. Should be the latest version of CURI. Check where unison is pointing at /opt/ateTools/curi
cd recipeHandler
if makefile doesn't exist then ln -s /opt/ateTools/curi/unison/dev/makeTemplates/makefile.curi makefile
make clean
make LIB_TYPE=TOOL MBITS_CURI=64

Debug build:
make CFG=Debug

To compile recipHandlerOnLoadError
Need to have CURI installed on the workstation.
cd recipeHandlerOnLoadError
if makefile doesn't exist then ln -s /opt/ateTools/curi/unison/dev/makeTemplates/makefile.curi makefile
make clean
make LIB_TYPE=TOOL MBITS_CURI=64

The prep work is now done.

