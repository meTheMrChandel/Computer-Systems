#ifndef MEMORY_H
#define MEMORY_H

extern unsigned char instruction[256];
extern unsigned char data[4096];

void initialize();
void finalize();

#endif