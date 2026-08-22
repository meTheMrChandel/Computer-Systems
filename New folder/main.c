#include <stdio.h>
#include <stdlib.h>
#include "memory.h"
#include "processor.h"
#include "compiler.h"

void setup_test_data(int test) {
    // Clear data memory first
    for (int i = 0; i < 4096; i++) {
        data[i] = 0;
    }

    if (test == 1) {
        printf("Setting up data.byte for Test 1 (Fixed Sum)...\n");
    } else if (test == 2) {
        printf("Setting up data.byte for Test 2: Complex Multiplication (3+4i) * (5+2i)...\n");
        data[3] = 3;  // a1
        data[7] = 4;  // b1
        data[11] = 5; // a2
        data[15] = 2; // b2
    } else if (test == 3) {
        printf("Setting up data.byte for Test 3: 3x3 Determinant (Identity Matrix)...\n");
        data[3] = 1;  // m00
        data[19] = 1; // m11
        data[35] = 1; // m22
    } else if (test == 4) {
        printf("Setting up data.byte for Test 4: Vector Array Add (N=16)...\n");
        data[3] = 16;  // N
        // Array A starts at index 4 (address 16..67)
        for (int i = 0; i < 16; i++) {
            int val = i + 1;
            int addr = 4 + i * 4;
            data[addr]     = (val >> 24) & 0xFF;
            data[addr + 1] = (val >> 16) & 0xFF;
            data[addr + 2] = (val >> 8) & 0xFF;
            data[addr + 3] = val & 0xFF;
        }
        // Array B starts at index 68 (address 68..131)
        for (int i = 0; i < 16; i++) {
            int val = (i + 1) * 10;
            int addr = 68 + i * 4;
            data[addr]     = (val >> 24) & 0xFF;
            data[addr + 1] = (val >> 16) & 0xFF;
            data[addr + 2] = (val >> 8) & 0xFF;
            data[addr + 3] = val & 0xFF;
        }
    } else if (test == 5) {
        printf("Setting up data.byte for Test 5: Vector FIR Filter (N=16)...\n");
        data[3] = 16;  // N
        // Weights (address 4..35)
        int weights[8] = {1, 2, 3, 4, 1, 2, 3, 4};
        for (int i = 0; i < 8; i++) {
            int addr = 4 + i * 4;
            data[addr]     = (weights[i] >> 24) & 0xFF;
            data[addr + 1] = (weights[i] >> 16) & 0xFF;
            data[addr + 2] = (weights[i] >> 8) & 0xFF;
            data[addr + 3] = weights[i] & 0xFF;
        }
        // Input array starts at address 36 (address 36..99)
        for (int i = 0; i < 16; i++) {
            int val = i + 1;
            int addr = 36 + i * 4;
            data[addr]     = (val >> 24) & 0xFF;
            data[addr + 1] = (val >> 16) & 0xFF;
            data[addr + 2] = (val >> 8) & 0xFF;
            data[addr + 3] = val & 0xFF;
        }
    }

    // Write initial data.byte to disk so initialize() can load it
    FILE *file = fopen("data.byte", "w");
    if (file) {
        for (int i = 0; i < 4096; i += 4) {
            fprintf(file, "%02X %02X %02X %02X\n", data[i], data[i+1], data[i+2], data[i+3]);
        }
        fclose(file);
    }
}

int main(int argc, char **argv){
    const char *input_filename = NULL;
    int test_choice = 0;

    if(argc > 1){
        input_filename = argv[1];
    } else {
        printf("\n==================================================\n");
        printf("           CS527 Mini-Computer Simulator          \n");
        printf("==================================================\n");
        printf("Select what you want to do:\n");
        printf("1. Run Test 1: Sum of N numbers (fixed at compile time)\n");
        printf("2. Run Test 2: Multiply two complex numbers\n");
        printf("3. Run Test 3: Find determinant of 3x3 matrix\n");
        printf("4. Run Test 4: Vector Array Add (N given at run time)\n");
        printf("5. Run Test 5: Vector FIR Filter response\n");
        printf("6. Run custom assembly file (input.txt)\n");
        printf("7. Exit\n");
        printf("Enter choice (1-7): ");
        if (scanf("%d", &test_choice) != 1) {
            printf("Invalid input. Exiting.\n");
            return 1;
        }

        switch (test_choice) {
            case 1:
                input_filename = "sum_fixed.txt";
                setup_test_data(1);
                break;
            case 2:
                input_filename = "complex_mul.txt";
                setup_test_data(2);
                break;
            case 3:
                input_filename = "det3x3.txt";
                setup_test_data(3);
                break;
            case 4:
                input_filename = "sum_runtime.txt";
                setup_test_data(4);
                break;
            case 5:
                input_filename = "fir_filter.txt";
                setup_test_data(5);
                break;
            case 6:
                input_filename = "input.txt";
                break;
            case 7:
                printf("Exiting simulator.\n");
                return 0;
            default:
                printf("Invalid choice. Exiting.\n");
                return 1;
        }
    }

    compile(input_filename);
    initialize();
    reset();

    while(!end_of_simulation){
        fetch();
        decode();
        execute();
    }

    finalize();

    // Nicely print output values to screen based on the chosen test case
    if (test_choice >= 1 && test_choice <= 5) {
        printf("\n==================================================\n");
        printf("                 Execution Result                  \n");
        printf("==================================================\n");
        if (test_choice == 1) {
            unsigned int val = ((unsigned int)data[0] << 24) | ((unsigned int)data[1] << 16) | ((unsigned int)data[2] << 8) | data[3];
            printf("Sum stored at address 0: %d\n", (int)val);
        } else if (test_choice == 2) {
            unsigned int real_val = ((unsigned int)data[16] << 24) | ((unsigned int)data[17] << 16) | ((unsigned int)data[18] << 8) | data[19];
            unsigned int imag_val = ((unsigned int)data[20] << 24) | ((unsigned int)data[21] << 16) | ((unsigned int)data[22] << 8) | data[23];
            printf("Real Part stored at address 16: %d\n", (int)real_val);
            printf("Imaginary Part stored at address 20: %d\n", (int)imag_val);
            printf("Complex Output: %d + %di\n", (int)real_val, (int)imag_val);
        } else if (test_choice == 3) {
            unsigned int val = ((unsigned int)data[36] << 24) | ((unsigned int)data[37] << 16) | ((unsigned int)data[38] << 8) | data[39];
            printf("Determinant stored at address 36: %d\n", (int)val);
        } else if (test_choice == 4) {
            printf("Vector Array Add Result (starting at address 132):\n");
            for (int i = 0; i < 16; i++) {
                int addr = 132 + i * 4;
                unsigned int val = ((unsigned int)data[addr] << 24) | ((unsigned int)data[addr+1] << 16) | ((unsigned int)data[addr+2] << 8) | data[addr+3];
                printf("Result[%d] (addr %d): %d\n", i, addr, (int)val);
            }
        } else if (test_choice == 5) {
            printf("Vector FIR Filter Result (starting at address 256):\n");
            for (int i = 0; i < 8; i++) {
                int addr = 256 + i * 4;
                unsigned int val = ((unsigned int)data[addr] << 24) | ((unsigned int)data[addr+1] << 16) | ((unsigned int)data[addr+2] << 8) | data[addr+3];
                printf("Output[%d] (addr %d): %d\n", i, addr, (int)val);
            }
        }
        printf("==================================================\n\n");
    }

    return 0;
}