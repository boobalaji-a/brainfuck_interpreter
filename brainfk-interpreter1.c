#include<stdlib.h>
#include<stdbool.h>
#include<stdio.h>

#define PROG_SIZE 65535
#define DATA_SIZE 65535
#define STACK_SIZE 512

#define STACK_PUSH(A) (stack[sp++] = A)
#define STACK_POP() (stack[--sp])
#define STACK_EMPTY() (sp==0)
#define STACK_FULL() (sp==STACK_SIZE)

typedef enum {
    OP_FWD, //0
    OP_BKW, //1
    OP_INC, //2
    OP_DEC, //3
    OP_JMP_FWD, //4
    OP_JMP_BKW, //5
    OP_OUT, //6
    OP_IN, //7
    OP_END //8
}operators_t;

typedef struct 
{
    unsigned short operator;
    unsigned short operand;
}instruction_t;

static instruction_t program[PROG_SIZE];
static unsigned short stack[STACK_SIZE];
static unsigned int sp =0;

bool compile(FILE* fptr)
{
    unsigned short pc = 0, jmp_pc;
    char ch;

    while ((ch = fgetc(fptr)) != EOF )
    {
        switch (ch)
        {
           
            case '>': program[pc].operator = OP_FWD; break;
            case '<': program[pc].operator = OP_BKW; break;
            case '+': program[pc].operator = OP_INC; break;
            case '-': program[pc].operator = OP_DEC; break;
            case '.': program[pc].operator = OP_OUT; break;
            case ',': program[pc].operator = OP_IN; break;

            case '[':
                program[pc].operator = OP_JMP_FWD;
                if (STACK_FULL()) return false;
                STACK_PUSH(pc);
                break;

            case ']':
                if (STACK_EMPTY()) return false;
                jmp_pc = STACK_POP();
                program[pc].operator = OP_JMP_BKW;
                program[pc].operand = jmp_pc;
                program[jmp_pc].operand = pc;
                break;

            default:
                pc--;
                break;
        }
        pc++;
        if (pc >= PROG_SIZE)
            return false;
    }

    if (!STACK_EMPTY()) return false;

    program[pc].operator = OP_END;
    return true;
}


bool execute_bf(){
     char data[DATA_SIZE] = {0}, pc = 0;
    unsigned int ptr = 0;

    while(program[pc].operator != OP_END){
        switch(program[pc].operator){
            case OP_FWD: 
            ptr++; break;
            case OP_BKW:
            ptr--; break;
            case OP_INC:
            data[ptr]++; break;
            case OP_DEC:
            data[ptr]--; break;
            case OP_IN: 
            data[ptr] = getchar(); break;
            case OP_OUT:
            fprintf(stdout,"%c",data[ptr]);
            break;
            case OP_JMP_FWD:
            if(!data[ptr]) {
                pc = program[pc].operand;
            }
            break;
            case OP_JMP_BKW:
            if(data[ptr]){
                pc = program[pc].operand;
            }
            break;
            default:
            return false; 
        }
        pc++;
    }
    return ptr != DATA_SIZE; 
}

static bool status;
int main(int argc, char* argv[])
{
    if(argc<2 || (fopen(argv[1],"r")==NULL))
    {
        fprintf(stderr,"No source file provided.");
        return 1;
    }
    FILE* fptr = fopen(argv[1],"r");
    status = compile(fptr);
    fclose(fptr);

    if(status){
       status = execute_bf();
    }
    else{
        fprintf(stderr,"Compile time Error! :(\n");
    }
    if(status)
    {
        fprintf(stdout,"\nProgram executed successfully.. :)\n");
    }

    else{
        fprintf(stdin,"\n Data overflow..");
    }
    
    return 0;
    
   
}