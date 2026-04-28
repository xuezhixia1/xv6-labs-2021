#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void sieve(int l){
    int a, b;

    if (read(l, &a, 4) == 0){
        close(l);
        exit(0);
    }

    printf("prime %d\n", a);

    int r[2];
    if (pipe(r) < 0){
        fprintf(2, "prime: pipe failed\n");
        exit(1);
    }

    int pid = fork();
    if (pid < 0){
        fprintf(2, "prime: fork failed\n");
        exit(1);
    }
    if (pid == 0){
        close(r[1]);
        close(l);
        sieve(r[0]);
        exit(0);
    }
    else{
        close(r[0]);
        while (read(l, &b, 4) == 4){
            if (b % a != 0)
                write(r[1], &b, 4);
        }
        close(l);
        close(r[1]);
        wait(0);
        exit(0);
    }
}

int main(int argc, char *argv[]){
    int p[2];
    if (pipe(p) < 0){
        fprintf(2, "prime: pipe failed\n");
        exit(1);
    }

    int pid = fork();
    if (pid < 0){
        fprintf(2, "fork failed\n");
        exit(1);
    }
    if (pid == 0){
        close(p[1]);
        sieve(p[0]);
        exit(0);
    }
    else{
        close(p[0]);
        for (int i = 2; i <= 35; i++)
            write(p[1], &i, 4);
        close(p[1]);
        wait(0);
        exit(0);
    }
}