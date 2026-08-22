#include <stdio.h>
#include "processor.h"
#include "memory.h"

int registerArray[256];
int vectorRegisterArray[32][8];

int pc;
int opcode;
int dest;
int src1;
int src2;

int end_of_simulation = 0;
int N = 0;
int Z = 0;
int C = 0;
int V = 0;

void reset()
{   
    for(int i = 0; i < 256; i++){
        registerArray[i] = 0;
    }

    for(int i = 0; i < 32; i++){
        for(int j = 0; j < 8; j++){
            vectorRegisterArray[i][j] = 0;
        }
    }

    pc = 0;
    end_of_simulation = 0; // Ensure simulation restarts correctly on reset
    N = 0;
    Z = 0;
    C = 0;
    V = 0;

    printf("processor reset completed. \n");
} 

void fetch(){
    opcode = instruction[pc];
    dest = instruction[pc + 1];
    src1 = instruction[pc + 2];
    src2 = instruction[pc + 3];

    pc = pc + 4;

    printf("Fetch Operation done successfully: pc = %d opcode = %d dest = %d, src1 = %d, src2 = %d\n",
    pc - 4, opcode, dest, src1, src2);
}

void decode(){
    // Nothing mentioned
}

void update_add_flags(int a, int b, int result)
{
    Z = (result == 0);
    N = (result < 0);

    // Carry flag for addition
    C = ((unsigned int)result < (unsigned int)a);

    // Overflow flag for addition
    V = (((a > 0) && (b > 0) && (result < 0)) ||
         ((a < 0) && (b < 0) && (result >= 0)));
}

void update_sub_flags(int a, int b, int result)
{
    Z = (result == 0);
    N = (result < 0);

    // Carry flag for subtraction: operand 1 is bigger than or equal to operand 2 (unsigned)
    C = ((unsigned int)a >= (unsigned int)b);

    // Overflow flag for subtraction
    V = (((a > 0) && (b < 0) && (result < 0)) ||
         ((a < 0) && (b > 0) && (result >= 0)));
}

