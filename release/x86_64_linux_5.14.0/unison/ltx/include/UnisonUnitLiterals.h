#pragma once

// Disable warnings from non-standard use of user defined literals
#pragma GCC system_header

// Push then undef any macros that may conflict with the operators below
#pragma push_macro("EA")
#pragma push_macro("_EA")
#pragma push_macro("PA")
#pragma push_macro("_PA")
#pragma push_macro("TA")
#pragma push_macro("_TA")
#pragma push_macro("GA")
#pragma push_macro("_GA")
#pragma push_macro("MA")
#pragma push_macro("_MA")
#pragma push_macro("KA")
#pragma push_macro("_KA")
#pragma push_macro("kA")
#pragma push_macro("_kA")
#pragma push_macro("A")
#pragma push_macro("_A")
#pragma push_macro("mA")
#pragma push_macro("_mA")
#pragma push_macro("uA")
#pragma push_macro("_uA")
#pragma push_macro("nA")
#pragma push_macro("_nA")
#pragma push_macro("pA")
#pragma push_macro("_pA")
#pragma push_macro("fA")
#pragma push_macro("_fA")
#pragma push_macro("aA")
#pragma push_macro("_aA")
#pragma push_macro("EV")
#pragma push_macro("_EV")
#pragma push_macro("PV")
#pragma push_macro("_PV")
#pragma push_macro("TV")
#pragma push_macro("_TV")
#pragma push_macro("GV")
#pragma push_macro("_GV")
#pragma push_macro("MV")
#pragma push_macro("_MV")
#pragma push_macro("KV")
#pragma push_macro("_KV")
#pragma push_macro("kV")
#pragma push_macro("_kV")
#pragma push_macro("V")
#pragma push_macro("_V")
#pragma push_macro("mV")
#pragma push_macro("_mV")
#pragma push_macro("uV")
#pragma push_macro("_uV")
#pragma push_macro("nV")
#pragma push_macro("_nV")
#pragma push_macro("pV")
#pragma push_macro("_pV")
#pragma push_macro("fV")
#pragma push_macro("_fV")
#pragma push_macro("aV")
#pragma push_macro("_aV")
#pragma push_macro("EW")
#pragma push_macro("_EW")
#pragma push_macro("PW")
#pragma push_macro("_PW")
#pragma push_macro("TW")
#pragma push_macro("_TW")
#pragma push_macro("GW")
#pragma push_macro("_GW")
#pragma push_macro("MW")
#pragma push_macro("_MW")
#pragma push_macro("KW")
#pragma push_macro("_KW")
#pragma push_macro("kW")
#pragma push_macro("_kW")
#pragma push_macro("W")
#pragma push_macro("_W")
#pragma push_macro("mW")
#pragma push_macro("_mW")
#pragma push_macro("uW")
#pragma push_macro("_uW")
#pragma push_macro("nW")
#pragma push_macro("_nW")
#pragma push_macro("pW")
#pragma push_macro("_pW")
#pragma push_macro("fW")
#pragma push_macro("_fW")
#pragma push_macro("aW")
#pragma push_macro("_aW")
#pragma push_macro("Esec")
#pragma push_macro("_Esec")
#pragma push_macro("Psec")
#pragma push_macro("_Psec")
#pragma push_macro("Tsec")
#pragma push_macro("_Tsec")
#pragma push_macro("Gsec")
#pragma push_macro("_Gsec")
#pragma push_macro("Msec")
#pragma push_macro("_Msec")
#pragma push_macro("Ksec")
#pragma push_macro("_Ksec")
#pragma push_macro("ksec")
#pragma push_macro("_ksec")
#pragma push_macro("sec")
#pragma push_macro("_sec")
#pragma push_macro("msec")
#pragma push_macro("_msec")
#pragma push_macro("usec")
#pragma push_macro("_usec")
#pragma push_macro("nsec")
#pragma push_macro("_nsec")
#pragma push_macro("psec")
#pragma push_macro("_psec")
#pragma push_macro("fsec")
#pragma push_macro("_fsec")
#pragma push_macro("asec")
#pragma push_macro("_asec")
#pragma push_macro("Es")
#pragma push_macro("_Es")
#pragma push_macro("Ps")
#pragma push_macro("_Ps")
#pragma push_macro("Ts")
#pragma push_macro("_Ts")
#pragma push_macro("Gs")
#pragma push_macro("_Gs")
#pragma push_macro("Ms")
#pragma push_macro("_Ms")
#pragma push_macro("Ks")
#pragma push_macro("_Ks")
#pragma push_macro("ks")
#pragma push_macro("_ks")
#pragma push_macro("s")
#pragma push_macro("_s")
#pragma push_macro("ms")
#pragma push_macro("_ms")
#pragma push_macro("us")
#pragma push_macro("_us")
#pragma push_macro("ns")
#pragma push_macro("_ns")
#pragma push_macro("ps")
#pragma push_macro("_ps")
#pragma push_macro("fs")
#pragma push_macro("_fs")
#pragma push_macro("as")
#pragma push_macro("_as")
#pragma push_macro("EHz")
#pragma push_macro("_EHz")
#pragma push_macro("PHz")
#pragma push_macro("_PHz")
#pragma push_macro("THz")
#pragma push_macro("_THz")
#pragma push_macro("GHz")
#pragma push_macro("_GHz")
#pragma push_macro("MHz")
#pragma push_macro("_MHz")
#pragma push_macro("KHz")
#pragma push_macro("_KHz")
#pragma push_macro("kHz")
#pragma push_macro("_kHz")
#pragma push_macro("Hz")
#pragma push_macro("_Hz")
#pragma push_macro("mHz")
#pragma push_macro("_mHz")
#pragma push_macro("uHz")
#pragma push_macro("_uHz")
#pragma push_macro("nHz")
#pragma push_macro("_nHz")
#pragma push_macro("pHz")
#pragma push_macro("_pHz")
#pragma push_macro("fHz")
#pragma push_macro("_fHz")
#pragma push_macro("aHz")
#pragma push_macro("_aHz")
#pragma push_macro("EOhm")
#pragma push_macro("_EOhm")
#pragma push_macro("POhm")
#pragma push_macro("_POhm")
#pragma push_macro("TOhm")
#pragma push_macro("_TOhm")
#pragma push_macro("GOhm")
#pragma push_macro("_GOhm")
#pragma push_macro("MOhm")
#pragma push_macro("_MOhm")
#pragma push_macro("KOhm")
#pragma push_macro("_KOhm")
#pragma push_macro("kOhm")
#pragma push_macro("_kOhm")
#pragma push_macro("Ohm")
#pragma push_macro("_Ohm")
#pragma push_macro("mOhm")
#pragma push_macro("_mOhm")
#pragma push_macro("uOhm")
#pragma push_macro("_uOhm")
#pragma push_macro("nOhm")
#pragma push_macro("_nOhm")
#pragma push_macro("pOhm")
#pragma push_macro("_pOhm")
#pragma push_macro("fOhm")
#pragma push_macro("_fOhm")
#pragma push_macro("aOhm")
#pragma push_macro("_aOhm")
#pragma push_macro("EF")
#pragma push_macro("_EF")
#pragma push_macro("PF")
#pragma push_macro("_PF")
#pragma push_macro("TF")
#pragma push_macro("_TF")
#pragma push_macro("GF")
#pragma push_macro("_GF")
#pragma push_macro("MF")
#pragma push_macro("_MF")
#pragma push_macro("KF")
#pragma push_macro("_KF")
#pragma push_macro("kF")
#pragma push_macro("_kF")
#pragma push_macro("F")
#pragma push_macro("_F")
#pragma push_macro("mF")
#pragma push_macro("_mF")
#pragma push_macro("uF")
#pragma push_macro("_uF")
#pragma push_macro("nF")
#pragma push_macro("_nF")
#pragma push_macro("pF")
#pragma push_macro("_pF")
#pragma push_macro("fF")
#pragma push_macro("_fF")
#pragma push_macro("aF")
#pragma push_macro("_aF")
#pragma push_macro("EH")
#pragma push_macro("_EH")
#pragma push_macro("PH")
#pragma push_macro("_PH")
#pragma push_macro("TH")
#pragma push_macro("_TH")
#pragma push_macro("GH")
#pragma push_macro("_GH")
#pragma push_macro("MH")
#pragma push_macro("_MH")
#pragma push_macro("KH")
#pragma push_macro("_KH")
#pragma push_macro("kH")
#pragma push_macro("_kH")
#pragma push_macro("H")
#pragma push_macro("_H")
#pragma push_macro("mH")
#pragma push_macro("_mH")
#pragma push_macro("uH")
#pragma push_macro("_uH")
#pragma push_macro("nH")
#pragma push_macro("_nH")
#pragma push_macro("pH")
#pragma push_macro("_pH")
#pragma push_macro("fH")
#pragma push_macro("_fH")
#pragma push_macro("aH")
#pragma push_macro("_aH")
#pragma push_macro("Edeg")
#pragma push_macro("_Edeg")
#pragma push_macro("Pdeg")
#pragma push_macro("_Pdeg")
#pragma push_macro("Tdeg")
#pragma push_macro("_Tdeg")
#pragma push_macro("Gdeg")
#pragma push_macro("_Gdeg")
#pragma push_macro("Mdeg")
#pragma push_macro("_Mdeg")
#pragma push_macro("Kdeg")
#pragma push_macro("_Kdeg")
#pragma push_macro("kdeg")
#pragma push_macro("_kdeg")
#pragma push_macro("deg")
#pragma push_macro("_deg")
#pragma push_macro("mdeg")
#pragma push_macro("_mdeg")
#pragma push_macro("udeg")
#pragma push_macro("_udeg")
#pragma push_macro("ndeg")
#pragma push_macro("_ndeg")
#pragma push_macro("pdeg")
#pragma push_macro("_pdeg")
#pragma push_macro("fdeg")
#pragma push_macro("_fdeg")
#pragma push_macro("adeg")
#pragma push_macro("_adeg")
#pragma push_macro("Erad")
#pragma push_macro("_Erad")
#pragma push_macro("Prad")
#pragma push_macro("_Prad")
#pragma push_macro("Trad")
#pragma push_macro("_Trad")
#pragma push_macro("Grad")
#pragma push_macro("_Grad")
#pragma push_macro("Mrad")
#pragma push_macro("_Mrad")
#pragma push_macro("Krad")
#pragma push_macro("_Krad")
#pragma push_macro("krad")
#pragma push_macro("_krad")
#pragma push_macro("rad")
#pragma push_macro("_rad")
#pragma push_macro("mrad")
#pragma push_macro("_mrad")
#pragma push_macro("urad")
#pragma push_macro("_urad")
#pragma push_macro("nrad")
#pragma push_macro("_nrad")
#pragma push_macro("prad")
#pragma push_macro("_prad")
#pragma push_macro("frad")
#pragma push_macro("_frad")
#pragma push_macro("arad")
#pragma push_macro("_arad")
#pragma push_macro("dBm")
#pragma push_macro("_dBm")
#pragma push_macro("dB")
#pragma push_macro("_dB")
#pragma push_macro("ppm")
#pragma push_macro("_ppm")
#pragma push_macro("rpm")
#pragma push_macro("_rpm")
#pragma push_macro("UI")
#pragma push_macro("_UI")
#undef EA
#undef _EA
#undef PA
#undef _PA
#undef TA
#undef _TA
#undef GA
#undef _GA
#undef MA
#undef _MA
#undef KA
#undef _KA
#undef kA
#undef _kA
#undef A
#undef _A
#undef mA
#undef _mA
#undef uA
#undef _uA
#undef nA
#undef _nA
#undef pA
#undef _pA
#undef fA
#undef _fA
#undef aA
#undef _aA
#undef EV
#undef _EV
#undef PV
#undef _PV
#undef TV
#undef _TV
#undef GV
#undef _GV
#undef MV
#undef _MV
#undef KV
#undef _KV
#undef kV
#undef _kV
#undef V
#undef _V
#undef mV
#undef _mV
#undef uV
#undef _uV
#undef nV
#undef _nV
#undef pV
#undef _pV
#undef fV
#undef _fV
#undef aV
#undef _aV
#undef EW
#undef _EW
#undef PW
#undef _PW
#undef TW
#undef _TW
#undef GW
#undef _GW
#undef MW
#undef _MW
#undef KW
#undef _KW
#undef kW
#undef _kW
#undef W
#undef _W
#undef mW
#undef _mW
#undef uW
#undef _uW
#undef nW
#undef _nW
#undef pW
#undef _pW
#undef fW
#undef _fW
#undef aW
#undef _aW
#undef Esec
#undef _Esec
#undef Psec
#undef _Psec
#undef Tsec
#undef _Tsec
#undef Gsec
#undef _Gsec
#undef Msec
#undef _Msec
#undef Ksec
#undef _Ksec
#undef ksec
#undef _ksec
#undef sec
#undef _sec
#undef msec
#undef _msec
#undef usec
#undef _usec
#undef nsec
#undef _nsec
#undef psec
#undef _psec
#undef fsec
#undef _fsec
#undef asec
#undef _asec
#undef Es
#undef _Es
#undef Ps
#undef _Ps
#undef Ts
#undef _Ts
#undef Gs
#undef _Gs
#undef Ms
#undef _Ms
#undef Ks
#undef _Ks
#undef ks
#undef _ks
#undef s
#undef _s
#undef ms
#undef _ms
#undef us
#undef _us
#undef ns
#undef _ns
#undef ps
#undef _ps
#undef fs
#undef _fs
#undef as
#undef _as
#undef EHz
#undef _EHz
#undef PHz
#undef _PHz
#undef THz
#undef _THz
#undef GHz
#undef _GHz
#undef MHz
#undef _MHz
#undef KHz
#undef _KHz
#undef kHz
#undef _kHz
#undef Hz
#undef _Hz
#undef mHz
#undef _mHz
#undef uHz
#undef _uHz
#undef nHz
#undef _nHz
#undef pHz
#undef _pHz
#undef fHz
#undef _fHz
#undef aHz
#undef _aHz
#undef EOhm
#undef _EOhm
#undef POhm
#undef _POhm
#undef TOhm
#undef _TOhm
#undef GOhm
#undef _GOhm
#undef MOhm
#undef _MOhm
#undef KOhm
#undef _KOhm
#undef kOhm
#undef _kOhm
#undef Ohm
#undef _Ohm
#undef mOhm
#undef _mOhm
#undef uOhm
#undef _uOhm
#undef nOhm
#undef _nOhm
#undef pOhm
#undef _pOhm
#undef fOhm
#undef _fOhm
#undef aOhm
#undef _aOhm
#undef EF
#undef _EF
#undef PF
#undef _PF
#undef TF
#undef _TF
#undef GF
#undef _GF
#undef MF
#undef _MF
#undef KF
#undef _KF
#undef kF
#undef _kF
#undef F
#undef _F
#undef mF
#undef _mF
#undef uF
#undef _uF
#undef nF
#undef _nF
#undef pF
#undef _pF
#undef fF
#undef _fF
#undef aF
#undef _aF
#undef EH
#undef _EH
#undef PH
#undef _PH
#undef TH
#undef _TH
#undef GH
#undef _GH
#undef MH
#undef _MH
#undef KH
#undef _KH
#undef kH
#undef _kH
#undef H
#undef _H
#undef mH
#undef _mH
#undef uH
#undef _uH
#undef nH
#undef _nH
#undef pH
#undef _pH
#undef fH
#undef _fH
#undef aH
#undef _aH
#undef Edeg
#undef _Edeg
#undef Pdeg
#undef _Pdeg
#undef Tdeg
#undef _Tdeg
#undef Gdeg
#undef _Gdeg
#undef Mdeg
#undef _Mdeg
#undef Kdeg
#undef _Kdeg
#undef kdeg
#undef _kdeg
#undef deg
#undef _deg
#undef mdeg
#undef _mdeg
#undef udeg
#undef _udeg
#undef ndeg
#undef _ndeg
#undef pdeg
#undef _pdeg
#undef fdeg
#undef _fdeg
#undef adeg
#undef _adeg
#undef Erad
#undef _Erad
#undef Prad
#undef _Prad
#undef Trad
#undef _Trad
#undef Grad
#undef _Grad
#undef Mrad
#undef _Mrad
#undef Krad
#undef _Krad
#undef krad
#undef _krad
#undef rad
#undef _rad
#undef mrad
#undef _mrad
#undef urad
#undef _urad
#undef nrad
#undef _nrad
#undef prad
#undef _prad
#undef frad
#undef _frad
#undef arad
#undef _arad
#undef dBm
#undef _dBm
#undef dB
#undef _dB
#undef ppm
#undef _ppm
#undef rpm
#undef _rpm
#undef UI
#undef _UI


