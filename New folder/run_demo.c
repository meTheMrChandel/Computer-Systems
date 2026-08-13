#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void write_data_byte(int val0, int val4) {
    FILE *file = fopen("data.byte", "w");
    if (!file) return;
    for (int i = 0; i < 4096; i += 4) {
        int out0 = 0, out1 = 0, out2 = 0, out3 = 0;
        if (i == 0) {
            out3 = val0 & 0xFF;
            out2 = (val0 >> 8) & 0xFF;
            out1 = (val0 >> 16) & 0xFF;
            out0 = (val0 >> 24) & 0xFF;
        } else if (i == 4) {
            out3 = val4 & 0xFF;
            out2 = (val4 >> 8) & 0xFF;
            out1 = (val4 >> 16) & 0xFF;
            out0 = (val4 >> 24) & 0xFF;
        }
        fprintf(file, "%02X %02X %02X %02X\n", out0, out1, out2, out3);
    }
    fclose(file);
}

int read_val_from_address(int address) {
    FILE *file = fopen("data.byte", "r");
    if (!file) return -1;
    unsigned int val;
    int current_byte = 0;
    unsigned char bytes[4096];
    memset(bytes, 0, sizeof(bytes));
    while (fscanf(file, "%x", &val) == 1 && current_byte < 4096) {
        bytes[current_byte++] = (unsigned char)val;
    }
    fclose(file);
    unsigned int out = ((unsigned int)bytes[address] << 24) |
                       ((unsigned int)bytes[address+1] << 16) |
                       ((unsigned int)bytes[address+2] << 8) |
                       bytes[address+3];
    return (int)out;
}

int main() {
    printf("==================================================\n");
    printf("        DEMONSTRATING IF-ELSE & LOOP FLOWS        \n");
    printf("==================================================\n\n");

    // --- TEST 1: IF-ELSE (EQUAL) ---
    printf("Case A: Testing If-Else with equal inputs (5 and 5)\n");
    write_data_byte(5, 5);
    system(".\\simulator.exe test_if_else.txt > nul");
    int res = read_val_from_address(8);
    printf("-> Result stored at address 8: %d (Expected: 100)\n\n", res);

    // --- TEST 2: IF-ELSE (NOT EQUAL) ---
    printf("Case B: Testing If-Else with non-equal inputs (5 and 10)\n");
    write_data_byte(5, 10);
    system(".\\simulator.exe test_if_else.txt > nul");
    res = read_val_from_address(8);
    printf("-> Result stored at address 8: %d (Expected: 200)\n\n", res);

    // --- TEST 3: LOOP (SUM 1 to N) ---
    int N = 5;
    printf("Case C: Testing Loop (Sum from 1 to %d)\n", N);
    write_data_byte(N, 0);
    system(".\\simulator.exe test_loop.txt > nul");
    res = read_val_from_address(4);
    printf("-> Sum stored at address 4: %d (Expected: 15)\n\n", res);

    printf("==================================================\n");
    return 0;
}
