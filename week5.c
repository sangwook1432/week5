#include<linux/limits.h>// PATH_MAX
#include<editline/history.h>// add_history
#include<editline/readline.h>// readline
#include<stdio.h>// printf
#include<stdlib.h>// free
#include<string.h>// strtok_r, sprintf
#include<unistd.h>// execv
#include<sys/wait.h>// waitpid

#define MAX_ARGS 1000

int main() {
    char *cmd;
    char *args[MAX_ARGS];
    char *save_ptr;
    int i;    
    while(1){
    	char* cmd =readline("$ "); 
   	if (cmd ==NULL) { 
        	printf("Error: Failed to read input\n"); 
        	exit(1);   
    	}
        if(strlen(cmd) == 0){
		free(cmd);
		continue;
	}	
   	add_history(cmd); 

    char* ptr = strtok_r(cmd," ",&save_ptr);
    i =0; 
    while (ptr !=NULL && i < MAX_ARGS-1) { 
        	args[i++] = ptr;     
        	ptr =strtok_r(NULL, " ", &save_ptr);
    }   
    args[i] =NULL;

    if(strcmp(args[0],"exit") == 0){
   	if(args[1] == NULL){
		exit(EXIT_SUCCESS);
	}
	else if(args[2] != NULL){
		fprintf(stderr,"exit: too many arguments\n");
	}
	else{
		char *endptr;
		long status = strtol(args[1],&endptr,10);
		if(*endptr != '\0'){
			fprintf(stderr,"exit: %s: invalid integer\n",args[1]);
		}
		else{
			exit(status > 255 ? 255 : (int)status);
		}
	}
    }
    else{
   	pid_t pid = fork();
	if(pid < 0){
		perror("fork");
	}
	else if(pid == 0){
		execvp(args[0],args);
		fprintf(stderr,"%s: command not found\n",args[0]);
		_exit(127);
	}
	else{
		int child_status;
		waitpid(pid,&child_status,0);
	}
    }

    free(cmd);
    } 
    return 0; 
}
