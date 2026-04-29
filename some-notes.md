1. syscall 的流程

以 trace 为例

用户态写 trace(32) → ABI 把 32 装进 a0 → 桩函数把 SYS_trace 装进 a7 → ecall 进内核 → uservec 保存寄存器 → usertrap 派发到 syscall → syscall 用 a7 查 syscalls 表找到 sys_trace → sys_trace 用 argint 取 a0 里的 32 → 把 32 写进当前进程的 tracemask → 返回 → syscall 检查 mask 决定要不要打印 → sret 回到用户态