void execute(){
    switch(opcode){

        case 0:
            end_of_simulation = 1;
            printf("Reached end of simulation.\n");
            break;

        // Addition
        case 1:
        {
            int a = registerArray[src1];
            int b = registerArray[src2];
            int result = a + b;

            registerArray[dest] = result;
            update_add_flags(a, b, result);

            printf("Add: x%d = x%d (%d) + x%d (%d) -> %d\n",
                dest, src1, a, src2, b, result);
            printf("Flags: N=%d Z=%d C=%d V=%d\n", N, Z, C, V);
            break;
        }

        // Subtraction
        case 2:
        {
            int a = registerArray[src1];
            int b = registerArray[src2];
            int result = a - b;

            registerArray[dest] = result;
            update_sub_flags(a, b, result);

            printf("Sub: x%d = x%d (%d) - x%d (%d) -> %d\n",
                dest, src1, a, src2, b, result);
            printf("Flags: N=%d Z=%d C=%d V=%d\n", N, Z, C, V);
            break;
        }

        // Multiplication
        case 3:
        {
            registerArray[dest] = registerArray[src1] * registerArray[src2];
            printf("Multiply: x%d = x%d (%d) * x%d (%d) -> %d\n", 
                dest, src1, registerArray[src1], src2, registerArray[src2], registerArray[dest]);
            break;
        }
        
        // Division
        case 4:
        {
            if(registerArray[src2] == 0){
                printf("Error: Division by zero.\n");
                end_of_simulation = 1;
            }
            else{
                registerArray[dest] = registerArray[src1] / registerArray[src2];
                printf("Divide: x%d = x%d (%d) / x%d (%d) -> %d\n", 
                    dest, src1, registerArray[src1], src2, registerArray[src2], registerArray[dest]);
            }
            break;
        }
        
        // Memory Read Variable: x1 = [x2]
        case 5:
        {
            int address = registerArray[src1];
            if(address < 0 || address > 4095) {
                printf("Error: Memory read address out of bounds: %d\n", address);
                end_of_simulation = 1;
                break;
            }

            unsigned int value = 0;
            value |= ((unsigned int)data[address]) << 24;
            value |= ((unsigned int)data[address + 1]) << 16;
            value |= ((unsigned int)data[address + 2]) << 8;
            value |= ((unsigned int)data[address + 3]);

            registerArray[dest] = (int)value;

            printf("Memory Read: x%d = [x%d] -> address[%d] = %d\n",
                   dest, src1, address, registerArray[dest]);
            break;
        }

        // Memory Write Variable: [x2] = x1
        case 6:
        {
            int address = registerArray[src1];
            if(address < 0 || address > 4095) {
                printf("Error: Memory write address out of bounds: %d\n", address);
                end_of_simulation = 1;
                break;
            }

            unsigned int value = (unsigned int)registerArray[dest];

            data[address]     = (value >> 24) & 0xFF;
            data[address + 1] = (value >> 16) & 0xFF;
            data[address + 2] = (value >> 8) & 0xFF;
            data[address + 3] = value & 0xFF;

            printf("Memory Write: [x%d] = x%d -> address[%d] = %d\n",
                   src1, dest, address, registerArray[dest]);
            break;
        }

        // Data Movement Variable: x1 = x2
        case 7:
        {
            registerArray[dest] = registerArray[src1];
            printf("Move Register: x%d = x%d (%d)\n",
                   dest, src1, registerArray[dest]);
            break;
        }

        // Compare
        case 8:
        {
            int a = registerArray[src1];
            int b = registerArray[src2];
            int result = a - b;

            update_sub_flags(a, b, result);

            printf("Compare: x%d (%d) - x%d (%d)\n", src1, a, src2, b);
            printf("Flags: N=%d Z=%d C=%d V=%d\n", N, Z, C, V);
            break;
        }
            
        // Add Constant
        case 9:
        {
            int a = registerArray[src1];
            int b = (signed char)src2; // Sign extension
            int result = a + b;

            registerArray[dest] = result;
            update_add_flags(a, b, result);

            printf("Add Constant: x%d = x%d (%d) + %d -> %d\n",
                dest, src1, a, b, result);
            printf("Flags: N=%d Z=%d C=%d V=%d\n", N, Z, C, V);
            break;
        }
        
        // Subtract Constant
        case 10:
        {
            int a = registerArray[src1];
            int b = (signed char)src2; // Sign extension
            int result = a - b;

            registerArray[dest] = result;
            update_sub_flags(a, b, result);

            printf("Sub Constant: x%d = x%d (%d) - %d -> %d\n",
                dest, src1, a, b, result);
            printf("Flags: N=%d Z=%d C=%d V=%d\n", N, Z, C, V);
            break;
        }
        
        // Multiply Constant
        case 11:
        {
            registerArray[dest] = registerArray[src1] * (signed char)src2;
            printf("Multiply Constant: x%d = x%d (%d) * %d -> %d\n",
                dest, src1, registerArray[src1], (signed char)src2, registerArray[dest]);
            break;
        }

        // Divide Constant
        case 12:
        {
            int b = (signed char)src2;
            if(b == 0)
            {
                printf("Error: Division by zero\n");
                end_of_simulation = 1;
            }
            else
            {
                registerArray[dest] = registerArray[src1] / b;
                printf("Divide Constant: x%d = x%d (%d) / %d -> %d\n",
                    dest, src1, registerArray[src1], b, registerArray[dest]);
            }
            break;
        }

        // Memory Read Constant: x1 = [10]
        case 13:
        {
            int address = src1;
            if(address < 0 || address > 4095) {
                printf("Error: Memory read address out of bounds: %d\n", address);
                end_of_simulation = 1;
                break;
            }

            unsigned int value = 0;
            value |= ((unsigned int)data[address]) << 24;
            value |= ((unsigned int)data[address + 1]) << 16;
            value |= ((unsigned int)data[address + 2]) << 8;
            value |= ((unsigned int)data[address + 3]);

            registerArray[dest] = (int)value;

            printf("Memory Read Constant: x%d = [%d] -> %d\n",
                   dest, address, registerArray[dest]);
            break;
        }

        // Memory Write Constant: [10] = x1
        case 14:
        {
            int address = src1;
            if(address < 0 || address > 4095) {
                printf("Error: Memory write address out of bounds: %d\n", address);
                end_of_simulation = 1;
                break;
            }

            unsigned int value = (unsigned int)registerArray[dest];

            data[address]     = (value >> 24) & 0xFF;
            data[address + 1] = (value >> 16) & 0xFF;
            data[address + 2] = (value >> 8) & 0xFF;
            data[address + 3] = value & 0xFF;

            printf("Memory Write Constant: [%d] = x%d -> address[%d] = %d\n",
                   address, dest, address, registerArray[dest]);
            break;
        }

        // Data Movement Constant: x1 = 10
        case 15:
        {
            registerArray[dest] = (signed char)src1;
            printf("Move Constant: x%d = %d\n",
                   dest, registerArray[dest]);
            break;
        }

        // BEQ
        case 16:
        {
            int offset = (signed char)src2;
            if(Z == 1)
            {
                pc = (pc - 4) + offset * 4;
                printf("BEQ: Zero flag is set. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BEQ: Zero flag is not set. No branch.\n");
            }
            break;
        }

        // BNE
        case 17:
        {
            int offset = (signed char)src2;
            if(Z == 0)
            {
                pc = (pc - 4) + offset * 4;
                printf("BNE: Zero flag is clear. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BNE: Zero flag is set. No branch.\n");
            }
            break;
        }

        // BCS
        case 18:
        {
            int offset = (signed char)src2;
            if(C == 1)
            {
                pc = (pc - 4) + offset * 4;
                printf("BCS: Carry flag is set. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BCS: Carry flag is clear. No branch.\n");
            }
            break;
        }

        // BCC
        case 19:
        {
            int offset = (signed char)src2;
            if(C == 0)
            {
                pc = (pc - 4) + offset * 4;
                printf("BCC: Carry flag is clear. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BCC: Carry flag is set. No branch.\n");
            }
            break;
        }

        // BMI
        case 20:
        {
            int offset = (signed char)src2;
            if(N == 1)
            {
                pc = (pc - 4) + offset * 4;
                printf("BMI: Negative flag is set. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BMI: Negative flag is clear. No branch.\n");
            }
            break;
        }

        // BPL
        case 21:
        {
            int offset = (signed char)src2;
            if(N == 0)
            {
                pc = (pc - 4) + offset * 4;
                printf("BPL: Negative flag is clear. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BPL: Negative flag is set. No branch.\n");
            }
            break;
        }

        // BVS
        case 22:
        {
            int offset = (signed char)src2;
            if(V == 1)
            {
                pc = (pc - 4) + offset * 4;
                printf("BVS: Overflow flag is set. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BVS: Overflow flag is clear. No branch.\n");
            }
            break;
        }

        // BVC
        case 23:
        {
            int offset = (signed char)src2;
            if(V == 0)
            {
                pc = (pc - 4) + offset * 4;
                printf("BVC: Overflow flag is clear. Branching by offset %d\n", offset);
            }
            else
            {
                printf("BVC: Overflow flag is set. No branch.\n");
            }
            break;
        }

        // BHI
        case 24:
        {
            int offset = (signed char)src2;
            if(C == 1 && Z == 0)
            {
                pc = (pc - 4) + offset * 4;
                printf("BHI: Branching by offset %d\n", offset);
            }
            else
            {
                printf("BHI: No branch.\n");
            }
            break;
        }

        // BLS
        case 25:
        {
            int offset = (signed char)src2;
            if(C == 0 || Z == 1)
            {
                pc = (pc - 4) + offset * 4;
                printf("BLS: Branching by offset %d\n", offset);
            }
            else
            {
                printf("BLS: No branch.\n");
            }
            break;
        }

        // BGE
        case 26:
        {
            int offset = (signed char)src2;
            if(N == V)
            {
                pc = (pc - 4) + offset * 4;
                printf("BGE: Branching by offset %d\n", offset);
            }
            else
            {
                printf("BGE: No branch.\n");
            }
            break;
        }

        // BLT
        case 27:
        {
            int offset = (signed char)src2;
            if(N != V)
            {
                pc = (pc - 4) + offset * 4;
                printf("BLT: Branching by offset %d\n", offset);
            }
            else
            {
                printf("BLT: No branch.\n");
            }
            break;
        }

        // BGT
        case 28:
        {
            int offset = (signed char)src2;
            if(Z == 0 && N == V)
            {
                pc = (pc - 4) + offset * 4;
                printf("BGT: Branching by offset %d\n", offset);
            }
            else
            {
                printf("BGT: No branch.\n");
            }
            break;
        }

        // BLE
        case 29:
        {
            int offset = (signed char)src2;
            if(Z == 1 || N != V)
            {
                pc = (pc - 4) + offset * 4;
                printf("BLE: Branching by offset %d\n", offset);
            }
            else
            {
                printf("BLE: No branch.\n");
            }
            break;
        }

        // BAL
        case 30:
        {
            int offset = (signed char)src2;
            pc = (pc - 4) + offset * 4;
            printf("BAL: Branching by offset %d\n", offset);
            break;
        }

        // Vector Add
        case 0x21:
        {
            int is_src2_scalar = (src1 & 0x80) != 0;
            int actual_src1 = src1 & 0x7F;
            if (is_src2_scalar) {
                int scalar_val = registerArray[src2];
                for(int i = 0; i < 8; i++) {
                    vectorRegisterArray[dest][i] = vectorRegisterArray[actual_src1][i] + scalar_val;
                }
                printf("Vector Add Scalar: v%d = v%d + x%d (%d)\n", dest, actual_src1, src2, scalar_val);
            } else {
                for(int i = 0; i < 8; i++) {
                    vectorRegisterArray[dest][i] = vectorRegisterArray[actual_src1][i] + vectorRegisterArray[src2][i];
                }
                printf("Vector Add Vector: v%d = v%d + v%d\n", dest, actual_src1, src2);
            }
            break;
        }

        case 0x29:
        {
            int val = (signed char)src2;
            for(int i = 0; i < 8; i++) {
                vectorRegisterArray[dest][i] = vectorRegisterArray[src1][i] + val;
            }
            printf("Vector Add Constant: v%d = v%d + %d\n", dest, src1, val);
            break;
        }

        // Vector Subtract
        case 0x22:
        {
            int is_src2_scalar = (src1 & 0x80) != 0;
            int actual_src1 = src1 & 0x7F;
            if (is_src2_scalar) {
                int scalar_val = registerArray[src2];
                for(int i = 0; i < 8; i++) {
                    vectorRegisterArray[dest][i] = vectorRegisterArray[actual_src1][i] - scalar_val;
                }
                printf("Vector Sub Scalar: v%d = v%d - x%d (%d)\n", dest, actual_src1, src2, scalar_val);
            } else {
                for(int i = 0; i < 8; i++) {
                    vectorRegisterArray[dest][i] = vectorRegisterArray[actual_src1][i] - vectorRegisterArray[src2][i];
                }
                printf("Vector Sub Vector: v%d = v%d - v%d\n", dest, actual_src1, src2);
            }
            break;
        }

        case 0x2A:
        {
            int val = (signed char)src2;
            for(int i = 0; i < 8; i++) {
                vectorRegisterArray[dest][i] = vectorRegisterArray[src1][i] - val;
            }
            printf("Vector Sub Constant: v%d = v%d - %d\n", dest, src1, val);
            break;
        }

        // Vector Multiply
        case 0x23:
        {
            int is_src2_scalar = (src1 & 0x80) != 0;
            int actual_src1 = src1 & 0x7F;
            if (is_src2_scalar) {
                int scalar_val = registerArray[src2];
                for(int i = 0; i < 8; i++) {
                    vectorRegisterArray[dest][i] = vectorRegisterArray[actual_src1][i] * scalar_val;
                }
                printf("Vector Mul Scalar: v%d = v%d * x%d (%d)\n", dest, actual_src1, src2, scalar_val);
            } else {
                for(int i = 0; i < 8; i++) {
                    vectorRegisterArray[dest][i] = vectorRegisterArray[actual_src1][i] * vectorRegisterArray[src2][i];
                }
                printf("Vector Mul Vector: v%d = v%d * v%d\n", dest, actual_src1, src2);
            }
            break;
        }

        case 0x2B:
        {
            int val = (signed char)src2;
            for(int i = 0; i < 8; i++) {
                vectorRegisterArray[dest][i] = vectorRegisterArray[src1][i] * val;
            }
            printf("Vector Mul Constant: v%d = v%d * %d\n", dest, src1, val);
            break;
        }

        // Vector Memory Read Variable
        case 0x25:
        {
            int address = registerArray[src1];
            printf("Vector Memory Read Variable: v%d = [x%d] (start address = %d)\n", dest, src1, address);
            for(int i = 0; i < 8; i++) {
                int curr_address = address + i * 4;
                if(curr_address < 0 || curr_address > 4095 - 3) {
                    printf("Error: Vector Memory read address out of bounds: %d\n", curr_address);
                    end_of_simulation = 1;
                    break;
                }
                unsigned int value = 0;
                value |= ((unsigned int)data[curr_address]) << 24;
                value |= ((unsigned int)data[curr_address + 1]) << 16;
                value |= ((unsigned int)data[curr_address + 2]) << 8;
                value |= ((unsigned int)data[curr_address + 3]);
                vectorRegisterArray[dest][i] = (int)value;
            }
            registerArray[src1] = address + 32;
            break;
        }

        // Vector Memory Read Constant
        case 0x2C:
        {
            int address = src1;
            printf("Vector Memory Read Constant: v%d = [%d]\n", dest, address);
            for(int i = 0; i < 8; i++) {
                int curr_address = address + i * 4;
                if(curr_address < 0 || curr_address > 4095 - 3) {
                    printf("Error: Vector Memory read address out of bounds: %d\n", curr_address);
                    end_of_simulation = 1;
                    break;
                }
                unsigned int value = 0;
                value |= ((unsigned int)data[curr_address]) << 24;
                value |= ((unsigned int)data[curr_address + 1]) << 16;
                value |= ((unsigned int)data[curr_address + 2]) << 8;
                value |= ((unsigned int)data[curr_address + 3]);
                vectorRegisterArray[dest][i] = (int)value;
            }
            break;
        }

        // Vector Memory Write Variable
        case 0x26:
        {
            int address = registerArray[src1];
            printf("Vector Memory Write Variable: [x%d] = v%d (start address = %d)\n", src1, dest, address);
            for(int i = 0; i < 8; i++) {
                int curr_address = address + i * 4;
                if(curr_address < 0 || curr_address > 4095 - 3) {
                    printf("Error: Vector Memory write address out of bounds: %d\n", curr_address);
                    end_of_simulation = 1;
                    break;
                }
                unsigned int value = (unsigned int)vectorRegisterArray[dest][i];
                data[curr_address]     = (value >> 24) & 0xFF;
                data[curr_address + 1] = (value >> 16) & 0xFF;
                data[curr_address + 2] = (value >> 8) & 0xFF;
                data[curr_address + 3] = value & 0xFF;
            }
            registerArray[src1] = address + 32;
            break;
        }

        // Vector Memory Write Constant
        case 0x2E:
        {
            int address = src1;
            printf("Vector Memory Write Constant: [%d] = v%d\n", address, dest);
            for(int i = 0; i < 8; i++) {
                int curr_address = address + i * 4;
                if(curr_address < 0 || curr_address > 4095 - 3) {
                    printf("Error: Vector Memory write address out of bounds: %d\n", curr_address);
                    end_of_simulation = 1;
                    break;
                }
                unsigned int value = (unsigned int)vectorRegisterArray[dest][i];
                data[curr_address]     = (value >> 24) & 0xFF;
                data[curr_address + 1] = (value >> 16) & 0xFF;
                data[curr_address + 2] = (value >> 8) & 0xFF;
                data[curr_address + 3] = value & 0xFF;
            }
            break;
        }

        default:
            printf("Not valid opcode operation: %d\n", opcode);
            break;
    }
}