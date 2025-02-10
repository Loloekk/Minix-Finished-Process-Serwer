#include <errno.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <minix/endpoint.h>
#include <minix/rs.h>
#include <lib.h>
#include <stdlib.h>
#include <fps.h>

int wait_exit(pid_t p)
{
    endpoint_t fps_pt;
    if(minix_rs_lookup("fps", &fps_pt) != 0)
    {
        printf("not find FPS wait_exit\n");	
	return -1;
    }
    message m;
    m.m_type = FPS_WAIT;
    m.DATA1 = p;
    int status = sendrec(fps_pt, &m);
    if(status != 0)
	return -1;
    if(m.m_type == FPS_ERR_SRCH)
	errno = ESRCH;
    if(m.m_type == FPS_ERR_INTR)
	errno = EINTR;
    if(m.m_type != FPS_OK)
	return -1;
    return 0;
}

void fps_print_storage()
{
    endpoint_t fps_pt;
    if(minix_rs_lookup("fps", &fps_pt) != 0)
    {
        printf("not find FPS print storage\in");
        return -1;
    }
    message m;
    m.m_type = FPS_PRINT_STORAGE;
    return sendrec(fps_pt, &m);
}
