#include <unit_test/LtxSutMacros.h>
#include "unit_test/UTL_UnitTestSutMacros.h"
#include "unit_test_plus_plus/CheckMacros.h"
#include "Unison.h"
#include "UTL_UTest.h"

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>
#include <chrono>
using namespace std::chrono;
 
// Use auto keyword to avoid typing long
// type definitions to get the timepoint
// at this instant use function now()
using namespace std;
using namespace UTL;

// TODO: How to get enum value from EnumS1D
enum expectedTypes {
expectedTypeIntS = 0,
expectedTypeUnsignedS,
expectedTypeFloatS,
expectedTypeBoolS,
expectedTypeStringS,
expectedTypeTMResultS,
expectedTypeIntM,
expectedTypeUnsignedM,
expectedTypeFloatM,
expectedTypeBoolM,
expectedTypeStringM,
expectedTypePinM,
expectedTypeTMResultM,
expectedTypeIntS1D,
expectedTypeUnsignedS1D,
expectedTypeFloatS1D,
expectedTypeBoolS1D,
expectedTypeStringS1D,
expectedTypeTMResultS1D,
expectedTypeIntM1D,
expectedTypeUnsignedM1D,
expectedTypeFloatM1D,
expectedTypeBoolM1D,
expectedTypeStringM1D,
expectedTypePinML,
expectedTypeTMResultM1D,
expectedTypeBasicVar
};

