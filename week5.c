#include<linux/limits.h>// PATH_MAX
#include<editline/history.h>// add_history
#include<editline/readline.h>// readline
#include<stdio.h>// printf
#include<stdlib.h>// free
#include<string.h>// strtok_r

#define MAX_ARG S1000

int main() { 
    // readline
    char* cmd =readline("$ "); 
    if (cmd ==NULL) { 
        printf("Error: Failed to read input\n"); 
        exit(1);   
    } 
    add_history(cmd); 
    printf("You entered: %s\n", cmd);

    char* args[MAX_ARGS]; 
    char* save_ptr; 
    char* ptr = strtok_r(cmd, " ", &save_ptr); 
    int i =0; 
    while (ptr !=NULL) { 
        if (i >=MAX_ARGS-1) { 
            printf("Error: Too many arguments\n"); 
            exit(2);     
        }     
        args[i++] = ptr;     
        ptr =strtok_r(NULL, " ", &save_ptr);   
    }   
    args[i] =NULL; 
    for (int j =0; j < i; j++) { 
        printf("args[%d] = %s\n", j, args[j]);   
    } // You have to free the memory allocated by readline
    free(cmd); 
    return 0; 
}