// Enabled for clangd LSP server - these are not valid user literal operators for typical C++ usage
#ifdef __clang__
namespace UTL { inline namespace UnitLiterals {
    // Amps
    constexpr inline auto operator""  EA (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  EA (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  PA (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  PA (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  TA (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  TA (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  GA (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  GA (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  MA (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  MA (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  KA (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  KA (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kA (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kA (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   A (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   A (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mA (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mA (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  uA (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  uA (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nA (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nA (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pA (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pA (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fA (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fA (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  aA (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  aA (unsigned long long val) { return val * 1.0e-18; }

    // Volts
    constexpr inline auto operator""  EV (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  EV (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  PV (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  PV (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  TV (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  TV (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  GV (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  GV (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  MV (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  MV (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  KV (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  KV (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kV (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kV (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   V (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   V (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mV (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mV (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  uV (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  uV (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nV (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nV (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pV (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pV (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fV (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fV (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  aV (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  aV (unsigned long long val) { return val * 1.0e-18; }

    // Watts
    constexpr inline auto operator""  EW (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  EW (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  PW (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  PW (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  TW (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  TW (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  GW (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  GW (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  MW (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  MW (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  KW (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  KW (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kW (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kW (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   W (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   W (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mW (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mW (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  uW (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  uW (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nW (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nW (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pW (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pW (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fW (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fW (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  aW (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  aW (unsigned long long val) { return val * 1.0e-18; }

    // Seconds
    constexpr inline auto operator""  Esec (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  Esec (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  Psec (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  Psec (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  Tsec (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  Tsec (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  Gsec (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  Gsec (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  Msec (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  Msec (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  Ksec (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  Ksec (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  ksec (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  ksec (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   sec (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   sec (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  msec (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  msec (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  usec (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  usec (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nsec (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nsec (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  psec (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  psec (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fsec (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fsec (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  asec (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  asec (unsigned long long val) { return val * 1.0e-18; }
    constexpr inline auto operator""  Es (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  Es (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  Ps (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  Ps (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  Ts (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  Ts (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  Gs (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  Gs (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  Ms (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  Ms (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  Ks (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  Ks (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  ks (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  ks (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   s (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   s (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  ms (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  ms (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  us (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  us (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  ns (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  ns (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  ps (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  ps (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fs (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fs (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  as (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  as (unsigned long long val) { return val * 1.0e-18; }

    // Hertz
    constexpr inline auto operator""  EHz (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  EHz (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  PHz (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  PHz (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  THz (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  THz (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  GHz (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  GHz (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  MHz (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  MHz (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  KHz (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  KHz (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kHz (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kHz (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   Hz (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   Hz (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mHz (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mHz (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  uHz (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  uHz (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nHz (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nHz (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pHz (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pHz (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fHz (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fHz (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  aHz (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  aHz (unsigned long long val) { return val * 1.0e-18; }

    // Ohms
    constexpr inline auto operator""  EOhm (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  EOhm (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  POhm (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  POhm (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  TOhm (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  TOhm (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  GOhm (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  GOhm (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  MOhm (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  MOhm (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  KOhm (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  KOhm (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kOhm (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kOhm (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   Ohm (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   Ohm (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mOhm (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mOhm (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  uOhm (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  uOhm (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nOhm (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nOhm (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pOhm (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pOhm (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fOhm (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fOhm (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  aOhm (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  aOhm (unsigned long long val) { return val * 1.0e-18; }

    // Farads
    constexpr inline auto operator""  EF (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  EF (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  PF (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  PF (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  TF (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  TF (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  GF (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  GF (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  MF (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  MF (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  KF (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  KF (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kF (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kF (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   F (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   F (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mF (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mF (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  uF (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  uF (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nF (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nF (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pF (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pF (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fF (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fF (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  aF (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  aF (unsigned long long val) { return val * 1.0e-18; }

    // Henries
    constexpr inline auto operator""  EH (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  EH (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  PH (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  PH (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  TH (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  TH (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  GH (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  GH (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  MH (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  MH (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  KH (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  KH (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kH (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kH (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   H (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   H (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mH (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mH (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  uH (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  uH (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nH (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nH (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pH (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pH (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fH (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fH (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  aH (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  aH (unsigned long long val) { return val * 1.0e-18; }

    // Degrees
    constexpr inline auto operator""  Edeg (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  Edeg (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  Pdeg (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  Pdeg (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  Tdeg (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  Tdeg (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  Gdeg (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  Gdeg (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  Mdeg (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  Mdeg (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  Kdeg (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  Kdeg (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  kdeg (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  kdeg (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   deg (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   deg (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mdeg (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mdeg (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  udeg (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  udeg (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  ndeg (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  ndeg (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  pdeg (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  pdeg (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  fdeg (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  fdeg (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  adeg (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  adeg (unsigned long long val) { return val * 1.0e-18; }

    // Radians
    constexpr inline auto operator""  Erad (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator""  Erad (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator""  Prad (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator""  Prad (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator""  Trad (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator""  Trad (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator""  Grad (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator""  Grad (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator""  Mrad (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator""  Mrad (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator""  Krad (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  Krad (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  krad (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator""  krad (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""   rad (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""   rad (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator""  mrad (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator""  mrad (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator""  urad (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator""  urad (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator""  nrad (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator""  nrad (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator""  prad (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator""  prad (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator""  frad (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator""  frad (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator""  arad (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator""  arad (unsigned long long val) { return val * 1.0e-18; }

    // Decibels
    constexpr inline auto operator""   dBm (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""   dBm (unsigned long long val) { return val * 1e+0; }
    constexpr inline auto operator""   dB (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""   dB (unsigned long long val) { return val * 1e+0; }

    // Misc
    constexpr inline auto operator""   ppm (long double val)        { return val * 1e+6; }
    constexpr inline auto operator""   ppm (unsigned long long val) { return val * 1e+6; }
    constexpr inline auto operator""   rpm (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""   rpm (unsigned long long val) { return val * 1e+0; }
    constexpr inline auto operator""   UI (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""   UI (unsigned long long val) { return val * 1e+0; }
}}
#endif

// User literals that are valid for typical C++ usage:
namespace UTL { inline namespace UnitLiterals {
    // Amps
    constexpr inline auto operator"" _EA (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _EA (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _PA (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _PA (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _TA (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _TA (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _GA (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _GA (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _MA (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _MA (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _KA (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _KA (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kA (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kA (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _A (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _A (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mA (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mA (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _uA (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _uA (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nA (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nA (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pA (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pA (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fA (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fA (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _aA (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _aA (unsigned long long val) { return val * 1.0e-18; }

    // Volts
    constexpr inline auto operator"" _EV (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _EV (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _PV (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _PV (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _TV (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _TV (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _GV (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _GV (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _MV (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _MV (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _KV (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _KV (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kV (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kV (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _V (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _V (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mV (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mV (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _uV (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _uV (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nV (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nV (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pV (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pV (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fV (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fV (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _aV (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _aV (unsigned long long val) { return val * 1.0e-18; }

    // Watts
    constexpr inline auto operator"" _EW (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _EW (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _PW (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _PW (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _TW (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _TW (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _GW (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _GW (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _MW (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _MW (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _KW (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _KW (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kW (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kW (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _W (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _W (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mW (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mW (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _uW (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _uW (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nW (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nW (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pW (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pW (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fW (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fW (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _aW (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _aW (unsigned long long val) { return val * 1.0e-18; }

    // Seconds
    constexpr inline auto operator"" _Esec (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _Esec (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _Psec (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _Psec (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _Tsec (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _Tsec (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _Gsec (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _Gsec (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _Msec (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _Msec (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _Ksec (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _Ksec (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _ksec (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _ksec (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _sec (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _sec (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _msec (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _msec (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _usec (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _usec (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nsec (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nsec (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _psec (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _psec (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fsec (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fsec (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _asec (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _asec (unsigned long long val) { return val * 1.0e-18; }
    constexpr inline auto operator"" _Es (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _Es (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _Ps (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _Ps (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _Ts (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _Ts (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _Gs (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _Gs (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _Ms (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _Ms (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _Ks (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _Ks (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _ks (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _ks (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _s (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _s (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _ms (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _ms (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _us (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _us (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _ns (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _ns (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _ps (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _ps (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fs (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fs (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _as (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _as (unsigned long long val) { return val * 1.0e-18; }

    // Hertz
    constexpr inline auto operator"" _EHz (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _EHz (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _PHz (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _PHz (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _THz (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _THz (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _GHz (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _GHz (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _MHz (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _MHz (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _KHz (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _KHz (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kHz (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kHz (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _Hz (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _Hz (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mHz (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mHz (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _uHz (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _uHz (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nHz (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nHz (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pHz (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pHz (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fHz (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fHz (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _aHz (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _aHz (unsigned long long val) { return val * 1.0e-18; }

    // Ohms
    constexpr inline auto operator"" _EOhm (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _EOhm (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _POhm (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _POhm (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _TOhm (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _TOhm (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _GOhm (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _GOhm (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _MOhm (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _MOhm (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _KOhm (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _KOhm (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kOhm (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kOhm (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _Ohm (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _Ohm (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mOhm (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mOhm (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _uOhm (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _uOhm (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nOhm (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nOhm (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pOhm (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pOhm (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fOhm (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fOhm (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _aOhm (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _aOhm (unsigned long long val) { return val * 1.0e-18; }

    // Farads
    constexpr inline auto operator"" _EF (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _EF (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _PF (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _PF (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _TF (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _TF (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _GF (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _GF (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _MF (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _MF (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _KF (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _KF (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kF (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kF (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _F (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _F (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mF (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mF (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _uF (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _uF (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nF (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nF (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pF (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pF (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fF (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fF (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _aF (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _aF (unsigned long long val) { return val * 1.0e-18; }

    // Henries
    constexpr inline auto operator"" _EH (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _EH (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _PH (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _PH (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _TH (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _TH (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _GH (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _GH (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _MH (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _MH (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _KH (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _KH (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kH (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kH (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _H (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _H (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mH (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mH (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _uH (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _uH (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nH (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nH (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pH (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pH (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fH (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fH (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _aH (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _aH (unsigned long long val) { return val * 1.0e-18; }

    // Degrees
    constexpr inline auto operator"" _Edeg (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _Edeg (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _Pdeg (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _Pdeg (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _Tdeg (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _Tdeg (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _Gdeg (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _Gdeg (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _Mdeg (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _Mdeg (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _Kdeg (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _Kdeg (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _kdeg (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _kdeg (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _deg (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _deg (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mdeg (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mdeg (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _udeg (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _udeg (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _ndeg (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _ndeg (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _pdeg (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _pdeg (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _fdeg (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _fdeg (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _adeg (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _adeg (unsigned long long val) { return val * 1.0e-18; }

    // Radians
    constexpr inline auto operator"" _Erad (long double val)        { return val * 1.0e+18; }
    constexpr inline auto operator"" _Erad (unsigned long long val) { return val * 1.0e+18; }
    constexpr inline auto operator"" _Prad (long double val)        { return val * 1.0e+15; }
    constexpr inline auto operator"" _Prad (unsigned long long val) { return val * 1.0e+15; }
    constexpr inline auto operator"" _Trad (long double val)        { return val * 1.0e+12; }
    constexpr inline auto operator"" _Trad (unsigned long long val) { return val * 1.0e+12; }
    constexpr inline auto operator"" _Grad (long double val)        { return val * 1.0e+9; }
    constexpr inline auto operator"" _Grad (unsigned long long val) { return val * 1.0e+9; }
    constexpr inline auto operator"" _Mrad (long double val)        { return val * 1.0e+6; }
    constexpr inline auto operator"" _Mrad (unsigned long long val) { return val * 1.0e+6; }
    constexpr inline auto operator"" _Krad (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _Krad (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator"" _krad (long double val)        { return val * 1.0e+3; }
    constexpr inline auto operator"" _krad (unsigned long long val) { return val * 1.0e+3; }
    constexpr inline auto operator""  _rad (long double val)        { return val * 1.0e+0; }
    constexpr inline auto operator""  _rad (unsigned long long val) { return val * 1.0e+0; }
    constexpr inline auto operator"" _mrad (long double val)        { return val * 1.0e-3; }
    constexpr inline auto operator"" _mrad (unsigned long long val) { return val * 1.0e-3; }
    constexpr inline auto operator"" _urad (long double val)        { return val * 1.0e-6; }
    constexpr inline auto operator"" _urad (unsigned long long val) { return val * 1.0e-6; }
    constexpr inline auto operator"" _nrad (long double val)        { return val * 1.0e-9; }
    constexpr inline auto operator"" _nrad (unsigned long long val) { return val * 1.0e-9; }
    constexpr inline auto operator"" _prad (long double val)        { return val * 1.0e-12; }
    constexpr inline auto operator"" _prad (unsigned long long val) { return val * 1.0e-12; }
    constexpr inline auto operator"" _frad (long double val)        { return val * 1.0e-15; }
    constexpr inline auto operator"" _frad (unsigned long long val) { return val * 1.0e-15; }
    constexpr inline auto operator"" _arad (long double val)        { return val * 1.0e-18; }
    constexpr inline auto operator"" _arad (unsigned long long val) { return val * 1.0e-18; }

    // Decibels
    constexpr inline auto operator""  _dBm (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""  _dBm (unsigned long long val) { return val * 1e+0; }
    constexpr inline auto operator""  _dB (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""  _dB (unsigned long long val) { return val * 1e+0; }

    // Misc
    constexpr inline auto operator""  _ppm (long double val)        { return val * 1e+6; }
    constexpr inline auto operator""  _ppm (unsigned long long val) { return val * 1e+6; }
    constexpr inline auto operator""  _rpm (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""  _rpm (unsigned long long val) { return val * 1e+0; }
    constexpr inline auto operator""  _UI (long double val)        { return val * 1e+0; }
    constexpr inline auto operator""  _UI (unsigned long long val) { return val * 1e+0; }
}}


#pragma pop_macro("EA")
#pragma pop_macro("_EA")
#pragma pop_macro("PA")
#pragma pop_macro("_PA")
#pragma pop_macro("TA")
#pragma pop_macro("_TA")
#pragma pop_macro("GA")
#pragma pop_macro("_GA")
#pragma pop_macro("MA")
#pragma pop_macro("_MA")
#pragma pop_macro("KA")
#pragma pop_macro("_KA")
#pragma pop_macro("kA")
#pragma pop_macro("_kA")
#pragma pop_macro("A")
#pragma pop_macro("_A")
#pragma pop_macro("mA")
#pragma pop_macro("_mA")
#pragma pop_macro("uA")
#pragma pop_macro("_uA")
#pragma pop_macro("nA")
#pragma pop_macro("_nA")
#pragma pop_macro("pA")
#pragma pop_macro("_pA")
#pragma pop_macro("fA")
#pragma pop_macro("_fA")
#pragma pop_macro("aA")
#pragma pop_macro("_aA")
#pragma pop_macro("EV")
#pragma pop_macro("_EV")
#pragma pop_macro("PV")
#pragma pop_macro("_PV")
#pragma pop_macro("TV")
#pragma pop_macro("_TV")
#pragma pop_macro("GV")
#pragma pop_macro("_GV")
#pragma pop_macro("MV")
#pragma pop_macro("_MV")
#pragma pop_macro("KV")
#pragma pop_macro("_KV")
#pragma pop_macro("kV")
#pragma pop_macro("_kV")
#pragma pop_macro("V")
#pragma pop_macro("_V")
#pragma pop_macro("mV")
#pragma pop_macro("_mV")
#pragma pop_macro("uV")
#pragma pop_macro("_uV")
#pragma pop_macro("nV")
#pragma pop_macro("_nV")
#pragma pop_macro("pV")
#pragma pop_macro("_pV")
#pragma pop_macro("fV")
#pragma pop_macro("_fV")
#pragma pop_macro("aV")
#pragma pop_macro("_aV")
#pragma pop_macro("EW")
#pragma pop_macro("_EW")
#pragma pop_macro("PW")
#pragma pop_macro("_PW")
#pragma pop_macro("TW")
#pragma pop_macro("_TW")
#pragma pop_macro("GW")
#pragma pop_macro("_GW")
#pragma pop_macro("MW")
#pragma pop_macro("_MW")
#pragma pop_macro("KW")
#pragma pop_macro("_KW")
#pragma pop_macro("kW")
#pragma pop_macro("_kW")
#pragma pop_macro("W")
#pragma pop_macro("_W")
#pragma pop_macro("mW")
#pragma pop_macro("_mW")
#pragma pop_macro("uW")
#pragma pop_macro("_uW")
#pragma pop_macro("nW")
#pragma pop_macro("_nW")
#pragma pop_macro("pW")
#pragma pop_macro("_pW")
#pragma pop_macro("fW")
#pragma pop_macro("_fW")
#pragma pop_macro("aW")
#pragma pop_macro("_aW")
#pragma pop_macro("Esec")
#pragma pop_macro("_Esec")
#pragma pop_macro("Psec")
#pragma pop_macro("_Psec")
#pragma pop_macro("Tsec")
#pragma pop_macro("_Tsec")
#pragma pop_macro("Gsec")
#pragma pop_macro("_Gsec")
#pragma pop_macro("Msec")
#pragma pop_macro("_Msec")
#pragma pop_macro("Ksec")
#pragma pop_macro("_Ksec")
#pragma pop_macro("ksec")
#pragma pop_macro("_ksec")
#pragma pop_macro("sec")
#pragma pop_macro("_sec")
#pragma pop_macro("msec")
#pragma pop_macro("_msec")
#pragma pop_macro("usec")
#pragma pop_macro("_usec")
#pragma pop_macro("nsec")
#pragma pop_macro("_nsec")
#pragma pop_macro("psec")
#pragma pop_macro("_psec")
#pragma pop_macro("fsec")
#pragma pop_macro("_fsec")
#pragma pop_macro("asec")
#pragma pop_macro("_asec")
#pragma pop_macro("Es")
#pragma pop_macro("_Es")
#pragma pop_macro("Ps")
#pragma pop_macro("_Ps")
#pragma pop_macro("Ts")
#pragma pop_macro("_Ts")
#pragma pop_macro("Gs")
#pragma pop_macro("_Gs")
#pragma pop_macro("Ms")
#pragma pop_macro("_Ms")
#pragma pop_macro("Ks")
#pragma pop_macro("_Ks")
#pragma pop_macro("ks")
#pragma pop_macro("_ks")
#pragma pop_macro("s")
#pragma pop_macro("_s")
#pragma pop_macro("ms")
#pragma pop_macro("_ms")
#pragma pop_macro("us")
#pragma pop_macro("_us")
#pragma pop_macro("ns")
#pragma pop_macro("_ns")
#pragma pop_macro("ps")
#pragma pop_macro("_ps")
#pragma pop_macro("fs")
#pragma pop_macro("_fs")
#pragma pop_macro("as")
#pragma pop_macro("_as")
#pragma pop_macro("EHz")
#pragma pop_macro("_EHz")
#pragma pop_macro("PHz")
#pragma pop_macro("_PHz")
#pragma pop_macro("THz")
#pragma pop_macro("_THz")
#pragma pop_macro("GHz")
#pragma pop_macro("_GHz")
#pragma pop_macro("MHz")
#pragma pop_macro("_MHz")
#pragma pop_macro("KHz")
#pragma pop_macro("_KHz")
#pragma pop_macro("kHz")
#pragma pop_macro("_kHz")
#pragma pop_macro("Hz")
#pragma pop_macro("_Hz")
#pragma pop_macro("mHz")
#pragma pop_macro("_mHz")
#pragma pop_macro("uHz")
#pragma pop_macro("_uHz")
#pragma pop_macro("nHz")
#pragma pop_macro("_nHz")
#pragma pop_macro("pHz")
#pragma pop_macro("_pHz")
#pragma pop_macro("fHz")
#pragma pop_macro("_fHz")
#pragma pop_macro("aHz")
#pragma pop_macro("_aHz")
#pragma pop_macro("EOhm")
#pragma pop_macro("_EOhm")
#pragma pop_macro("POhm")
#pragma pop_macro("_POhm")
#pragma pop_macro("TOhm")
#pragma pop_macro("_TOhm")
#pragma pop_macro("GOhm")
#pragma pop_macro("_GOhm")
#pragma pop_macro("MOhm")
#pragma pop_macro("_MOhm")
#pragma pop_macro("KOhm")
#pragma pop_macro("_KOhm")
#pragma pop_macro("kOhm")
#pragma pop_macro("_kOhm")
#pragma pop_macro("Ohm")
#pragma pop_macro("_Ohm")
#pragma pop_macro("mOhm")
#pragma pop_macro("_mOhm")
#pragma pop_macro("uOhm")
#pragma pop_macro("_uOhm")
#pragma pop_macro("nOhm")
#pragma pop_macro("_nOhm")
#pragma pop_macro("pOhm")
#pragma pop_macro("_pOhm")
#pragma pop_macro("fOhm")
#pragma pop_macro("_fOhm")
#pragma pop_macro("aOhm")
#pragma pop_macro("_aOhm")
#pragma pop_macro("EF")
#pragma pop_macro("_EF")
#pragma pop_macro("PF")
#pragma pop_macro("_PF")
#pragma pop_macro("TF")
#pragma pop_macro("_TF")
#pragma pop_macro("GF")
#pragma pop_macro("_GF")
#pragma pop_macro("MF")
#pragma pop_macro("_MF")
#pragma pop_macro("KF")
#pragma pop_macro("_KF")
#pragma pop_macro("kF")
#pragma pop_macro("_kF")
#pragma pop_macro("F")
#pragma pop_macro("_F")
#pragma pop_macro("mF")
#pragma pop_macro("_mF")
#pragma pop_macro("uF")
#pragma pop_macro("_uF")
#pragma pop_macro("nF")
#pragma pop_macro("_nF")
#pragma pop_macro("pF")
#pragma pop_macro("_pF")
#pragma pop_macro("fF")
#pragma pop_macro("_fF")
#pragma pop_macro("aF")
#pragma pop_macro("_aF")
#pragma pop_macro("EH")
#pragma pop_macro("_EH")
#pragma pop_macro("PH")
#pragma pop_macro("_PH")
#pragma pop_macro("TH")
#pragma pop_macro("_TH")
#pragma pop_macro("GH")
#pragma pop_macro("_GH")
#pragma pop_macro("MH")
#pragma pop_macro("_MH")
#pragma pop_macro("KH")
#pragma pop_macro("_KH")
#pragma pop_macro("kH")
#pragma pop_macro("_kH")
#pragma pop_macro("H")
#pragma pop_macro("_H")
#pragma pop_macro("mH")
#pragma pop_macro("_mH")
#pragma pop_macro("uH")
#pragma pop_macro("_uH")
#pragma pop_macro("nH")
#pragma pop_macro("_nH")
#pragma pop_macro("pH")
#pragma pop_macro("_pH")
#pragma pop_macro("fH")
#pragma pop_macro("_fH")
#pragma pop_macro("aH")
#pragma pop_macro("_aH")
#pragma pop_macro("Edeg")
#pragma pop_macro("_Edeg")
#pragma pop_macro("Pdeg")
#pragma pop_macro("_Pdeg")
#pragma pop_macro("Tdeg")
#pragma pop_macro("_Tdeg")
#pragma pop_macro("Gdeg")
#pragma pop_macro("_Gdeg")
#pragma pop_macro("Mdeg")
#pragma pop_macro("_Mdeg")
#pragma pop_macro("Kdeg")
#pragma pop_macro("_Kdeg")
#pragma pop_macro("kdeg")
#pragma pop_macro("_kdeg")
#pragma pop_macro("deg")
#pragma pop_macro("_deg")
#pragma pop_macro("mdeg")
#pragma pop_macro("_mdeg")
#pragma pop_macro("udeg")
#pragma pop_macro("_udeg")
#pragma pop_macro("ndeg")
#pragma pop_macro("_ndeg")
#pragma pop_macro("pdeg")
#pragma pop_macro("_pdeg")
#pragma pop_macro("fdeg")
#pragma pop_macro("_fdeg")
#pragma pop_macro("adeg")
#pragma pop_macro("_adeg")
#pragma pop_macro("Erad")
#pragma pop_macro("_Erad")
#pragma pop_macro("Prad")
#pragma pop_macro("_Prad")
#pragma pop_macro("Trad")
#pragma pop_macro("_Trad")
#pragma pop_macro("Grad")
#pragma pop_macro("_Grad")
#pragma pop_macro("Mrad")
#pragma pop_macro("_Mrad")
#pragma pop_macro("Krad")
#pragma pop_macro("_Krad")
#pragma pop_macro("krad")
#pragma pop_macro("_krad")
#pragma pop_macro("rad")
#pragma pop_macro("_rad")
#pragma pop_macro("mrad")
#pragma pop_macro("_mrad")
#pragma pop_macro("urad")
#pragma pop_macro("_urad")
#pragma pop_macro("nrad")
#pragma pop_macro("_nrad")
#pragma pop_macro("prad")
#pragma pop_macro("_prad")
#pragma pop_macro("frad")
#pragma pop_macro("_frad")
#pragma pop_macro("arad")
#pragma pop_macro("_arad")
#pragma pop_macro("dBm")
#pragma pop_macro("_dBm")
#pragma pop_macro("dB")
#pragma pop_macro("_dB")
#pragma pop_macro("ppm")
#pragma pop_macro("_ppm")
#pragma pop_macro("rpm")
#pragma pop_macro("_rpm")
#pragma pop_macro("UI")
#pragma pop_macro("_UI")
