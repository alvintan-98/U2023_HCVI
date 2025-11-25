List each HUT in this directory separately in this file:

HUT's
-----
PD3DeviceSetupHUT.ut

    Purpose: Tests the DIGITAL Device Setup support for PD3x.
             These are implemented in the files /vobs/idrivers/digital/pd3x_digital/pd3x_digital_device_setup.cpp

    Owner: Catrina Nguyen
    Created: June 20, 2023

    History:
    Date:        Name               Description of change       
    ================================================
    Jun 20 2023  Catrina Nguyen     Initial release. Add DeviceSetup Pattern HUT.
    Jul 10 2023  Catrina Nguyen     Converted adaptorboard and DeviceSetup Pattern unit test to use GX1 to PD3x interconnect.
    Oct 10 2023  Catrina Nguyen     Removed TMU Connect/Disconnect task validation.
    Oct 23 2023  Gary Tellgren      Removed digital Connect/Disconnect task validation. 

    Supported Tester Model: DMDx with PD3 instrument
    Required HW: PD3x and GX1x board.
    Required Load Board Name:
        The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1x to PD3x channels.
    Associated Adapter Board: GXatSlot1  (for SQA testing,        the second in the system GX1 board wired to the first PD3x)  
    Alternative Adapter Board: GXatSlot0 (for enginering purpose, the first  in the system GX1 board wired to the first PD3x)
        Aternative Adapter Board must be selected from Operator Tool prior first run of the program.

    Simulation Supported: Yes (Needs single PD3x and GX1x instrument).

    APIs/Model interface Tested:
     - Digital DeviceSetup Levels tasks
           Vol, Voh
           Iol, Ioh
           Rlv
           Vref
     - Digital DeviceSetup PinModes and PinState tasks
           LoadMode,
           CompareMode,
     - Digital DeviceSetup Pattern tasks
           KeepAlivePattern,
           ExecutePattern,
           HaltPattern

    Instructions: Execute PD3DeviceSetupHUT.ut on tester.
                  There should be no error messages. All tests must pass.
