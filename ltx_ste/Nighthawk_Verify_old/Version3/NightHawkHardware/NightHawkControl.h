#ifndef REG_CONTROL_H_
#define REG_CONTROL_H_
unsigned readRegData(unsigned  long reg, unsigned simData);
void  writeReg(unsigned long addr, unsigned long data);
void  readReg(unsigned long addr);
unsigned long readRegValue(unsigned long addr);
#endif
