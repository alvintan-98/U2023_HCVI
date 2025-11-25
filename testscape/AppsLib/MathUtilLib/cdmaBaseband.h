/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef CDMA_BASEBAND_H
#define CDMA_BASEBAND_H
void defineLongCodeTapsIS95 (int *longCodeTaps);
void definePilotTapsIS95 (int *pilotTapsI, int *pilotTapsQ);
void defineTxFilterMask_IS95 (double *hk);
void defineTxFilterMask_IS95 (float *hk);

#endif
