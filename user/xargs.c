#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"

int main(int argc, char *argv[]){
    if (argc < 2){
        fprintf(2, "xargs: argument not matched\n");
        exit(1);
    }

    char buf[512];
    char *exec_argv[MAXARG];
    int exec_argc;

    for (int i = 1; i < argc; i++){
        exec_argv[i - 1] = argv[i];
    }
    exec_argc = argc - 1;

    int n = 0;
    char c;
    int r;
    
    while ((r = read(0, &c, 1)) > 0){
        if (c == '\n'){
            buf[n] = 0;
            exec_argv[exec_argc] = buf;
            exec_argv[exec_argc + 1] = 0;

            int pid = fork();
            if (pid < 0){
                fprintf(2, "xargs: fork failed\n");
                exit(1);
            }
            if (pid == 0){
                exec(exec_argv[0], exec_argv);
                fprintf(2, "xargs: exec %s failed\n", exec_argv[0]);
                exit(1);
            }
            else{
                wait(0);
            }

            n = 0;
        }
        else{
            if (n >= sizeof buf - 1){
                fprintf(2, "xargs: argument too long\n");
                exit(1);
            }
            buf[n++] = c;
        }
    }
    exit(0);
}