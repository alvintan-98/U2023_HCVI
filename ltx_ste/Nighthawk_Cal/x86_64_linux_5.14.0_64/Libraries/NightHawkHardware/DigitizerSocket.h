
#ifndef _DIG_SOCK_H_
#define _DIG_SOCK_H_

int VsaTalk();

void SetDigParameters(const FloatS fs, const UnsignedS N, const FloatS dig_if, const FloatS carrier_freq, const UnsignedS utp_averages, const FloatS filter);
void ComplexCapture(const FloatS fs, const UnsignedS N, const FloatS dig_if, const FloatS carrier_freq, const UnsignedS utp_averages, const FloatS filter, FloatS1D &cplx_cap);
void RealCapture   (const FloatS fs, const UnsignedS N, const FloatS dig_if, const UnsignedS utp_averages, const FloatS filter, FloatS1D &cap);

int StartRemoteDigitizer();


void ComplexNhDigCap(const FloatS fs, const UnsignedS N, const FloatS dig_if, const FloatS carrier_freq, const UnsignedS utp_averages, FloatS1D &cplx_cap );

#endif
