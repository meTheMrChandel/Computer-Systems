#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clear_data_byte() {
    FILE *file = fopen("data.byte", "w");
    if (!file) return;
    for (int i = 0; i < 4096; i += 4) {
        fprintf(file, "00 00 00 00\n");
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
    printf("        DEMONSTRATING EXTENDED INSTRUCTIONS       \n");
    printf("==================================================\n\n");

    // --- TEST 1: BITWISE AND ---
    printf("Case A: Testing Bitwise AND (test_and.txt)\n");
    clear_data_byte();
    system(".\\simulator.exe test_and.txt > nul");
    printf("-> Result (15 & 10) at address 0: %d (Expected: 10)\n", read_val_from_address(0));
    printf("-> Result (15 & 14) at address 4: %d (Expected: 14)\n\n", read_val_from_address(4));

    // --- TEST 2: BITWISE OR ---
    printf("Case B: Testing Bitwise OR (test_or.txt)\n");
    clear_data_byte();
    system(".\\simulator.exe test_or.txt > nul");
    printf("-> Result (12 | 5) at address 0: %d (Expected: 13)\n", read_val_from_address(0));
    printf("-> Result (12 | 2) at address 4: %d (Expected: 14)\n\n", read_val_from_address(4));

    // --- TEST 3: STACK PUSH / POP ---
    printf("Case C: Testing Stack PUSH/POP (test_stack.txt)\n");
    clear_data_byte();
    system(".\\simulator.exe test_stack.txt > nul");
    printf("-> Pop 1st (240) stored at address 0: %d (Expected: 240)\n", read_val_from_address(0));
    printf("-> Pop 2nd (123) stored at address 4: %d (Expected: 123)\n\n", read_val_from_address(4));

    // --- TEST 4: SUBROUTINE CALLS ---
    printf("Case D: Testing Subroutines BL/RET (test_subroutine.txt)\n");
    clear_data_byte();
    system(".\\simulator.exe test_subroutine.txt > nul");
    printf("-> Output at address 0: %d (Expected: 20)\n\n", read_val_from_address(0));

    printf("==================================================\n");
    return 0;
}
