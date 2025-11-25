/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#define GETREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
#define GETADDR(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetRegAddr ((address));

int SearchPart(FILE *File,char apnStr[20],char abrStr[4],int *epnInt,int *ebrInt);

#ifndef WIN32
DRIVER_API void Inventory();
#endif