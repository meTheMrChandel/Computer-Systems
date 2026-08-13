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
int N = 0;
int Z = 0;
int C = 0;
int V = 0;

void reset()
{   
    for(int i = 0; i < 256; i++){
        registerArray[i] = 0;
    }

    registerArray[255] = 4092; // Initialize SP to top of memory
    pc = 0;
    end_of_simulation = 0; // Ensure simulation restarts correctly on reset
    N = 0;
    Z = 0;
    C = 0;
    V = 0;

    printf("processor reset completed (SP initialized to 4092). \n");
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
            int b = src2; // Constants are 0 to 255 unsigned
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
            int b = src2; // Constants are 0 to 255 unsigned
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
            registerArray[dest] = registerArray[src1] * src2;
            printf("Multiply Constant: x%d = x%d (%d) * %d -> %d\n",
                dest, src1, registerArray[src1], src2, registerArray[dest]);
            break;
        }

        // Divide Constant
        case 12:
        {
            int b = src2;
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
            registerArray[dest] = src1; // Constants are 0 to 255 unsigned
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

        // Bitwise AND (Variable): x3 = x1 & x2
        case 64:
        {
            registerArray[dest] = registerArray[src1] & registerArray[src2];
            printf("AND Register: x%d = x%d (%d) & x%d (%d) -> %d\n",
                   dest, src1, registerArray[src1], src2, registerArray[src2], registerArray[dest]);
            break;
        }

        // Bitwise AND (Constant): x3 = x1 & 10
        case 65:
        {
            registerArray[dest] = registerArray[src1] & src2;
            printf("AND Constant: x%d = x%d (%d) & %d -> %d\n",
                   dest, src1, registerArray[src1], src2, registerArray[dest]);
            break;
        }

        // Bitwise OR (Variable): x3 = x1 | x2
        case 66:
        {
            registerArray[dest] = registerArray[src1] | registerArray[src2];
            printf("OR Register: x%d = x%d (%d) | x%d (%d) -> %d\n",
                   dest, src1, registerArray[src1], src2, registerArray[src2], registerArray[dest]);
            break;
        }

        // Bitwise OR (Constant): x3 = x1 | 10
        case 67:
        {
            registerArray[dest] = registerArray[src1] | src2;
            printf("OR Constant: x%d = x%d (%d) | %d -> %d\n",
                   dest, src1, registerArray[src1], src2, registerArray[dest]);
            break;
        }

        // Stack PUSH: PUSH x1
        case 80:
        {
            int reg_val = registerArray[dest]; // Register containing value is stored in dest field
            registerArray[255] -= 4; // Decrement Stack Pointer (SP)
            int sp = registerArray[255];
            
            // Check boundary
            if (sp < 0 || sp > 4095) {
                printf("Error: Stack Overflow (SP: %d)\n", sp);
                end_of_simulation = 1;
                break;
            }

            data[sp]     = (reg_val >> 24) & 0xFF;
            data[sp + 1] = (reg_val >> 16) & 0xFF;
            data[sp + 2] = (reg_val >> 8) & 0xFF;
            data[sp + 3] = reg_val & 0xFF;

            printf("PUSH: Stored x%d (%d) to stack address %d (SP: %d)\n",
                   dest, reg_val, sp, sp);
            break;
        }

        // Stack POP: POP x1
        case 81:
        {
            int sp = registerArray[255];
            
            // Check boundary
            if (sp < 0 || sp > 4095) {
                printf("Error: Stack Underflow (SP: %d)\n", sp);
                end_of_simulation = 1;
                break;
            }

            unsigned int val = 0;
            val |= ((unsigned int)data[sp]) << 24;
            val |= ((unsigned int)data[sp + 1]) << 16;
            val |= ((unsigned int)data[sp + 2]) << 8;
            val |= ((unsigned int)data[sp + 3]);

            registerArray[dest] = (int)val;
            registerArray[255] += 4; // Increment Stack Pointer (SP)

            printf("POP: Loaded %d from stack address %d to register x%d (New SP: %d)\n",
                   registerArray[dest], sp, dest, registerArray[255]);
            break;
        }

        // Subroutine Call (Branch with Link): BL .label
        case 96:
        {
            int offset = (signed char)src2;
            registerArray[30] = pc; // Store return address (LR) in x30
            pc = (pc - 4) + offset * 4;
            printf("BL: Calling subroutine. Saved return address %d in LR (x30). Branching by offset %d\n",
                   registerArray[30], offset);
            break;
        }

        // Subroutine Return: RET
        case 97:
        {
            pc = registerArray[30]; // Set PC to return address (LR)
            printf("RET: Returning from subroutine to address %d\n", pc);
            break;
        }

        default:
            printf("Not valid opcode operation: %d\n", opcode);
            break;
    }
}