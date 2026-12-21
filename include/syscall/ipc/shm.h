// SPDX-License-Identifier: GPL-3.0-or-later
/**
 * Copyright (C) 2026 Lin Chenjun
 */

#ifndef __SYSCALL_IPC_SHM_H__
#define __SYSCALL_IPC_SHM_H__

#define IPC_PRIVATE 0     // 总是创建新段
#define IPC_CREAT   01000 // 不存在则创建
#define IPC_EXCL    02000 // 与 IPC_CREAT 同用, 已存在则 EEXIST
#define IPC_NOWAIT  04000 // 本实现在 shm 上没有阻塞点, 接受但忽略

#define SHM_RDONLY 010000 // 只读附着

#endif /* __SYSCALL_IPC_SHM_H__ */
