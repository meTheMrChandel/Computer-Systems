#include<stdio.h>
#include<string.h>
#include"compiler.h"

void compile()
{
    FILE *inputfile;
    FILE *programfile;

    char line[100];

    inputfile = fopen("input.txt", "r");
    if(inputfile == NULL){
        printf("Not able to open the input file\n");
    }
    programfile = fopen("program.byte", "w");
    if(programfile == NULL){
        // means file is not created
       printf("Not able to open the program.byte file\n");
       fclose(inputfile);
       return;
    }

    while(fgets(line, sizeof(line), inputfile)){
        line[strcspn(line,"\n")] = '\0';

        if(strncmp(line, "Read", 4) == 0){
            int reg;
            int address;

            sscanf(line, "Read x%d,%d", &reg, &address);

            fprintf(programfile, "5 %d %d 0\n", reg, address);

            // printf("Compiled: Read x%d,%d -> 5 %d %d 0\n",reg, address,reg,address);
        }

        else if(strncmp(line, "Write", 5) == 0){
            int reg;
            int address;

            sscanf(line, "Write x%d,%d", &reg, &address);

            fprintf(programfile, "6 %d %d 0\n", reg, address);

            printf("Compiled: Write x%d,%d -> 6 %d %d 0\n",reg,address,reg,address);
        }
        else if(strchr(line, '+')){
            int dest;
            int src1;
            int src2;

            sscanf(line, "x%d = x%d + x%d", &dest, &src1, &src2);

            fprintf(programfile, "1 %d %d %d\n",dest,src1,src2);
           
            
        }
        else if(strchr(line, '-'))
        {
            // subtracton operation
            int dest, src1, src2;

            sscanf(line,"x%d = x%d - x%d",&dest,&src1,&src2);

            fprintf(programfile,"2 %d %d %d\n",dest,src1,src2);

           
        }
        else if(strchr(line, '*'))
        {
           int dest, src1, src2;

           sscanf(line,"x%d=x%d*x%d",&dest,&src1,&src2);

           fprintf(programfile,"3 %d %d %d\n",dest,src1,src2);

        }
        else if(strchr(line, '/'))
        {
          int dest, src1, src2;

          sscanf(line,"x%d = x%d / x%d",&dest,&src1,&src2);

          fprintf(programfile,"4 %d %d %d\n",dest,src1,src2);

        }
        else if(strchr(line, '='))
        {
            int dest;
            int value;

            sscanf(line,"x%d = %d",&dest,&value);

            fprintf(programfile,"7 %d %d 0\n",dest,value);


        }
        else
        {
        printf("Unknown Instruction\n");
        }
    } 

    fclose(inputfile);
    fclose(programfile);
}