# Initial process that execs /init.
# This code runs in user space.

#include "syscall.h"

# exec(init, argv)
.globl start
start:
        # some rules about syscall in risc-v
        # 第一，系统调用号放在 a7 寄存器里。
        # 第二，系统调用的参数按顺序放在 a0、a1、a2⋯⋯里，最多 6 个
        # 第三，发起系统调用的指令是 ecall
        # 第四，系统调用的返回值通过 a0 返回
        la a0, init
        la a1, argv
        li a7, SYS_exec
        ecall

# for(;;) exit();
exit:
        li a7, SYS_exit
        ecall
        jal exit

# char init[] = "/init\0";
init:
  .string "/init\0"

# char *argv[] = { init, 0 };
.p2align 2
argv:
  .long init
  .long 0
