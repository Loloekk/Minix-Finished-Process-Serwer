#ifndef FPS_H
#define FPS_H

#define DATA1 m1_i1
#define DATA2 m1_i2

#define FPS_WAIT               1
#define FPS_WATCH_EXIT         2
#define FPS_CANCEL             3
#define FPS_QUERY              4
#define FPS_INFORM_DEATH       5
#define FPS_INFORM_SIG         6
#define FPS_PRINT_STORAGE      7

#define FPS_ERR_OTHER          -1
#define FPS_ERR_SRCH           -2
#define FPS_ERR_MEM            -3
#define FPS_ERR_INTR           -4

#define FPS_OK                 0

#define PM_INFORM_FPS_EP       44
#define PM_EP_IS_ALIVE         45
#define PM_GET_FPS_FROM_PID    49
#define PM_GET_FPS_EP          56

#endif FPS_H
