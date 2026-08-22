#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "compiler.h"

#define MAX_LABELS 100

typedef struct
{
    char name[50];
    int address;
} Label;

Label labels[MAX_LABELS];
int labelCount = 0;

/* Find label address */
int findLabel(char *name)
{
    for(int i = 0; i < labelCount; i++)
    {
        if(strcmp(labels[i].name, name) == 0)
        {
            return labels[i].address;
        }
    }

    return -1;
}

/* Check whether line is a label */
int isLabel(char *line)
{
    return line[0] == '.';
}

/* Trim whitespace from start and end */
char *trim(char *str)
{
    while(*str == ' ' || *str == '\t' || *str == '\r' || *str == '\n')
    {
        str++;
    }
    int len = strlen(str);
    while(len > 0 && (str[len - 1] == ' ' || str[len - 1] == '\t' || str[len - 1] == '\r' || str[len - 1] == '\n'))
    {
        str[len - 1] = '\0';
        len--;
    }
    return str;
}

/* Compile input assembly file into program.byte */
void compile(const char *input_filename)
{
    FILE *inputfile;
    FILE *programfile;

    char raw_line[100];

    inputfile = fopen(input_filename, "r");

    if(inputfile == NULL)
    {
        printf("Not able to open the input file: %s\n", input_filename);
        return;
    }

    /*
        =====================================================
        PASS 1
        Find all labels and their instruction addresses
        =====================================================
    */

    labelCount = 0;
    int currentAddress = 0;

    while(fgets(raw_line, sizeof(raw_line), inputfile))
    {
        /* Remove comments */
        char *comment = strchr(raw_line, '%');
        if(comment != NULL)
        {
            *comment = '\0';
        }

        char *line = trim(raw_line);

        /* Ignore empty lines */
        if(strlen(line) == 0)
        {
            continue;
        }

        /* Label */
        if(line[0] == '.')
        {
            if(labelCount < MAX_LABELS)
            {
                strcpy(labels[labelCount].name, line);
                labels[labelCount].address = currentAddress;

                printf("Label found: %s -> address %d\n",
                       labels[labelCount].name,
                       labels[labelCount].address);

                labelCount++;
            }
            continue;
        }

        /* Every instruction occupies one instruction slot */
        currentAddress++;
    }

    /*
        =====================================================
        PASS 2
        Generate program.byte
        =====================================================
    */

    rewind(inputfile);

    programfile = fopen("program.byte", "w");

    if(programfile == NULL)
    {
        printf("Not able to open the program.byte file\n");
        fclose(inputfile);
        return;
    }

    currentAddress = 0;

    const char *suffixes[] = {"EQ", "NE", "CS", "CC", "MI", "PL", "VS", "VC", "HI", "LS", "GE", "LT", "GT", "LE", "AL"};

    while(fgets(raw_line, sizeof(raw_line), inputfile))
    {
        int dest;
        int src1;
        int src2;
        int address;
        int addressReg;
        int srcReg;
        int value;

        /* Remove comments */
        char *comment = strchr(raw_line, '%');
        if(comment != NULL)
        {
            *comment = '\0';
        }

        char *line = trim(raw_line);

        /* Ignore empty lines */
        if(strlen(line) == 0)
        {
            continue;
        }

        /* Labels do not generate bytecode */
        if(line[0] == '.')
        {
            continue;
        }

        /*
            =================================================
            BRANCH INSTRUCTIONS: B{Suffix} <label>
            =================================================
        */
        int suffix_found = 0;
        int cond_code = -1;
        char label[50];

        for(int i = 0; i < 15; i++)
        {
            char prefix[10];
            sprintf(prefix, "B%s", suffixes[i]);
            int prefix_len = strlen(prefix);
            if(strncmp(line, prefix, prefix_len) == 0 && 
               (line[prefix_len] == ' ' || line[prefix_len] == '\t' || line[prefix_len] == '\0'))
            {
                char *label_part = line + prefix_len;
                while(*label_part == ' ' || *label_part == '\t')
                {
                    label_part++;
                }
                if(sscanf(label_part, "%s", label) == 1)
                {
                    cond_code = i;
                    suffix_found = 1;
                    break;
                }
            }
        }

        if(suffix_found)
        {
            int target = findLabel(label);
            if(target == -1)
            {
                printf("Error: Label '%s' not found\n", label);
            }
            else
            {
                int offset = target - currentAddress;
                fprintf(programfile,
                        "%02X 00 00 %02X\n",
                        16 + cond_code,
                        (unsigned char)offset);

                printf("Compiled: B%s %s -> %02X 00 00 %02X\n",
                       suffixes[cond_code], label, 16 + cond_code, (unsigned char)offset);
            }
            currentAddress++;
            continue;
        }

        /*
            =================================================
            VECTOR MEMORY READ & WRITE
            =================================================
        */
        /* v1 = [x2] */
        if(sscanf(line, " v %d = [ x %d ] ", &dest, &src1) == 2)
        {
            fprintf(programfile, "25 %02X %02X 00\n", dest, src1);
            printf("Compiled: %s -> 25 %02X %02X 00\n", line, dest, src1);
            currentAddress++;
            continue;
        }
        /* v1 = [32] */
        else if(sscanf(line, " v %d = [ %d ] ", &dest, &address) == 2)
        {
            fprintf(programfile, "2C %02X %02X 00\n", dest, address);
            printf("Compiled: %s -> 2C %02X %02X 00\n", line, dest, address);
            currentAddress++;
            continue;
        }
        /* [x2] = v1 */
        else if(sscanf(line, " [ x %d ] = v %d ", &addressReg, &srcReg) == 2)
        {
            fprintf(programfile, "26 %02X %02X 00\n", srcReg, addressReg);
            printf("Compiled: %s -> 26 %02X %02X 00\n", line, srcReg, addressReg);
            currentAddress++;
            continue;
        }
        /* [32] = v1 */
        else if(sscanf(line, " [ %d ] = v %d ", &address, &srcReg) == 2)
        {
            fprintf(programfile, "2E %02X %02X 00\n", srcReg, address);
            printf("Compiled: %s -> 2E %02X %02X 00\n", line, srcReg, address);
            currentAddress++;
            continue;
        }

        /*
            =================================================
            MEMORY READ (Bracket / Legacy)
            =================================================
        */
        /* x1 = [x2] */
        if(sscanf(line, " x %d = [ x %d ] ", &dest, &src1) == 2)
        {
            fprintf(programfile, "05 %02X %02X 00\n", dest, src1);
            printf("Compiled: %s -> 05 %02X %02X 00\n", line, dest, src1);
            currentAddress++;
            continue;
        }
        /* x1 = [10] */
        else if(sscanf(line, " x %d = [ %d ] ", &dest, &address) == 2)
        {
            fprintf(programfile, "0D %02X %02X 00\n", dest, address);
            printf("Compiled: %s -> 0D %02X %02X 00\n", line, dest, address);
            currentAddress++;
            continue;
        }
        /* Read x1, 10 */
        else if(sscanf(line, " Read x %d , %d ", &dest, &address) == 2)
        {
            fprintf(programfile, "0D %02X %02X 00\n", dest, address);
            printf("Compiled: %s -> 0D %02X %02X 00\n", line, dest, address);
            currentAddress++;
            continue;
        }

        /*
            =================================================
            MEMORY WRITE (Bracket / Legacy)
            =================================================
        */
        /* [x2] = x1 */
        if(sscanf(line, " [ x %d ] = x %d ", &addressReg, &srcReg) == 2)
        {
            // destination field gets srcReg, src1 gets addressReg
            fprintf(programfile, "06 %02X %02X 00\n", srcReg, addressReg);
            printf("Compiled: %s -> 06 %02X %02X 00\n", line, srcReg, addressReg);
            currentAddress++;
            continue;
        }
        /* [10] = x1 */
        else if(sscanf(line, " [ %d ] = x %d ", &address, &srcReg) == 2)
        {
            fprintf(programfile, "0E %02X %02X 00\n", srcReg, address);
            printf("Compiled: %s -> 0E %02X %02X 00\n", line, srcReg, address);
            currentAddress++;
            continue;
        }
        /* Write x1, 10 */
        else if(sscanf(line, " Write x %d , %d ", &srcReg, &address) == 2)
        {
            fprintf(programfile, "0E %02X %02X 00\n", srcReg, address);
            printf("Compiled: %s -> 0E %02X %02X 00\n", line, srcReg, address);
            currentAddress++;
            continue;
        }

        /*
            =================================================
            ADD
            =================================================
        */
        if(strchr(line, '+'))
        {
            /* v3 = v1 + v2 */
            if(sscanf(line, " v %d = v %d + v %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "21 %02X %02X %02X\n", dest, src1, src2);
                printf("Compiled: %s -> 21 %02X %02X %02X\n", line, dest, src1, src2);
            }
            /* v3 = v1 + x2 */
            else if(sscanf(line, " v %d = v %d + x %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "21 %02X %02X %02X\n", dest, src1 | 0x80, src2);
                printf("Compiled: %s -> 21 %02X %02X %02X\n", line, dest, src1 | 0x80, src2);
            }
            /* v3 = v1 + 20 */
            else if(sscanf(line, " v %d = v %d + %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "29 %02X %02X %02X\n", dest, src1, (unsigned char)src2);
                printf("Compiled: %s -> 29 %02X %02X %02X\n", line, dest, src1, (unsigned char)src2);
            }
            /* x3 = x1 + x2 */
            else if(sscanf(line, " x %d = x %d + x %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "01 %02X %02X %02X\n", dest, src1, src2);
                printf("Compiled: %s -> 01 %02X %02X %02X\n", line, dest, src1, src2);
            }
            /* x3 = x1 + 20 */
            else if(sscanf(line, " x %d = x %d + %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "09 %02X %02X %02X\n", dest, src1, (unsigned char)src2);
                printf("Compiled: %s -> 09 %02X %02X %02X\n", line, dest, src1, (unsigned char)src2);
            }
            currentAddress++;
            continue;
        }

        /*
            =================================================
            SUBTRACT
            =================================================
        */
        if(strchr(line, '-'))
        {
            /* v3 = v1 - v2 */
            if(sscanf(line, " v %d = v %d - v %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "22 %02X %02X %02X\n", dest, src1, src2);
                printf("Compiled: %s -> 22 %02X %02X %02X\n", line, dest, src1, src2);
            }
            /* v3 = v1 - x2 */
            else if(sscanf(line, " v %d = v %d - x %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "22 %02X %02X %02X\n", dest, src1 | 0x80, src2);
                printf("Compiled: %s -> 22 %02X %02X %02X\n", line, dest, src1 | 0x80, src2);
            }
            /* v3 = v1 - 20 */
            else if(sscanf(line, " v %d = v %d - %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "2A %02X %02X %02X\n", dest, src1, (unsigned char)src2);
                printf("Compiled: %s -> 2A %02X %02X %02X\n", line, dest, src1, (unsigned char)src2);
            }
            /* x3 = x1 - x2 */
            else if(sscanf(line, " x %d = x %d - x %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "02 %02X %02X %02X\n", dest, src1, src2);
                printf("Compiled: %s -> 02 %02X %02X %02X\n", line, dest, src1, src2);
            }
            /* x3 = x1 - 20 */
            else if(sscanf(line, " x %d = x %d - %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "0A %02X %02X %02X\n", dest, src1, (unsigned char)src2);
                printf("Compiled: %s -> 0A %02X %02X %02X\n", line, dest, src1, (unsigned char)src2);
            }
            currentAddress++;
            continue;
        }

        /*
            =================================================
            MULTIPLICATION
            =================================================
        */
        if(strchr(line, '*'))
        {
            /* v3 = v1 * v2 */
            if(sscanf(line, " v %d = v %d * v %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "23 %02X %02X %02X\n", dest, src1, src2);
                printf("Compiled: %s -> 23 %02X %02X %02X\n", line, dest, src1, src2);
            }
            /* v3 = v1 * x2 */
            else if(sscanf(line, " v %d = v %d * x %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "23 %02X %02X %02X\n", dest, src1 | 0x80, src2);
                printf("Compiled: %s -> 23 %02X %02X %02X\n", line, dest, src1 | 0x80, src2);
            }
            /* v3 = v1 * 20 */
            else if(sscanf(line, " v %d = v %d * %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "2B %02X %02X %02X\n", dest, src1, (unsigned char)src2);
                printf("Compiled: %s -> 2B %02X %02X %02X\n", line, dest, src1, (unsigned char)src2);
            }
            /* x3 = x1 * x2 */
            else if(sscanf(line, " x %d = x %d * x %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "03 %02X %02X %02X\n", dest, src1, src2);
                printf("Compiled: %s -> 03 %02X %02X %02X\n", line, dest, src1, src2);
            }
            /* x3 = x1 * 20 */
            else if(sscanf(line, " x %d = x %d * %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "0B %02X %02X %02X\n", dest, src1, (unsigned char)src2);
                printf("Compiled: %s -> 0B %02X %02X %02X\n", line, dest, src1, (unsigned char)src2);
            }
            currentAddress++;
            continue;
        }

        /*
            =================================================
            DIVISION
            =================================================
        */
        if(strchr(line, '/'))
        {
            /* x3 = x1 / x2 */
            if(sscanf(line, " x %d = x %d / x %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "04 %02X %02X %02X\n", dest, src1, src2);
                printf("Compiled: %s -> 04 %02X %02X %02X\n", line, dest, src1, src2);
            }
            /* x3 = x1 / 20 */
            else if(sscanf(line, " x %d = x %d / %d ", &dest, &src1, &src2) == 3)
            {
                fprintf(programfile, "0C %02X %02X %02X\n", dest, src1, (unsigned char)src2);
                printf("Compiled: %s -> 0C %02X %02X %02X\n", line, dest, src1, (unsigned char)src2);
            }
            currentAddress++;
            continue;
        }

        /*
            =================================================
            COMPARE
            =================================================
        */
        if(strncmp(line, "Compare", 7) == 0)
        {
            if(sscanf(line, " Compare x %d , x %d ", &src1, &src2) == 2)
            {
                fprintf(programfile, "08 00 %02X %02X\n", src1, src2);
                printf("Compiled: %s -> 08 00 %02X %02X\n", line, src1, src2);
            }
            currentAddress++;
            continue;
        }

        /*
            =================================================
            DATA MOVEMENT / ASSIGNMENT
            =================================================
        */
        if(strchr(line, '='))
        {
            /* x1 = x2 */
            if(sscanf(line, " x %d = x %d ", &dest, &src1) == 2)
            {
                fprintf(programfile, "07 %02X %02X 00\n", dest, src1);
                printf("Compiled: %s -> 07 %02X %02X 00\n", line, dest, src1);
            }
            /* x1 = 10 */
            else if(sscanf(line, " x %d = %d ", &dest, &value) == 2)
            {
                fprintf(programfile, "0F %02X %02X 00\n", dest, (unsigned char)value);
                printf("Compiled: %s -> 0F %02X %02X 00\n", line, dest, (unsigned char)value);
            }
            currentAddress++;
            continue;
        }

        /* UNKNOWN INSTRUCTION */
        printf("Unknown Instruction: %s\n", line);
    }

    /* HALT */
    fprintf(programfile, "00 00 00 00\n");
    printf("Compiled: HALT -> 00 00 00 00\n");

    fclose(inputfile);
    fclose(programfile);
}