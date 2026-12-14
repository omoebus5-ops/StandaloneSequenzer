#ifndef SYSEX_H
#define SYSEX_H

static unsigned char SysexPuffer[1024];
static unsigned char SysexFlag = 0;
//static unsigned char SysexSchreibpuffer[10000];
static unsigned int  SysexSchreibindex = 0, SysexLeseindex = 0;

#endif /* SYSEX_H */
