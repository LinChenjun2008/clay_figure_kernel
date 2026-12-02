// SPDX-License-Identifier: GPL-3.0-or-later
/**
 * Copyright (C) 2026 Lin Chenjun
 */

#ifndef __USER_LIB_H__
#define __USER_LIB_H__

#define ASMLINKAGE __attribute__((sysv_abi))

#include <types.h>

// system calls
#include <syscall/ipc/msg.h>
#include <syscall/ipc/shm.h>

#ifndef NULL
#    define NULL ((void *)0)
#endif

#define DIV_ROUND_UP(X, STEP) (((X) + (STEP - 1)) / STEP)

#define SIGHUP    1
#define SIGINT    2
#define SIGQUIT   3
#define SIGILL    4
#define SIGTRAP   5
#define SIGABRT   6
#define SIGBUS    7
#define SIGFPE    8
#define SIGKILL   9
#define SIGUSR1   10
#define SIGSEGV   11
#define SIGUSR2   12
#define SIGPIPE   13
#define SIGALRM   14
#define SIGTERM   15
#define SIGTKFLT  16
#define SIGCHLD   17
#define SIGCONT   18
#define SIGSTOP   19
#define SIGTSTP   20
#define SIGTITN   21
#define SIGTTOU   22
#define SIGURG    23
#define SIGXCPU   24
#define SIGXFSZ   25
#define SIGVTALRM 26
#define SIGPROF   27
#define SIGWINCH  28
#define SIGIO     29
#define SIGPWR    30

#define SIG_DFL ((void (*)(int))0)
#define SIG_IGN ((void (*)(int))1)

#define SA_SIGINFO 0x00000004

#define SS_ONSTACK 1
#define SS_DISABLE 2

#define SI_USER   0
#define SI_QUEUE  (-1)
#define SI_KERNEL 0x80

#define CLD_EXITED  1
#define CLD_KILLED  2
#define SEGV_MAPERR 1
#define SEGV_ACCERR 2
#define ILL_ILLOPC  1
#define FPE_INTDIV  1
#define BUS_ADRALN  1
#define TRAP_BRKPT  1

int main(void);

void lib_init(void);

// syscall
word_t syscall_0(word_t);
word_t syscall_1(word_t, word_t);
word_t syscall_2(word_t, word_t, word_t);
word_t syscall_3(word_t, word_t, word_t, word_t);
word_t syscall_4(word_t, word_t, word_t, word_t, word_t);
word_t syscall_5(word_t, word_t, word_t, word_t, word_t, word_t);

void  exit(int status);
pid_t fork(void);
pid_t waitpid(pid_t pid, int *status, int options);
pid_t wait(pid_t pid, int *status);

int   send(struct msg_head *msg, pid_t dst);
int   recv(struct msg_head *msg, int option);
void *allocate_pages(void *addr, size_t pages);
void  free_pages(void *addr, size_t pages);
int   kill(pid_t pid, int sig);
int   sigaction(int sig, const struct sigaction *act, struct sigaction *oldact);

// 共享内存. shmat 失败时返回的地址满足 (intptr_t) < 0
int   shmget(int key, size_t size, int shmflg);
void *shmat(int shmid, const void *shmaddr, int shmflg);
int   shmdt(const void *shmaddr);

void  lib_allocator_init(void);
void *malloc(size_t size);
void  free(void *addr);

// lib/stdio.h
#include <lib/stdio.h>

// 字符串打印(调试用)
void dprintf(const char *fmt, ...);

// io.S
uint32_t ASMLINKAGE io_in8(uint32_t port);
uint32_t ASMLINKAGE io_in16(uint32_t port);
uint32_t ASMLINKAGE io_in32(uint32_t port);

void ASMLINKAGE io_out8(uint32_t port, uint32_t data);
void ASMLINKAGE io_out16(uint32_t port, uint32_t data);
void ASMLINKAGE io_out32(uint32_t port, uint32_t data);

#endif /* __USER_LIB_H__ */