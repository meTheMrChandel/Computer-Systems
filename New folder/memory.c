#include <stdio.h>
#include <stdlib.h>
#include "memory.h"

unsigned char instruction[256];
unsigned char data[4096];

void initialize()
{
    FILE *file;
    unsigned int value; // Changed to unsigned int to parse hex correctly
    int i = 0;

    /* Clear memory */
    for(int j = 0; j < 256; j++)
    {
        instruction[j] = 0;
    }

    for(int j = 0; j < 4096; j++)
    {
        data[j] = 0;
    }

    /* Load program.byte */
    file = fopen("program.byte", "r");

    if(file == NULL)
    {
        printf("No program.byte file found\n");
        return;
    }

    while(fscanf(file, "%x", &value) == 1 && i < 256)
    {
        if(value > 255)
        {
            printf("Invalid instruction byte: %02X at index %d\n", value, i);
            fclose(file);
            return;
        }

        instruction[i] = (unsigned char)value;
        i++;
    }

    fclose(file);

    printf("Program loaded successfully (%d bytes)\n", i);


    /* Load data.byte */
    file = fopen("data.byte", "r");

    if(file == NULL)
    {
        printf("No data.byte file found\n");
        return;
    }

    i = 0;

    while(fscanf(file, "%x", &value) == 1 && i < 4096)
    {
        if(value > 255)
        {
            printf("Invalid data byte: %02X at index %d\n", value, i);
            fclose(file);
            return;
        }

        data[i] = (unsigned char)value;
        i++;
    }

    fclose(file);

    printf("Initialized the memory (%d bytes)\n", i);
}


void finalize()
{
    FILE *file;

    file = fopen("data.byte", "w");

    if(file == NULL)
    {
        printf("Unable to open data.byte file\n");
        return;
    }

    /*
       Data memory is byte addressable.
       Four bytes are written on each line in hexadecimal.
    */

    for(int i = 0; i < 4096; i += 4)
    {
        fprintf(file,
                "%02X %02X %02X %02X\n",
                data[i],
                data[i + 1],
                data[i + 2],
                data[i + 3]);
    }

    fclose(file);

    printf("Saved to Memory (hex format).\n");
}