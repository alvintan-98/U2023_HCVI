// dummyFunct.cpp : Dummy speed test functions remoted from main source 
//                   so optimizer does not remove from execution loops.
#include "cosmlib/array/ArrayDefinitions.h"
#include <string>

using namespace LTXC;

std::string buildStr(const std::string &str) {
	return str;
}

void dummyFunc(int i)     { if (--i > 0) dummyFunc(i); }

int intAdd(int a, int b)  { return (a+b); }
int intSub(int a, int b)  { return (a-b); }
int intMul(int a, int b)  { return (a*b); }
int intDiv(int a, int b)  { return (a/b); }
void intMov(int a, int &b)  { b = a; }

Cosmos::long64 l64Add(Cosmos::long64 a, Cosmos::long64 b) { return (a+b); }
Cosmos::long64 l64Sub(Cosmos::long64 a, Cosmos::long64 b) { return (a-b); }
Cosmos::long64 l64Mul(Cosmos::long64 a, Cosmos::long64 b) { return (a*b); }
Cosmos::long64 l64Div(Cosmos::long64 a, Cosmos::long64 b) { return (a/b); }
void l64Mov(Cosmos::long64 a, Cosmos::long64 &b) { b = a; }

double dblAdd(double a, double b)  { return (a+b); }
double dblSub(double a, double b)  { return (a-b); }
double dblMul(double a, double b)  { return (a*b); }
double dblDiv(double a, double b)  { return (a/b); }
void dblMov(double a, double &b)  { b = a; }