std::vector<std::string> expectedValues = {
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>MyParamName (IntS)</b></th></tr><tr><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>MyParamName (UnsignedS)</b></th></tr><tr><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>MyParamName (FloatS)</b></th></tr><tr><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>MyParamName (BoolS)</b></th></tr><tr><td><code>FALSE</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>MyParamName (StringS)</b></th></tr><tr><td><code>test</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>MyParamName (EnumS)</b></th></tr><tr><td><code>TM_PASS</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom colspan=5><b>MyParamName (IntM)</b></th></tr><tr><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom colspan=5><b>MyParamName (UnsignedM)</b></th></tr><tr><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom colspan=5><b>MyParamName (FloatM)</b></th></tr><tr><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom colspan=5><b>MyParamName (BoolM)</b></th></tr><tr><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><td><code>FALSE</code></td><td><code>FALSE</code></td><td><code>FALSE</code></td><td><code>FALSE</code></td><td><code>FALSE</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom colspan=5><b>MyParamName (StringM)</b></th></tr><tr><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr></span></table>", 
"<table border=1 cellpadding=2></th><th valign=paramName, bottom><b>MyParamName (PinM)</b></th></tr><tr><td align=left>P00</td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom colspan=5><b>MyParamName (EnumM)</b></th></tr><tr><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>Index</b></th><th valign=paramName, bottom><b>MyParamName (IntS1D)</b></th></tr><tr><th align=right><b>0</b></th><td><code>1</code></td></tr><tr><th align=right><b>1</b></th><td><code>1</code></td></tr><tr><th align=right><b>2</b></th><td><code>1</code></td></tr><tr><th align=right><b>3</b></th><td><code>1</code></td></tr><tr><th align=right><b>4</b></th><td><code>1</code></td></tr><tr><th align=right><b>5</b></th><td><code>1</code></td></tr><tr><th align=right><b>6</b></th><td><code>1</code></td></tr><tr><th align=right><b>7</b></th><td><code>1</code></td></tr><tr><th align=right><b>8</b></th><td><code>1</code></td></tr><tr><th align=right><b>9</b></th><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>Index</b></th><th valign=paramName, bottom><b>MyParamName (UnsignedS1D)</b></th></tr><tr><th align=right><b>0</b></th><td><code>1</code></td></tr><tr><th align=right><b>1</b></th><td><code>1</code></td></tr><tr><th align=right><b>2</b></th><td><code>1</code></td></tr><tr><th align=right><b>3</b></th><td><code>1</code></td></tr><tr><th align=right><b>4</b></th><td><code>1</code></td></tr><tr><th align=right><b>5</b></th><td><code>1</code></td></tr><tr><th align=right><b>6</b></th><td><code>1</code></td></tr><tr><th align=right><b>7</b></th><td><code>1</code></td></tr><tr><th align=right><b>8</b></th><td><code>1</code></td></tr><tr><th align=right><b>9</b></th><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>Index</b></th><th valign=paramName, bottom><b>MyParamName (FloatS1D)</b></th></tr><tr><th align=right><b>0</b></th><td><code>1</code></td></tr><tr><th align=right><b>1</b></th><td><code>1</code></td></tr><tr><th align=right><b>2</b></th><td><code>1</code></td></tr><tr><th align=right><b>3</b></th><td><code>1</code></td></tr><tr><th align=right><b>4</b></th><td><code>1</code></td></tr><tr><th align=right><b>5</b></th><td><code>1</code></td></tr><tr><th align=right><b>6</b></th><td><code>1</code></td></tr><tr><th align=right><b>7</b></th><td><code>1</code></td></tr><tr><th align=right><b>8</b></th><td><code>1</code></td></tr><tr><th align=right><b>9</b></th><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>Index</b></th><th valign=paramName, bottom><b>MyParamName (BoolS1D)</b></th></tr><tr><th align=right><b>0</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>1</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>2</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>3</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>4</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>5</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>6</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>7</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>8</b></th><td><code>FALSE</code></td></tr><tr><th align=right><b>9</b></th><td><code>FALSE</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>Index</b></th><th valign=paramName, bottom><b>MyParamName (StringS1D)</b></th></tr><tr><th align=right><b>0</b></th><td><code>test</code></td></tr><tr><th align=right><b>1</b></th><td><code>test</code></td></tr><tr><th align=right><b>2</b></th><td><code>test</code></td></tr><tr><th align=right><b>3</b></th><td><code>test</code></td></tr><tr><th align=right><b>4</b></th><td><code>test</code></td></tr><tr><th align=right><b>5</b></th><td><code>test</code></td></tr><tr><th align=right><b>6</b></th><td><code>test</code></td></tr><tr><th align=right><b>7</b></th><td><code>test</code></td></tr><tr><th align=right><b>8</b></th><td><code>test</code></td></tr><tr><th align=right><b>9</b></th><td><code>test</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>Index</b></th><th valign=paramName, bottom><b>MyParamName (EnumS1D)</b></th></tr><tr><th align=right><b>0</b></th><td><code>0</code></td></tr><tr><th align=right><b>1</b></th><td><code>0</code></td></tr><tr><th align=right><b>2</b></th><td><code>0</code></td></tr><tr><th align=right><b>3</b></th><td><code>0</code></td></tr><tr><th align=right><b>4</b></th><td><code>0</code></td></tr><tr><th align=right><b>5</b></th><td><code>0</code></td></tr><tr><th align=right><b>6</b></th><td><code>0</code></td></tr><tr><th align=right><b>7</b></th><td><code>0</code></td></tr><tr><th align=right><b>8</b></th><td><code>0</code></td></tr><tr><th align=right><b>9</b></th><td><code>0</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th></th><th valign=paramName, bottom colspan=5><b>MyParamName (IntM1D)</b></th></tr><tr><th valign=paramName, bottom><b>Index</b></th><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><th align=right><b>0</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>1</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>2</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>3</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>4</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>5</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>6</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>7</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>8</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>9</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th></th><th valign=paramName, bottom colspan=5><b>MyParamName (UnsignedM1D)</b></th></tr><tr><th valign=paramName, bottom><b>Index</b></th><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><th align=right><b>0</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>1</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>2</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>3</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>4</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>5</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>6</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>7</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>8</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>9</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th></th><th valign=paramName, bottom colspan=5><b>MyParamName (FloatM1D)</b></th></tr><tr><th valign=paramName, bottom><b>Index</b></th><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><th align=right><b>0</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>1</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>2</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>3</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>4</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>5</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>6</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>7</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>8</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr><tr><th align=right><b>9</b></th><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td><td><code>1</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th></th><th valign=paramName, bottom colspan=5><b>MyParamName (BoolM1D)</b></th></tr><tr><th valign=paramName, bottom><b>Index</b></th><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><th align=right><b>0</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>1</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>2</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>3</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>4</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>5</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>6</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>7</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>8</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr><tr><th align=right><b>9</b></th><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td><td><code>0</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th></th><th valign=paramName, bottom colspan=5><b>MyParamName (StringM1D)</b></th></tr><tr><th valign=paramName, bottom><b>Index</b></th><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><th align=right><b>0</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>1</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>2</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>3</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>4</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>5</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>6</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>7</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>8</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr><tr><th align=right><b>9</b></th><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td><td><code>test</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=paramName, bottom><b>MyParamName (PinML)</b></th></tr><tr><td align=left>P00</td></tr><tr><td align=left>P01</td></tr><tr><td align=left>P02</td></tr><tr><td align=left>P03</td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th></th><th valign=paramName, bottom colspan=5><b>MyParamName (EnumM1D)</b></th></tr><tr><th valign=paramName, bottom><b>Index</b></th><th valign=bottom><b>Site1</b></th><th valign=bottom><b>Site2</b></th><th valign=bottom><b>Site3</b></th><th valign=bottom><b>Site4</b></th><th valign=bottom><b>Site5</b></th></tr><tr><th align=right><b>0</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>1</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>2</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>3</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>4</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>5</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>6</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>7</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>8</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr><tr><th align=right><b>9</b></th><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td><td><code>TM_PASS</code></td></tr></span></table>", 
"<table border=1 cellpadding=2><tr><th valign=bottom><b>MyParamName (BasicVar)</b></th></tr><tr><td>-</td></span></table>"
};






