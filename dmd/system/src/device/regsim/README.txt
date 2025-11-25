This package has been restructured as of Feb 7, 2012.
- Package is used exclusively for legacy support for DPIN96 simulation mode.
- Interface is tied into the system via the /vobs/idrivers/config/dmd_dd1096/DPinSimRegBus.[h:cpp]
- Future enhancements should be limited to bug fixes only.
- Ultimate goal is to totally eliminate this package and have DMD register simulation
  be provide thru the XDB Register definitions using the existing CpiRegSim.[h:cpp] mechanism.
**** This will happen automatically as instruments are converted to CPIn based interfaces.
