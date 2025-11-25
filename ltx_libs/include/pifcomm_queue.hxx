#ifndef PIFCOMM_QUEUE_HXX
#define PIFCOMM_QUEUE_HXX


class PIFCOMM_QUEUE
{
    private:

    void *Data[16]; // A set of data pointers
    unsigned int InputIndex;    // Index to the current insertion point
    unsigned int OutputIndex;   // Index to the current removal point

    public:

    PIFCOMM_QUEUE()
    {
        InputIndex = OutputIndex = 0;
    }

    int IsEmpty(void)
    {
        return (InputIndex == OutputIndex);
    }

    int IsFull(void)
    {
        return ( (InputIndex + 1)%16 == OutputIndex);
    }

    int Insert(void *InsertData)
    {
        if (IsFull())
            return -1;
        Data[InputIndex++] = InsertData;
        InputIndex %= 16;
        return 0;
    }

    int Push(void *PushData)   /* Put an element in at the end -- i.e. to come out next. */
    {
        if (IsFull())
            return -1;

        OutputIndex--;
        OutputIndex %= 16;

        Data[OutputIndex] = PushData;
        return 0;
    }
        

    void *Remove(void)
    {
        void *tmp;

        if (IsEmpty())
            return NULL;
        tmp = Data[OutputIndex++];
        OutputIndex %= 16;
        return tmp;
    }    
};
#endif
