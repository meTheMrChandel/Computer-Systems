#include <stdio.h>
#include "processor.h"
#include "memory.h"

int registerArray[256];

int pc;
int opcode;
int dest;
int src1;
int src2;

int end_of_simulation = 0;

void reset()
{
    for(int i = 0; i < 256; i++){

        registerArray[i] = 0;
    }

    pc = 0;

    printf("processor reset completed. \n");
} 

void fetch(){

    opcode = instruction[pc];
    dest = instruction[pc + 1];
    src1 = instruction[pc + 2];
    src2 = instruction[pc + 3];

    pc = pc + 4;

    printf("Fetch Operation done successfully: opcode = %d dest = %d, src1 = %d, src2 = %d\n",
    opcode, dest, src1, src2);
}

void decode(){
    // Nothing mentioned
}

void execute(){

    switch(opcode){

        case 0:
            end_of_simulation = 1;
            printf("Reached at end of simulation.\n");
            break;
        // Addition
        case 1:{
            registerArray[dest] = registerArray[src1] + registerArray[src2];
            printf("Add Operation: dest: %d, src1: %d, src2: %d\n", dest, src1, src2);
            break;
        }
        // Substration
        case 2:{
            registerArray[dest] = registerArray[src1] - registerArray[src2];

            printf("Subtation Operation: %d, %d\n", dest, registerArray[dest]);
            break;
        }

        // Multiplication
        case 3:{
            registerArray[dest] = registerArray[src1] * registerArray[src2];
            printf("Multiplication Operation: %d, %d\n", dest , registerArray[dest]);
            break;
        }
        
        // Divide
        case 4:{
            if(registerArray[src2] == 0){
                printf("Error: Division by zero.\n");
            }
            else{
                registerArray[dest] = registerArray[src1] / registerArray[src2];
                printf("Division Operation, %d, %d\n", dest, registerArray[dest]);
            }
            break;
        }
        
        //Read from memory

        case 5:{
            registerArray[dest] = data[src1];

            printf("Read ---> registerArray[%d] = data[%d] = %d\n",
            dest, src1, registerArray[dest]);

            break;
        }


        //Writting in memory
        case 6:
        {
            data[src1] = registerArray[dest];

            printf("Write to --->data[%d] = %d\n", src1, data[src1]);

            break;
        }
        
        // data movment

        case 7:{

            registerArray[dest] = src1;
            printf("Move to ----> Register[%d] = %d\n",
            dest, registerArray[dest]);
            break;

        }


        default:
            printf("Not valid opcode operation.\n");
            break;
    }
}