TEST(DefaultValueDisplayFormat)
{
    std::string paramName("MyParamName");
#if 1
    CHECK_EQUAL(expectedValues[expectedTypeIntS], UTL_UTest::DefaultValueDisplayFormat(paramName, IntS(1)));
    CHECK_EQUAL(expectedValues[expectedTypeUnsignedS], UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedS(1)));
    CHECK_EQUAL(expectedValues[expectedTypeFloatS], UTL_UTest::DefaultValueDisplayFormat(paramName, FloatS(1)));
    CHECK_EQUAL(expectedValues[expectedTypeBoolS], UTL_UTest::DefaultValueDisplayFormat(paramName, BoolS(false)));
    CHECK_EQUAL(expectedValues[expectedTypeStringS], UTL_UTest::DefaultValueDisplayFormat(paramName, StringS("test")));
    CHECK_EQUAL(expectedValues[expectedTypeTMResultS], UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultS(TM_PASS)));

    CHECK_EQUAL(expectedValues[expectedTypeIntM], UTL_UTest::DefaultValueDisplayFormat(paramName, IntM(1)));
    CHECK_EQUAL(expectedValues[expectedTypeUnsignedM], UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedM(1)));
    CHECK_EQUAL(expectedValues[expectedTypeFloatM], UTL_UTest::DefaultValueDisplayFormat(paramName, FloatM(1)));
    CHECK_EQUAL(expectedValues[expectedTypeBoolM], UTL_UTest::DefaultValueDisplayFormat(paramName, BoolM(false)));
    CHECK_EQUAL(expectedValues[expectedTypeStringM], UTL_UTest::DefaultValueDisplayFormat(paramName, StringM("test")));
    CHECK_EQUAL(expectedValues[expectedTypePinM], UTL_UTest::DefaultValueDisplayFormat(paramName, PinM("P00")));
    CHECK_EQUAL(expectedValues[expectedTypeTMResultM], UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultM(TM_PASS)));

    CHECK_EQUAL(expectedValues[expectedTypeIntS1D], UTL_UTest::DefaultValueDisplayFormat(paramName, IntS1D(10, 1)));
    CHECK_EQUAL(expectedValues[expectedTypeUnsignedS1D], UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedS1D(10, 1)));
    CHECK_EQUAL(expectedValues[expectedTypeFloatS1D], UTL_UTest::DefaultValueDisplayFormat(paramName, FloatS1D(10, 1)));
    CHECK_EQUAL(expectedValues[expectedTypeBoolS1D], UTL_UTest::DefaultValueDisplayFormat(paramName, BoolS1D(10, false)));
    CHECK_EQUAL(expectedValues[expectedTypeStringS1D], UTL_UTest::DefaultValueDisplayFormat(paramName, StringS1D(10, "test")));
    CHECK_EQUAL(expectedValues[expectedTypeTMResultS1D], UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultS1D(10, TM_PASS)));

    CHECK_EQUAL(expectedValues[expectedTypeIntM1D], UTL_UTest::DefaultValueDisplayFormat(paramName, IntM1D(10, 1)));
    CHECK_EQUAL(expectedValues[expectedTypeUnsignedM1D], UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedM1D(10, 1)));
    CHECK_EQUAL(expectedValues[expectedTypeFloatM1D], UTL_UTest::DefaultValueDisplayFormat(paramName, FloatM1D(10, 1)));
    CHECK_EQUAL(expectedValues[expectedTypeBoolM1D], UTL_UTest::DefaultValueDisplayFormat(paramName, BoolM1D(10, false)));
    CHECK_EQUAL(expectedValues[expectedTypeStringM1D], UTL_UTest::DefaultValueDisplayFormat(paramName, StringM1D(10, "test")));
    CHECK_EQUAL(expectedValues[expectedTypePinML], UTL_UTest::DefaultValueDisplayFormat(paramName, PinML("pinGroup1")));
    CHECK_EQUAL(expectedValues[expectedTypeTMResultM1D], UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultM1D(10, TM_PASS)));

    CHECK_EQUAL(expectedValues[expectedTypeBasicVar], UTL_UTest::DefaultValueDisplayFormat(paramName, BasicVar()));
#endif

#if 0
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, IntS(1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedS(1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, FloatS(1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, BoolS(false)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, StringS("test")) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultS(TM_PASS)) << endl;

    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, IntM(1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedM(1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, FloatM(1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, BoolM(false)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, StringM("test")) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, PinM("P00")) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultM(TM_PASS)) << endl;

    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, IntS1D(10, 1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedS1D(10, 1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, FloatS1D(10, 1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, BoolS1D(10, false)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, StringS1D(10, "test")) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultS1D(10, TM_PASS)) << endl;

    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, IntM1D(10, 1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, UnsignedM1D(10, 1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, FloatM1D(10, 1)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, BoolM1D(10, false)) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, StringM1D(10, "test")) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, PinML("pinGroup1")) << endl;
    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, TMResultM1D(10, TM_PASS)) << endl;

    cout << UTL_UTest::DefaultValueDisplayFormat(paramName, BasicVar()) << endl;


#endif
#if 0
    // performance check on floatvars.
    // Since this is a GUI feature we just need to make sure it's not onerous for a GUI user.
    // No reason to make this part of ths unit test, this is just a spot check
    auto start = high_resolution_clock::now();
    UTL_UTest::DefaultValueDisplayFormat(paramName, FloatM1D(10000, 1));
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);
    cout << duration.count() << endl;
#endif
}

LOAD_OBJECTS_RUN_ALL("DefaultValueDisplayFormatTest.uno")
