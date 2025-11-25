03/22/2019 tpetrov
This Unison UDS program calibrates and verifies the HMM loadboard.
It needs to be run on an X-series tester with two DragonRF bricks.
The bricks are not really needed, just the way the program is written, 
it requires resources named Slot228_RF_1 through Slot229_RF_16.
I got this to run with U1709 on CentOS4 on the MX4 tester in NW.
U1709 was updated recently to look for R&S libraries in the lib64
directory so look for builds later than the above date.
Here is what you need to do:
1. The generators need to be sent to R&S for calibration first.
2. The tester workstation needs to have the following settings:
- The LTXC NI VISA package must be installed. I ran this with v15.0.0.
  Check /opt/ltx/LTXCnivisa.
- /etc/modprobe.d/blacklist.conf must include:
  blacklist usbtmc
3. Put the loadboard on a bench.
   Connect the 10MHz ref clock of the tester to the loadboard.
   Power the loadboard and wait for the generators to come up.
   Should have at least 2 green lights on each after they stop flashing.
   Plug the loaboard USB cable into the workstation. If you do this before
   the generators come up and extend, you may be limited to 12.75GHz and
   things won't work.
   You can bring up sgma-gui to check the generators. It will show only
   the SGS on the main list as 20GHz capable. If it shows it as 12GHz capable,
   there is a problem - power-cycle and replug the USB cable after the 
   generators finish booting.
   In the Sigma GUI Extension popup for the SGS you can see the SGU as paired to it.
   You can run the self test on the SGS and it should pass.
   Close sgma-gui before using the loadboard with Unison.
4. Plug a USB power sensor to the workstation. I used NRP33S. Make sure its
   calibration is valid.   
5. Wait 30min for things to warm up.
6. Load this program and keep the loadboard sideways on the bench.
   If the tester has no HMM installed, set the environment variable HMM_LB_CAL
   in the terminal prior to launching the tester so that the driver knows to 
   look for the HMM cal loadboard:
   setenv HMM_LB_CAL 1
7. Open TestTool and find the Test object. The cal block lets you change the
   start/stop/step frequency settings and the loadboard SN.
   We calibrate from 50MHz to 18GHz in 5MHz steps. Use a coarse step for 
   troubleshooting first.
   Enter the SN of the loadboard from the yellow sticker with the bar code.
8. Enable the datalog in OpTool.   
9. Run the cal. It can take 4h and every 30min you will have to move the power
   sensor. The rest of the M ports need to be terminated with 50Ohm (18GHz capable)
   The program does not update the BinTool status so you should check in the 
   Dataviewer if you got any -F to ensure nothing failed.
10.The program will save 8 files in the /tmp directory named HMM_<serial #>_M<1..8>.s2p.
   You need another file called HMM_<serial #>_G.s2p. It's meant to represent 
   the generator itself and its values are added by the driver to those of the 
   other files. If the generator is calibrated, this file should have 1 for S21's 
   real value and zeroes everywhere else, all for the same cal frequencies. 
   You can copy this file from the cal data on the calibration_db server.
11.Once you have the 9 files, use the HMM_Loadboard_Cal stand-alone executable 
   program to copy these files to the generator flash memory. That program has a 
   little menu where Upload is the option you need. It will ask for the loadboard 
   serial number, cal date and the directory with the files. It will create an 
   LB_INFO.txt file and copy all those files to the flash. The Download option allows 
   you to copy the files from the flash to a local directory. It's awkward because 
   it needs an LB_INFO.txt file in the current directory so that it can find its 
   size (94 bytes) and then it uses that size to read the corresponding file from the 
   flash.
12. Once you have copied the files to the flash, you can run the VerifyHMMLB block
    in TestTool. It re-measures the specified port and checks that the errors are within +/-1dB.

  