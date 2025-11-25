Application: MAX1258

Responisble Engineer: Mike Myers

Discription: 
Max1258 is a customer program for Maxim. It is currently the accptance vehicle
that must be run on every tester and every release that is targeted for Maxim.
It is being incorporated into SQA, so that issues, that will gate the acceptance
of a software release from going to Maxim can be found before the release makes 
it out of the software develop cycle

Required hardware:
Tester configured for Maxim, currently MX65 in Norwood
HP3458 DVM configured for use with the tester
MAX1258 Loadboard with 2 sockets
2 MAX1258 devices

Procedure:
1) set enVision release and lauch optool
2) mount LB onto tester and remove devices
3) load the MAX1258_c.eva
4) ansewer the user prompts (need more detail)
   --In Error Tool
       --- warning: External Interface , Max1258_Aetruum.... not found: select continue
       --- warning: printer not found : select continue
   --In Dataviewer
       --- Enter selection for Test Type: 2 Rescreen
       --- Enter Selection for Test Condition: 1 Room Temp
       --- Enter Lot Number: Any Random Number
       --- Enter Operator Name : just hit enter for NA
       --- Is Data Entry ok: check and select Y
5) Program will run Focus Cal       
5) place the devices into the sockets
6) run program
7) verify $ bin in the Bin tool

Conditions required for successful test:
The test must pass with a $ Bin, as well no misc. messages should be spawned by
the error tool, or printed out to the dataviewer.
