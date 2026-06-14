#ifndef _BACKDOOR_SYSCALL_NUM_H_
#define _BACKDOOR_SYSCALL_NUM_H_

// getcwd
#define __NR_local_syscall 17

#ifndef __NR_rt_sigaction
#define __NR_rt_sigaction 134
#endif

// for hw hook
#define SIGNITRAP 39

/**
 * 使用自定义TRAP_HWBKPT,而非使用系统原生的
 * 腾讯TP会检测这个信号。
 */
#define LOCAL_TRAP_HWBKPT 99

// syscall 密码
#define _NI_SYSCALL_PASSCODE 0xB21FFAC0
#define _LOCAL_SYSCALL_MAGIC_NUMBER 0x0BDEFF10
#define _MG(num) num + _LOCAL_SYSCALL_MAGIC_NUMBER

#define _LOCAL_SYSCALL_MAGIC_NUMBER_LAST HB_WBP_DISABLE + 1
#define _IS_LOCAL_SYSCALL(num) (num > _LOCAL_SYSCALL_MAGIC_NUMBER && num < _LOCAL_SYSCALL_MAGIC_NUMBER_LAST)

enum {
    HW_BREAKPOINT_LEN_1 = 1,
    HW_BREAKPOINT_LEN_2 = 2,
    HW_BREAKPOINT_LEN_4 = 4,
    HW_BREAKPOINT_LEN_8 = 8,
};

enum {
    HW_BREAKPOINT_EMPTY = 0,
    HW_BREAKPOINT_R = 1,
    HW_BREAKPOINT_W = 2,
    HW_BREAKPOINT_RW = HW_BREAKPOINT_R | HW_BREAKPOINT_W,
    HW_BREAKPOINT_X = 4,
    HW_BREAKPOINT_INVALID = HW_BREAKPOINT_RW | HW_BREAKPOINT_X,
};

enum LOCAL_SYSCALL_NUM
{
    // info
    INFO_VER_INT = _MG(0x0001),

    SET_TARGET_PID = _MG(0x0A00),
    SET_TARGET_UID = _MG(0x0A01),
    GET_TARGET_PID = _MG(0x0A02),
    GET_TARGET_UID = _MG(0x0A03),
    SET_TARGET_SO  = _MG(0x0A04),
    GET_TARGET_SO  = _MG(0x0A05),

    // 为当前uid赋予可执行root的权利
    ROOT_GRANT_UID   = _MG(0x0BEF),
    ROOT_GET_SU_PATH = _MG(0x0BF0),

    // hide
    HIDE_SO_ADD     = _MG(0x1000),
    HIDE_SO_DEL     = _MG(0x1001),
    HIDE_SO_LIST    = _MG(0x1002),
    HIDE_SO_DEL_ALL = _MG(0x1003),

    HIDE_MNT_ADD     = _MG(0x1004),
    HIDE_MNT_DEL     = _MG(0x1005),
    HIDE_MNT_LIST    = _MG(0x1006),
    HIDE_MNT_DEL_ALL = _MG(0x1007),

    HIDE_MNT_REPLACE         = _MG(0x1008),
    HIDE_MNT_REPLACE_DEL     = _MG(0x1009),
    HIDE_MNT_REPLACE_DEL_ALL = _MG(0x100A),

    // fingerprint mock
    FP_SET_BOOTID   = _MG(0x2000),
    FP_RESET_BOOTID = _MG(0x2001),
    FP_SET_SERIAL   = _MG(0x2002),
    FP_RESET_SERIAL = _MG(0x2003),

    // hardware breakpoint hook
    HB_HOOK_TIDS    = _MG(0x3000),
    HB_HOOK         = _MG(0x3001),
    HB_UNHOOK       = _MG(0x3002),
    HB_UNHOOK_ALL   = _MG(0x3003),
    HB_GET_XBP_NUMS = _MG(0x3004),
    HB_GET_WBP_NUMS = _MG(0x3005),
    HB_XBP_ENABLE   = _MG(0x3006),
    HB_WBP_ENABLE   = _MG(0x3007),
    HB_XBP_DISABLE  = _MG(0x3008),
    HB_WBP_DISABLE  = _MG(0x3009),

};

#endif