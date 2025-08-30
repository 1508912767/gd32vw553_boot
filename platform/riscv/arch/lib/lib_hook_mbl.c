/*!
    \file    lib_hook_mbl.c
    \brief   lib hook functions for MBL project for GD32VW55x SDK.

    \version 2023-07-20, V1.0.0, firmware for GD32VW55x
*/

/*
    Copyright (c) 2023, GigaDevice Semiconductor Inc.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

// 最小化的 newlib syscalls 桩，确保与原型匹配，避免链接 undefined reference
#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

// 可选：提供一个空的 sbrk，禁止动态分配
void* _sbrk(ptrdiff_t incr) {
    (void)incr;
    errno = ENOMEM;
    return (void*)-1;
}

int _open(const char* name, int flags, int mode) {
    (void)name; (void)flags; (void)mode;
    errno = ENOSYS;
    return -1;
}

int _close(int fd) {
    (void)fd; 
    return 0; 
}

int _fstat(int fd, struct stat* st) {
    (void)fd; 
    if (st) { st->st_mode = S_IFCHR; }
    return 0;
}

void _exit(int code)
{
    (void)code;
    for (;;);
}

int _isatty(int fd)
{
    (void)fd; 
    return 1;
}

off_t _lseek(int fd, off_t ptr, int dir)
{
    (void)fd; (void)dir; 
    return ptr;
}

int _read(int fd, void* ptr, size_t len)
{
    (void)fd; (void)ptr; (void)len; 
    return 0;
}

int _kill(int pid, int sig)
{
    (void)pid; (void)sig;
    errno = ENOSYS;
    return -1;
}

int _getpid(void)
{
    return 1;
}
