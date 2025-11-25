
	USING BinChecker to test CURI with Phemu

References:
/user/envbuilds/R15.7.X.WW20110518/common/doc/HndProb/HndProb.pdf

CPU Setup:
  1. Tester CPU: 
       Needs GPIB card
       Install latest CURI 

  2. Phemu CPU:
      Needs GPIB card
      Install PHEMU software in /usr/local/phemu if not already installed
	      1. Login as root
	      2. Set an autosqa view.
	      3. cp /vobs/auto_sqa/LTX_Credence/CuriGPIB/phemu.tgz /usr/local
	      4. tar -xvzf phemu.tgz
	      5. rm phemu.tgz

  3. Connect GPIB cable between the Tester CPU and the Phemu CPU (can piggyback onto other GPIB connections)

Program Setup:
  1. Set an autosqa view
  2. Copy these files from /vobs/auto_sqa/LTX_Credence/CuriGPIB to a local directory on the tester CPU
     BinCheckerCURI.una
     README.txt
     curi_file.txt

Procedure:
  On Tester CPU:
    1. Launch Optool and load BinCheckerCURI.una
    2. In Optool...
       a) Modify the Operator Variable "curi_equipment_file" so that it indicates 
	  the FULL path to wherever you copied curi_file.txt in Program Setup step 1 above.
	  NOTE: Be sure to hit <CR> after modifying the string and to press "Apply". 
       b) Select Setup->EIM and choose "CURI" then click OK
  On Phemu CPU:
    3. Start PHEMU on phemu-rh4.hillsboro.credence.com
       #cd /usr/local/phemu/UOD.20101127D
       #phemu -lc -o CRLF,port:10 -r ns6000_gpib.sim gpib0 
       (be patient waiting for startup)
    Testing should start after phemu and tester sync up. (may take some retries etc.) 
  On Tester CPU:
    4. Stop Testing:
       Select Setup-EIM and choose "none" and then OK
    5. Get the SW Bin numbers to be random (0 thru 15) by changing the Operator Variable
          RandomBinning = TRUE
    6. Restart Testing
      a) Select Setup-EIM and choose "CURI" and then OK (be patient waiting for startup)
         NOTE: if the phemu exists by reaching Max errors, just restart the phemu on Phemu CPU.
    7. Stop Testing:
       Hit the Reset Button.
    8. Restart Testing:
      a) Select Setup-EIM and choose "CURI" and then OK
         NOTE: if the phemu exists by reaching Max errors, just restart the phemu on Phemu CPU.
  When done:
  On Tester CPU:
    9. Hit Reset and exit Optool
  On Phemu CPU:        
    10. Hit <CTRL-C> to stop the phemu.


  NOTE 1: BinCheckerCURI.eva was created as follows:
    1. Copy BinChecker.una from $CUSTOMER_DIR/customer/test_programs/BinChecker to a local directory
    2. Launch Optool and load BinChecker.una
    3. Create Operator Variable: curi_equipment_file='<local directory>/curi_file.txt'
    4. Select Setup->EIM
       Click Insert Objects...
       a) enter "none" then click OK
       b) enter "CURI" then clock OK then click "CURI" and click Insert Methods... select "curiMethod" then click OK
    5. File->Save As: BinCheckerCURI.eva



