#include <stdio.h>
#include <stdlib.h>

unsigned char tape[30000] ={0};
int dp = 0; // data pointer

typedef struct Node{
    int data;
    struct Node *next;
} Node;

typedef struct{
    Node *top;
} stack;

stack s = {NULL};

void push(stack *s, int x){
    Node *tmp = malloc(sizeof(Node));
    tmp->data = x;
    tmp->next = s->top;
    s->top = tmp;
}

int pop(stack *s){
    if(!s->top) return -1;
    int val;
    Node *tmp = s->top;
    val = s->top->data;
    s->top = s->top->next;
    free(tmp);
    return val;
}

int len(const char *s) {
    int len = 0;
    while (*s != '\0') { 
        len++;
        s++;
    }
    return len;
}

void build_jump(const char* code, int jump_map[]){
    int idx = 0, match;
    while(code[idx] != '\0'){
        if(code[idx] == '['){
            push(&s, idx);
        }
        else if(code[idx] == ']'){
            match = pop(&s);
            if(match != -1){
                jump_map[match] = idx;
                jump_map[idx] = match;
            }
        }
        idx++;
    }
    if (s.top != NULL) {
        exit(1);
    }
}

void execute(const char* code){
    int length = len(code);
    int *jump_map = calloc(length, sizeof(int));
    int ip = 0;
    build_jump(code, jump_map);

    while(code[ip] != '\0'){
        switch (code[ip]){
        case '>':    
            dp++;
            if(dp > 29999){
                dp = 0;
            }
            break;
        case '<':    
            dp--;
            if(dp < 0){
                dp = 29999;
            }
            break;
        case '+':    
            tape[dp]++;
            break;   
        case '-':    
            tape[dp]--;  
            break;   
        case '.':    
            putchar(tape[dp]);
            break; 
        case ',':    
            int ch = getchar();
            if (ch == '\n' || ch == EOF) {
                tape[dp] = 0;
            } else {
                tape[dp] = ch;
            }
            break;
        case '[':    
            if(tape[dp] == 0) ip = jump_map[ip];
            break;
        case ']':    
            if(tape[dp] != 0) ip = jump_map[ip];
            break;
        default:
            break;
        }
        ip++;
    }
    free(jump_map);
}

int main(int argc, char *argv[]){
    if (argc < 2) {
        printf("Usage: %s <filename.bf>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    rewind(fp);
    char* buffer = malloc(size + 1);
    size_t read_size =fread(buffer, 1, size, fp);
    buffer[read_size] = '\0';

    execute(buffer);

    fclose(fp);
    free(buffer);
    return 0;
}