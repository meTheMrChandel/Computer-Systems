#include<stdio.h>
#include "memory.h"
#include<stdlib.h>
unsigned char instruction[256];
unsigned char data[256];

void initialize(){
    FILE *file;
    int i = 0;
    int value;

    file = fopen("program.byte","r");

    if(file == NULL){
        printf("No program.byte file found");
        return;
    }

    while(fscanf(file, "%d", &value) == 1 && i < 256){
        instruction[i] = (unsigned char)value;
        i++;
    }

    fclose(file);

    printf("Program loaded sucessfully\n");

    i = 0;
    file = fopen("data.byte", "r");

    if(file == NULL){
        printf("Not able to open data file");
        return;
    }

    while(fscanf(file, "%d", &value) == 1 && i < 256){
    if(value < 0){
        printf("Negative values are not allowed range is from 0 to 255");
        exit(0);
    }
    data[i] = (unsigned char)value;
    i++;
    }
 
    fclose(file);5

    printf("initialised the memory\n");

}

void finalize(){

    FILE *datafile;

    datafile = fopen("data.byte", "w");

    if(datafile == NULL){
        printf("Not able to open data.byte file \n");
        return;
    }

    for(int i = 0; i < 256; i++){

        fprintf(datafile, "%d\n", data[i]);
    }

    fclose(datafile);

    printf("Saved to Memory. \n");

}
