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
        printf("Setting up data.byte for Test 4: Runtime Sum (N=3, array=[5,12,8])...\n");
        data[3] = 3;  // N
        data[7] = 5;
        data[11] = 12;
        data[15] = 8;
    } else if (test == 5) {
        printf("Setting up data.byte for Test 5: FIR Filter (N=5, array=[2,3,5,7,11])...\n");
        data[3] = 5;  // N
        data[7] = 2;
        data[11] = 3;
        data[15] = 5;
        data[19] = 7;
        data[23] = 11;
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
        printf("4. Run Test 4: Sum of N numbers (N given at run time)\n");
        printf("5. Run Test 5: FIR Filter response\n");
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
    // if (test_choice >= 1 && test_choice <= 5) {
    //     printf("\n==================================================\n");
    //     printf("                 Execution Result                  \n");
    //     printf("==================================================\n");
    //     if (test_choice == 1) {
    //         unsigned int val = ((unsigned int)data[0] << 24) | ((unsigned int)data[1] << 16) | ((unsigned int)data[2] << 8) | data[3];
    //         printf("Sum stored at address 0: %d\n", (int)val);
    //     } else if (test_choice == 2) {
    //         unsigned int real_val = ((unsigned int)data[16] << 24) | ((unsigned int)data[17] << 16) | ((unsigned int)data[18] << 8) | data[19];
    //         unsigned int imag_val = ((unsigned int)data[20] << 24) | ((unsigned int)data[21] << 16) | ((unsigned int)data[22] << 8) | data[23];
    //         printf("Real Part stored at address 16: %d\n", (int)real_val);
    //         printf("Imaginary Part stored at address 20: %d\n", (int)imag_val);
    //         printf("Complex Output: %d + %di\n", (int)real_val, (int)imag_val);
    //     } else if (test_choice == 3) {
    //         unsigned int val = ((unsigned int)data[36] << 24) | ((unsigned int)data[37] << 16) | ((unsigned int)data[38] << 8) | data[39];
    //         printf("Determinant stored at address 36: %d\n", (int)val);
    //     } else if (test_choice == 4) {
    //         unsigned int val = ((unsigned int)data[16] << 24) | ((unsigned int)data[17] << 16) | ((unsigned int)data[18] << 8) | data[19];
    //         printf("Sum of array elements stored at address 16: %d\n", (int)val);
    //     } else if (test_choice == 5) {
    //         unsigned int y2 = ((unsigned int)data[24] << 24) | ((unsigned int)data[25] << 16) | ((unsigned int)data[26] << 8) | data[27];
    //         unsigned int y3 = ((unsigned int)data[28] << 24) | ((unsigned int)data[29] << 16) | ((unsigned int)data[30] << 8) | data[31];
    //         unsigned int y4 = ((unsigned int)data[32] << 24) | ((unsigned int)data[33] << 16) | ((unsigned int)data[34] << 8) | data[35];
    //         printf("FIR Outputs starting at address 24 (0x18):\n");
    //         printf("y[2] (addr 24): %d\n", (int)y2);
    //         printf("y[3] (addr 28): %d\n", (int)y3);
    //         printf("y[4] (addr 32): %d\n", (int)y4);
    //     }
    //     printf("==================================================\n\n");
    // }

    return 0;
}