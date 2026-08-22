#ifndef PROCESSOR_H
#define PROCESSOR_H

extern int registerArray[256];
extern int pc;
extern int opcode;
extern int dest;
extern int src1;
extern int src2;

extern int end_of_simulation;
extern int vectorRegisterArray[32][8];



void reset();
void fetch();
void decode();
void execute();

#endif
