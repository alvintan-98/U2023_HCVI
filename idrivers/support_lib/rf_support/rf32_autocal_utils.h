//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_autocal_utils.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_AUTOCAL_UTILS_H
#define RF32_AUTOCAL_UTILS_H

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include <string>
#include <string.h>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern const char* GetTimeStringForFileName(const time_t *timeNow);
extern const char* GetTimeStringForFileName(void);


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS DEFININTIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HwgComplex
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class HwgComplex
{
  public:

    HwgComplex(double real = 0, double imag = 0) : _real(real), _imag(imag)
    {
    }

    HwgComplex(const HwgComplex& bx) : _real(bx.Real()), _imag(bx.Imag())
    {
    }

    HwgComplex& operator = (const HwgComplex& bx)
    {
      _real = bx.Real();
      _imag = bx.Imag();
      return *this;
    }

    HwgComplex& operator += (const HwgComplex& bx)
    {
      _real += bx.Real();
      _imag += bx.Imag();
      return *this;
    }

    HwgComplex& operator += (double bx)
    {
      _real += bx;
      return *this;
    }

    HwgComplex& operator -= (const HwgComplex& bx)
    {
      _real -= bx.Real();
      _imag -= bx.Imag();
      return *this;
    }

    HwgComplex& operator -= (double bx)
    {
      _real -= bx;
      return *this;
    }

    HwgComplex& operator*= (const HwgComplex& bx)
    {
      // (a + jb)*(c + jd) = (ac - bd) + j(ad + bc)
      double real = (_real * bx._real) - (_imag * bx._imag);
      double imag = (_real * bx._imag) + (_imag * bx._real);
      _real = real;
      _imag = imag;
      return *this;
    }

    HwgComplex& operator *= (double bx)
    {
      _real *= bx;
      _imag *= bx;
      return *this;
    }
    
    HwgComplex& operator /= (const HwgComplex& bx)
    {
      // (a + jb)/(c + jd) = (a + jb)*(c - jd) / ((c + jd)*(c - jd)) =
      // (a + jb)*(c - jd) / (c*c + d*d)
      double denom = (bx._real * bx._real) + (bx._imag * bx._imag);
      *this *= Conj(bx);
      _real = (denom == 0 ? 0 : _real / denom);
      _imag = (denom == 0 ? 0 : _imag / denom);
      return *this;
    }

    HwgComplex& operator /= (double bx)
    {
      _real = (bx == 0 ? 0 : _real / bx);
      _imag = (bx == 0 ? 0 : _imag / bx);
      return *this;
    }

    HwgComplex operator+ (const HwgComplex& bx) const
    {
      return HwgComplex(_real + bx.Real(), _imag + bx.Imag());
    }

    HwgComplex operator + (double bx) const
    {
      return HwgComplex(_real + bx, _imag);
    }

    HwgComplex operator - (void) const
    {
      return HwgComplex(-_real, -_imag);
    }

    HwgComplex operator - (const HwgComplex& bx) const
    {
      return HwgComplex(_real - bx.Real(), _imag - bx.Imag());
    }

    HwgComplex operator - (double bx) const
    {
      return HwgComplex(_real - bx, _imag);
    }

    HwgComplex operator * (const HwgComplex& bx) const
    {
      return HwgComplex(_real, _imag) *= bx;
    }

    HwgComplex operator * (double bx) const
    {
      return HwgComplex(_real * bx, _imag * bx);
    }

    HwgComplex operator / (const HwgComplex& bx) const
    {
      return HwgComplex(_real, _imag) /= bx;
    }

    HwgComplex operator / (double bx) const
    {
      return (bx == 0 ? HwgComplex(0,0) : HwgComplex(_real / bx, _imag / bx));
    }

    std::string PrintToString()
    {
      return PrintToString(false);
    }
    
    std::string PrintToString0_360()
    {
      return PrintToString(true);
    }

    double Mag(void)
    {
      return (double)sqrt((_real*_real)+(_imag*_imag));
    }

    double MagDb(void)
    {
      return 10*log10((_real*_real)+(_imag*_imag));
    }

    double PhaseDeg(void)
    {
      return (double)(PhaseRadians() * 180.0 / 3.1415926);
    }

    double PhaseDeg0_360(void)
    {
      double retVal = PhaseDeg();
      while (retVal < 0)
        retVal += 360;
      return retVal;
    }

    double PhaseRadians(void)
    {
      return (double)atan2(_imag, _real);
    }

    static HwgComplex Conj(const HwgComplex& bx)
    {
      return HwgComplex(bx._real, -bx._imag);
    }

    void Real(double real)
    {
      _real = real;
    }

    void Imag(double imag)
    {
      _imag = imag;
    }
    
    double Real() const
    {
      return _real;
    }
    
    double Imag() const
    {
      return _imag;
    }

  private:

    std::string PrintToString(bool zeroTo360 = true)
    {
      char theString[64];
      sprintf(theString, "mag = %5.2f, phase = %5.2f", Mag(), (zeroTo360 ? PhaseDeg0_360() : PhaseDeg()));
      return std::string(theString);
    }

    double _real;
    double _imag;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HwgString
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class HwgString
{
  public:

    HwgString(const char* theInput = NULL)
    {
      ConstructorGuts();
      AllocateAndOverwrite(theInput);
    }
    
    HwgString(const HwgString& theInput)
    {
      ConstructorGuts();
      AllocateAndOverwrite(theInput.GetChars());
    }
    
    HwgString(int theInt, const char* printfFormat = 0)
    {
      ConstructorGuts();
      char temp[64];
      sprintf(temp, printfFormat ? printfFormat : "%d", theInt);
      AllocateAndOverwrite(temp);
    }

    HwgString(unsigned theInt, const char* printfFormat = 0)
    {
      ConstructorGuts();
      char temp[64];
      sprintf(temp, printfFormat ? printfFormat : "%u", theInt);
      AllocateAndOverwrite(temp);
    }

    HwgString(double theFloat, const char* printfFormat = 0)
    {
      ConstructorGuts();
      char temp[64];
      sprintf(temp, printfFormat ? printfFormat : "%f", theFloat);
      AllocateAndOverwrite(temp);
    }

    virtual ~HwgString()
    {
      _chars = _stack;
      if (_heap)
      {
        delete[] _heap;
        _heap = NULL;
      }
    }

    HwgString& operator= (const HwgString& theInput)
    {
      return HwgString::operator= (theInput.GetChars());
    }

    HwgString& operator= (const char *theInput)
    {
      AllocateAndOverwrite(theInput);
      return *this;
    }

    HwgString& operator+= (const HwgString& theInput)
    {
      return HwgString::operator+= (theInput.GetChars());
    }
    
    HwgString& operator+= (const char* theInput)
    {
      AllocateAndOverwrite(_chars, theInput);
      return *this;
    }

    const char *GetChars(void) const
    {
      return _chars;
    }

    operator const char * () const
    {
      return GetChars();
    }

    bool CaseInsensitiveCompare(const HwgString& theInput) const
    {
      unsigned looper = 0;
      while ((looper < _memorySize) && (looper < theInput._memorySize))
      {
        if (_chars[looper] == theInput._chars[looper])
        {
          if (!(_chars[looper]))
            return true;
        }
        else if (isalpha(_chars[looper]) && isalpha(theInput._chars[looper]))
        {
          if (toupper(_chars[looper]) != toupper(theInput._chars[looper]))
            return false;
        }
        else
          return false;
        ++looper;
      }
      return false;
    }

  private:

    void AllocateAndOverwrite(const char* input1, const char* input2 = 0)
    {
      size_t inputLength = 0;
      inputLength  = input1 ? strlen(input1) : 0;
      inputLength += input2 ? strlen(input2) : 0;
      inputLength += 1;
      if (inputLength > _memorySize)
      {
        _memorySize = CalculateMemoryNeeded(inputLength);
        char *newGuy = new char[_memorySize];
        newGuy[0] = 0;
        CatStrings(newGuy, input1, input2);
        if (_heap)
         delete[] _heap;
        _chars = _heap = newGuy;
        _stack[0] = 0;
        }
        else
          CatStrings(_chars, input1, input2);
    }

    void ConstructorGuts(void)
    {
      _memorySize = sizeof _stack;
      _heap  = 0;
      _chars = _stack;
      _stack[0] = 0;
    }

    size_t CalculateMemoryNeeded(size_t requiredSpace)
    {
      size_t temp = (requiredSpace / 64) + 1;
      temp *= 64;
      return temp;
    }

    void CatStrings(char* target, const char* input1, const char* input2)
    {
      if (!target)
       return;
      while (input1 && (*input1))
        *(target++) = *(input1++);
      while (input2 && (*input2))
        *(target++) = *(input2++);
      *target = 0;
    }

    size_t _memorySize;
    char* _chars;
    char* _heap;
    char _stack[64];
};
   

HwgString operator+ (const HwgString& input1, const HwgString& input2);

bool operator== (const HwgString& input1, const HwgString& input2);


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EnterExit
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class EnterExit : public HwgString
{
  public:

    EnterExit(bool* echo_on = 0, bool* write_to_file = 0) : HwgString(), _echo_on(echo_on), _write_to_file(write_to_file)
    {
      EnterGuts();
    }

    EnterExit(const char *name, bool* echo_on = 0, bool* write_to_file = 0) : HwgString(name), _echo_on(echo_on), _write_to_file(write_to_file)
    {
      EnterGuts();
    }

    ~EnterExit()
    {
      char tempStr[1024];
      int ix;
      for (ix = 0; ix < indentLevel; ++ix)
        tempStr[ix] = ' ';
      tempStr[ix  ] = 0;
      tempStr[ix+1] = 0;
      if (strlen(GetChars()) > 900)
      {
        if (OpenLogFile())
        {
          fprintf(logFile, "~EnterExit name too long\n");
          fflush (logFile);
          printf("~EnterExit name too long\n");
        }
        indentLevel -= 2;
        return;
      }
      // only say "Exiting" if there's a title for this block
      if (strlen(GetChars()) > 0)
      {
        sprintf(tempStr + ix, "Exiting %s", GetChars());
        if (OpenLogFile())
        {
          fprintf(logFile, "%s\n", tempStr);
          fflush (logFile);
        }
        if (_echo_on && *_echo_on)
          printf("%s\n", tempStr);
      }
      if (ix >= 2)
        ix -= 2;
      sprintf(tempStr + ix, "}");
      if (OpenLogFile())
      {
        fprintf(logFile, "%s\n", tempStr);
        fflush (logFile);
      }
      if (_echo_on && *_echo_on)
        printf("%s\n", tempStr);
      indentLevel -= 2;
    }

    void Report(const char *report)
    {
      char tempStr[1024];
      int ix;
      for (ix = 0; ix < indentLevel; ++ix)
        tempStr[ix] = ' ';
      tempStr[ix  ] = 0;
      tempStr[ix+1] = 0;
      if (strlen(report) > 900)
      {
        if (OpenLogFile())
        {
          fprintf(logFile, "Report too long\n");
          fflush (logFile);
        }
        printf("Report too long\n");
        return;
      }
      sprintf(tempStr + ix, report);
      if (OpenLogFile())
      {
        fprintf(logFile, "%s\n", tempStr);
        fflush (logFile);
      }
      if (_echo_on && *_echo_on)
        printf("%s\n", tempStr);
    }


  private:
  
    void EnterGuts()
    {
      char tempStr[1024];
      int ix;
      for (ix = 0; ix < indentLevel; ++ix)
        tempStr[ix] = ' ';
      tempStr[ix  ] = 0;
      tempStr[ix+1] = 0;
      if (strlen(GetChars()) > 900)
      {
        if (OpenLogFile())
        {
          fprintf(logFile, "EnterGuts name too long\n");
          fflush (logFile);
        }
        printf("EnterGuts name too long\n");
        indentLevel += 2;
        return;
      }
      // only say "entering" if there's a title for this block
      if (strlen(GetChars()) > 0)
      {
        sprintf(tempStr + ix, "Entering %s", GetChars());
        if (OpenLogFile())
        {
          fprintf(logFile, "%s\n", tempStr);
          fflush (logFile);
        }
        if (_echo_on && *_echo_on)
          printf("%s\n", tempStr);
      }
      sprintf(tempStr + ix, "{");
      if (OpenLogFile())
      {
        fprintf(logFile, "%s\n", tempStr);
        fflush (logFile);
      }
      if (_echo_on && *_echo_on)
        printf("%s\n", tempStr);
      indentLevel += 2;
    }
    
    FILE *OpenLogFile(void)
    {
      // only write a file if 1)  _writeToFile is defined, and 2) *_writeToFile is true
      if ((!_write_to_file) || (_write_to_file && !(*_write_to_file)))
        return 0;
      if (logFile)
        return logFile;
      char outputName [256];
      char machineName[256];
      machineName[0] = 0;
      FILE *machineNameFile = fopen("/tmp/EnterExitMachineName.txt", "r");
      if (machineNameFile)
        fscanf(machineNameFile, "%255s", machineName);
      int length = strlen(machineName);
      if (!length)
        sprintf(machineName, "unknownMachine");
      snprintf(outputName, 256, "/tmp/%s_EnterExit_%s.log", machineName, GetTimeStringForFileName());
      logFile = fopen(outputName, "w");
      return logFile;
    }
    
    void CloseLogFile(void)
    {
      if (logFile)
      {
        fflush(logFile);
        fclose(logFile);
        logFile = 0;
      }
    }

    static FILE *logFile;
    static int indentLevel;
    bool* _echo_on;
    bool* _write_to_file;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HwgLinked
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template <class T>
class HwgLinked : public T
{
  public:

    HwgLinked() : _prev(NULL), _next(NULL)
    {
    }

    HwgLinked(const T& initializer) : T(initializer), _prev(NULL), _next(NULL)
    {
    }

    HwgLinked(const HwgLinked<T>& initializer) : T(initializer), _prev(NULL), _next(NULL)
    {
    }

    HwgLinked& operator= (const HwgLinked<T>& rhs)
    {
      *this = HwgLinked<T>(rhs);
      _prev = NULL;
      _next = NULL;
      return *this;
    }
    
    void Prev(HwgLinked<T>* prev)
    {
      _prev = prev;
    }
        
    HwgLinked<T>* Prev()
    {
      return _prev;
    }
    
    void Next(HwgLinked<T>* next)
    {
      _next = next;
    }
        
    HwgLinked<T>* Next()
    {
      return _next;
    }
    
  
  private:

    HwgLinked<T>* _prev;
    HwgLinked<T>* _next;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HwgListOf
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template <class T>
class HwgListOf
{
  public:
  
    HwgListOf(void) : _first(NULL), _last(NULL) 
    {
    }
    
    HwgListOf(const HwgListOf<T>& list) : _first(NULL), _last(NULL) 
    {
      operator += (list);
    }

    HwgListOf(const HwgLinked<T>& value)
    {
      _first = _last = new HwgLinked<T>(value);
    }
    
    HwgListOf(const T& value)
    {
      _first = _last = new HwgLinked<T>(value);
    }

    ~HwgListOf()
    {
      ClearOut();
    }

    HwgListOf& operator= (const HwgListOf<T>& list)
    {
      ClearOut();
      operator += (list);
      return *this;
    }
    
    HwgListOf<T>& operator += (const HwgListOf<T>& list)
    {
      HwgLinked<T> *item;
      for (item = list._first; item; item = item->Next())
      {
        HwgLinked<T>* newGuy = new HwgLinked<T>(*item);
        if (!_last)
          _first = _last = newGuy;
        else
        {
          _last->Next(newGuy);
          newGuy->Prev(_last);
          _last = newGuy;
        }
      }
      return *this;
    }

    void ClearOut()
    {
      HwgLinked<T>* adios = _first;
      while (adios)
      {
        _first = _first->Next();
        delete adios;
        adios = _first;
      }
      _first = _last = NULL;
    }
    
    T* Append(const HwgListOf<T>& list)
    {
      operator+= (list);
      return _last;
    }
    
    HwgLinked<T>* First() const
    {
      return _first;
    }
    
    HwgLinked<T>* Last() const
    {
      return _last;
    }
    
  private:
  
    HwgLinked<T>* _first;
    HwgLinked<T>* _last;
};

template <class T>
HwgListOf<T> operator + (const HwgListOf<T>& list1, const HwgListOf<T>& list2)
{
  HwgListOf<T> newList = list1;
  newList += list2;
  return newList;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Dio96IntClass
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Dio96IntClass : public HwgString
{
  public:

    Dio96IntClass(int theInt = 0) : _int(theInt)
    {
    }
    
    Dio96IntClass(const char* name, int theInt) : HwgString(name), _int(theInt)
    {
    }

    Dio96IntClass(const Dio96IntClass& value) : HwgString(value.GetChars()), _int(value.Int())
    {
    }
    
    Dio96IntClass& operator = (const Dio96IntClass& value)
    {
        HwgString::operator = (value.GetChars());
        _int = value.Int();
        return *this;
    }
    
    operator int()
    {
      return _int;
    }
    
    static const char* Find(HwgListOf<Dio96IntClass> &theList, int theInt)
    {
      HwgLinked<Dio96IntClass> *item;
      item = theList.First();
      while (item)
      {
        if (item->_int == theInt)
          return item->GetChars();
        item = item->Next();
      } 
      return "UNKNOWN";
    }
    
    int Int() const
    {
      return _int;
    }

  private:
  
    int _int;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Dio96SimpleInt
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Dio96SimpleInt
{
  public:

    Dio96SimpleInt(int theInt = 0) : _int(theInt)
    {
    }

    Dio96SimpleInt(const Dio96SimpleInt& value) : _int(value.Int())
    {
    }

    Dio96SimpleInt& operator = (const Dio96SimpleInt& value)
    {
      _int = value.Int();
      return *this;
    }
    
    operator int()
    {
      return _int;
    }
    
    int Int() const
    {
      return _int;
    }
    
  private:

      int _int;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Dio96SimpleIntList
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
typedef HwgListOf<Dio96SimpleInt> Dio96SimpleIntList;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Dio96KeyedSimpleIntList
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Dio96KeyedSimpleIntList
{
  public:

    Dio96KeyedSimpleIntList(int theKey = 0)
    {
      _key = theKey;
    }

    Dio96KeyedSimpleIntList(const Dio96KeyedSimpleIntList& list)
    {
      _key = list.Key();
      _list += list.List();
    }

    Dio96KeyedSimpleIntList(int theKey, const Dio96SimpleIntList& theList)
    {
      _key = theKey;
      _list += theList;
    }

    Dio96KeyedSimpleIntList& operator += (int rhs)
    {
      _list += Dio96SimpleInt(rhs);
      return *this;
    }

    Dio96KeyedSimpleIntList& operator+= (const Dio96SimpleIntList& list)
    {
      _list += list;
      return *this;
    }
    
    static bool Find(HwgListOf<Dio96KeyedSimpleIntList> &theList, unsigned portA, unsigned portB)
    {
      HwgLinked<Dio96KeyedSimpleIntList> *item;
      HwgLinked<Dio96SimpleInt> *listItem;
      for (item = theList.First(); item; item = item->Next())
        if ((item->Key() == (int)portA) || (item->Key() == (int)portB))
          for (listItem = item->_list.First(); listItem; listItem = listItem->Next())
            if (((item->Key() == (int)portA) && (listItem->Int() == (int)portB)) || 
                ((item->Key() == (int)portB) && (listItem->Int() == (int)portA)))
              return true;
      if (getenv("RF32_DEBUG_AUTOCAL_DIO"))
        printf(" \n \n  Dio96KeyedSimpleIntList::Find portA = %d  portB =  %d   \n  \n  ", portA, portB  );
      return false;
    }
    
    int Key() const
    { 
      return _key; 
    }
    
    Dio96SimpleIntList List() const
    { 
      return _list; 
    }
    
  private:

    int _key;
    Dio96SimpleIntList _list;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Dio96Byte
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Dio96Byte : public HwgString
{
  public:

    Dio96Byte(void) : _readback(0), _prev(0x100), _value(0)
    {
    }

    Dio96Byte(const char *name) : HwgString(name), _readback(0), _prev(0x100), _value(0)
    {
    }

    operator int(void)
    {
      return _value;
    }

    void SetBitValue(unsigned bit, bool setTheBit)
    {
      if (bit > 7)
        return;
      unsigned temp = (1 << bit);
      if (setTheBit)
        _value |= temp;
      else
      {
        temp ^= 0xff;
        _value &= temp;
      }
    }

    bool BitIsSet(unsigned bit)
    {
      if (bit > 7)
        return 0;
      return ((1 << bit) & _value) ? true : false;
    }

    unsigned GetReadback(void)
    {
      return _readback;
    }

    bool ReadbackBitIsSet(unsigned bit)
    {
      if (bit > 7)
        return false;
      return ((1 << bit) & _readback) ? true : false;
    }

    void SetReadback(unsigned value)
    {
      _readback = value & 0xff;
    }

    bool HasChanged(void)
    {
      return _value != _prev;
    }

    unsigned GetAndClearPrev(void)
    {
      _prev = _value;
      return _value;
    }


  private:
  
    unsigned _readback;
    unsigned _prev;
    unsigned _value;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Dio96Bit
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Dio96Bit
{
  public:

    static Dio96Byte _dummy;

    Dio96Bit(void) : _byte(&_dummy), _bit(0), _invert(false)
    {
    }

    Dio96Bit(Dio96Byte *byte, unsigned bit, bool invert = false) : _byte(byte), _bit(bit), _invert(invert)
    {
      if ((!_byte) || (_bit > 7))
      {
        _byte = &_dummy;
        _bit = 0;
      }
    }

    Dio96Bit& operator = (bool setTheBit)
    {
      _byte->SetBitValue(_bit, setTheBit ? !_invert : _invert);
      return *this;
    }

    bool BitIsSet(void)
    {
      return (_invert ? !_byte->BitIsSet(_bit) : _byte->BitIsSet(_bit));
    }

    unsigned RawBitValue(void)
    {
      return _byte->BitIsSet(_bit) ? 1 : 0;
    }

    bool ReadbackBitIsSet(void)
    {
      return (_byte->ReadbackBitIsSet(_bit) ? !_invert : _invert);
    }


  private:

    Dio96Byte* _byte;
    unsigned _bit;
    bool _invert;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Rf32CalFixtureSwitch
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Rf32CalFixtureSwitch : public HwgString
{
  public:

    Rf32CalFixtureSwitch()
    {
      ConstructorGuts();
    }

    Rf32CalFixtureSwitch(const char* name) : HwgString(name)
    {
      ConstructorGuts();
    }

    void ClearTouchedFlag(void)
    {
      _touched = false;
    }

    bool WasTouched(void)
    {
      return _touched;
    }

    void WrittenToHardware(void)
    {
      _previousValue = _value;
      _everWritten = true;
    }

    virtual Rf32CalFixtureSwitch& operator= (unsigned value)
    {
      _touched = true;
      _value = value;
      return *this;
    }

    virtual void UpdateSwitchCounts(void)
    {
      if ((!_everWritten) || (_previousValue != _value))
        if (_value < (unsigned)_numContacts)
          ++_contactCounts[_value];
    }

    int NumContacts()
    {
      return _numContacts;
    }
    
    void ContactCounts(int index, int num)
    {
      _contactCounts[index] = num;
    }
    
    int ContactCounts(int index)
    {
      return _contactCounts[index];
    }
    
    
  protected:

    unsigned _invertTheBits;
    unsigned _value;
    unsigned _previousValue;
    bool _touched;
    bool _everWritten;
    int _numContacts;
    int _contactCounts[10];


  private:

    void ConstructorGuts(void)
    {
      _invertTheBits = 0;
      _value = 0;
      _previousValue = 0x100;
      _touched = false;
      _everWritten = false;
      _numContacts = 0;
      for (int ix = 0; ix < 10; ++ix)
        _contactCounts[ix] = 0;
    }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Rf32CalFixtureSwitchPointer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Rf32CalFixtureSwitchPointer
{
  public:

    Rf32CalFixtureSwitchPointer() : _switch(NULL)
    {
    }

    Rf32CalFixtureSwitchPointer(Rf32CalFixtureSwitch *switchPtr) : _switch(switchPtr)
    {
    }

    Rf32CalFixtureSwitch* Switch()
    {
      return _switch;
    }
    
    
  private:

    Rf32CalFixtureSwitch* _switch;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SwitchList
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class SwitchList : public HwgListOf<Rf32CalFixtureSwitchPointer>
{
  public:

    SwitchList(void) : HwgListOf<Rf32CalFixtureSwitchPointer>()
    {
    }

    SwitchList(const SwitchList& list) : HwgListOf<Rf32CalFixtureSwitchPointer>(list)
    {
    }

    SwitchList(const Rf32CalFixtureSwitchPointer& ptr) : HwgListOf<Rf32CalFixtureSwitchPointer>(ptr)
    {
    }

    SwitchList& operator = (const SwitchList& list)
    {
      HwgListOf<Rf32CalFixtureSwitchPointer>::operator = (list);
      return *this;
    }

    SwitchList& operator += (const Rf32CalFixtureSwitchPointer& ptr)
    {
      HwgListOf<Rf32CalFixtureSwitchPointer>::operator += (ptr);
      return *this;
    }

    void ClearAllUsedFlags(void)
    {
      HwgLinked<Rf32CalFixtureSwitchPointer> *item;
      for (item = First(); item; item = item->Next())
        if (item->Switch())
          item->Switch()->ClearTouchedFlag();
    }

    void WrittenToHardware(void)
    {
      HwgLinked<Rf32CalFixtureSwitchPointer> *item;
      for (item = First(); item; item = item->Next())
        if (item->Switch())
          item->Switch()->WrittenToHardware();
    }

    virtual void UpdateSwitchCounts(void)
    {
      HwgLinked<Rf32CalFixtureSwitchPointer> *item;
      for (item = First(); item; item = item->Next())
        if (item->Switch())
          item->Switch()->UpdateSwitchCounts();
    }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Rf32_1_2Switch
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Rf32_1_2Switch : public Rf32CalFixtureSwitch
{
  public:

    Rf32_1_2Switch(const char* name, Dio96Byte* byte, unsigned bit, bool setBitForPosition2 = true) : Rf32CalFixtureSwitch(name), _bit(byte, bit, !setBitForPosition2)
    {
      _numContacts = 2;
      operator = (1);
    }

    Rf32CalFixtureSwitch& operator = (unsigned value1or2)
    {
      if (value1or2 && (value1or2 < 3))
      {
        _bit = (value1or2 == 2);
        Rf32CalFixtureSwitch::operator = (value1or2);
      }
      return *this;
    }

    unsigned GetReadback(void)
    {
      return _bit.ReadbackBitIsSet() ? 2 : 1;
    }


  private:
  
    Dio96Bit _bit;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Rf32_A_BSwitch
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Rf32_A_BSwitch : public Rf32_1_2Switch
{
  public:

    Rf32_A_BSwitch(const char* name, Dio96Byte* byte, unsigned bit, bool setBitForB = true) : Rf32_1_2Switch(name, byte, bit, setBitForB)
    {
      _numContacts = 2;
      operator = ('A');
    }

    Rf32CalFixtureSwitch& operator= (unsigned valueAorB)
    {
      if (valueAorB == 'a')
        valueAorB = 'A';
      if (valueAorB == 'b')
        valueAorB = 'B';
      if ((valueAorB == 'A') || (valueAorB == 'B'))
      {
        Rf32_1_2Switch::operator = (valueAorB + 1 - 'A');
        Rf32CalFixtureSwitch::operator= (valueAorB);
      }
      return *this;
    }

    unsigned GetReadback(void)
    {
      return (Rf32_1_2Switch::GetReadback() == 1) ? 'A' : 'B';
    }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Rf32_1_6Switch
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Rf32_1_6Switch : public Rf32CalFixtureSwitch
{
  public:

    Rf32_1_6Switch(const char* name, Dio96Byte *byte1, unsigned bit1, Dio96Byte *byte2, unsigned bit2, Dio96Byte *byte3, unsigned bit3, Dio96Byte *byte4, unsigned bit4, Dio96Byte *byte5, 
                   unsigned bit5, Dio96Byte *byte6, unsigned bit6, bool invertBits = false) : Rf32CalFixtureSwitch(name)
    {
      _numContacts = 6;
      _bits[0] = Dio96Bit(byte1, bit1, invertBits);
      _bits[1] = Dio96Bit(byte2, bit2, invertBits);
      _bits[2] = Dio96Bit(byte3, bit3, invertBits);
      _bits[3] = Dio96Bit(byte4, bit4, invertBits);
      _bits[4] = Dio96Bit(byte5, bit5, invertBits);
      _bits[5] = Dio96Bit(byte6, bit6, invertBits);
      operator = (1);
    }

    Rf32CalFixtureSwitch& operator = (unsigned value)
    {
      if (value && (value < 7))
      {
        unsigned ix;
        unsigned mask = 1 << (value - 1);
        unsigned test = 1;
        for (ix = 0; ix < 6; ++ix)
        {
          _bits[ix] = (mask & test) ? true : false;
          test <<= 1;
        }
        Rf32CalFixtureSwitch::operator= (value);
      }
      return *this;
    }

    unsigned GetReadback()
    {
      unsigned ix;
      unsigned value = 1;
      for (ix = 0; ix < 7; ++ix)
      {
        if (_bits[ix].ReadbackBitIsSet())
          return value;
        value += 1;
      }
      return 0;
    }


  private:

    Dio96Bit _bits[6];
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Rf32_NoiseSwitch
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Rf32_NoiseSwitch : public Rf32CalFixtureSwitch
{
  public:

    Rf32_NoiseSwitch(const char* name, Dio96Byte* byte, unsigned bit, bool setBitForOn = true) : Rf32CalFixtureSwitch(name), _bit(byte, bit, !setBitForOn)
    {
      _numContacts = 2;
      operator = (false);
    }

    Rf32CalFixtureSwitch& operator= (bool powerOn)
    {
      _bit = powerOn;
      Rf32CalFixtureSwitch::operator = (powerOn ? 1 : 0);
      return *this;
    }

    bool GetReadback(void)
    {
      return _bit.ReadbackBitIsSet();
    }


  private:

    Dio96Bit _bit;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Rf32SwitchSetting
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class Rf32SwitchSetting
{
  public:

    Rf32SwitchSetting(void) : _switch(NULL), _setting(0)
    {
    }


    Rf32SwitchSetting(Rf32CalFixtureSwitch *theSwitch, unsigned setting) : _switch(theSwitch), _setting(setting)
    {
    }

    Rf32SwitchSetting(const Rf32SwitchSetting& value) : _switch(value._switch), _setting(value._setting)
    {
    }

    Rf32SwitchSetting& operator = (const Rf32SwitchSetting& value)
    {
      _switch  = value._switch;
      _setting = value._setting;
      return *this;
    }

    Rf32CalFixtureSwitch& operator = (unsigned setting)
    {
      *_switch = setting;
      return *_switch;
    }

    void Connect(void)
    {
      *_switch = _setting;
    }

    Rf32CalFixtureSwitch* Switch()
    {
      return _switch;
    }
    
   
  private:

    Rf32CalFixtureSwitch* _switch;
    unsigned _setting;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ListOfRf32SwitchSettings
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class ListOfRf32SwitchSettings : public HwgListOf<Rf32SwitchSetting>
{
  public:

    ListOfRf32SwitchSettings(void) : HwgListOf<Rf32SwitchSetting>()
    {
    }

    ListOfRf32SwitchSettings (const Rf32SwitchSetting& value) : HwgListOf<Rf32SwitchSetting>(value)
    {
    }

    ListOfRf32SwitchSettings& operator += (const ListOfRf32SwitchSettings& list1)
    {
      HwgListOf<Rf32SwitchSetting>::operator+= (list1);
      return *this;
    }
    
    void Connect(void)
    {
      HwgLinked<Rf32SwitchSetting> *theSwitch;
      for (theSwitch = First(); theSwitch; theSwitch = theSwitch->Next())
        theSwitch->Connect();
    }
};

extern ListOfRf32SwitchSettings operator +(const ListOfRf32SwitchSettings& list1, const ListOfRf32SwitchSettings& list2);


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ListOfRf32SwitchSettings
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class SwitchToSwitch
{
  public:

    SwitchToSwitch(Rf32CalFixtureSwitchPointer switch1, ListOfRf32SwitchSettings switch_setting, Rf32CalFixtureSwitchPointer switch2) : 
    _switch1(switch1), _switch_setting(switch_setting), _switch2(switch2)
    {
    }
    
    Rf32CalFixtureSwitchPointer Switch1()
    {
      return _switch1;
    }
    
    Rf32CalFixtureSwitchPointer Switch2()
    {
      return _switch2;
    }
    
    ListOfRf32SwitchSettings SwitchSetting()
    {
      return _switch_setting;
    }
    
  private:

    Rf32CalFixtureSwitchPointer _switch1;
    ListOfRf32SwitchSettings _switch_setting;
    Rf32CalFixtureSwitchPointer _switch2;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SwitchesToSwitches
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class SwitchesToSwitches : public HwgListOf<SwitchToSwitch>
{
  public:

    bool CanConnect(Rf32CalFixtureSwitchPointer switch1, Rf32CalFixtureSwitchPointer switch2)
    {
      HwgLinked<SwitchToSwitch> *item;
      for (item = First(); item; item = item->Next())
        if ((item->Switch1().Switch() == switch1.Switch()) && (item->Switch2().Switch() == switch2.Switch()))
          return true;
      return false;
    }

    bool Connect(Rf32CalFixtureSwitchPointer switch1, Rf32CalFixtureSwitchPointer switch2)
    {
      HwgLinked<SwitchToSwitch> *item;
      for (item = First(); item; item = item->Next())
        if ((item->Switch1().Switch() == switch1.Switch()) && (item->Switch2().Switch() == switch2.Switch()))
        {
          item->SwitchSetting().Connect();
          return true;
        }
      return false;
    }
};

#endif
