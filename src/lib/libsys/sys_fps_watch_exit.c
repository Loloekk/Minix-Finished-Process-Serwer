#define _MINIX           1

#include "syslib.h"
#include <lib.h>
#include <minix/rs.h>
#include <sys/cdefs.h>
#include <signal.h>
#include <fps.h>
endpoint_t get_fps_ep()
{
    message m;
    m.m_type = PM_GET_FPS_EP;
    if(sendrec(PM_PROC_NR,&m) != 0)
    { 
	printf("get fps ep in libsys error\n");
	return NONE;
    }
    return m.DATA1;
}


int watch_exit(endpoint_t ep)
{
    endpoint_t fps_ep;
    fps_ep = get_fps_ep();
    if(fps_ep == NONE)
    {
	printf("fps is not ready or send error\n");
	return -1;
    }
    message m;
    m.m_type = FPS_WATCH_EXIT;
    m.DATA1 = ep;
    int status = sendrec(fps_ep, &m);
    if(status != 0)
	return -1;
    if(m.m_type != FPS_OK)
	return -1;
    return 0;
}

int cancel_watch_exit(endpoint_t ep)
{
    endpoint_t fps_ep;  
    fps_ep = get_fps_ep();
    if(fps_ep == NONE)                       
    {
	printf("fps is not ready or send error\n");
	return -1;
    }
    message m; 
    m.m_type = FPS_CANCEL;
    m.DATA1 = ep;
    int status = sendrec(fps_ep, &m);
    if(status != 0)
        return -1;
    if(m.m_type != FPS_OK)
        return -1;
    return 0;
}

int query_exit(endpoint_t *epp)
{
    endpoint_t fps_ep;  
    fps_ep = get_fps_ep();
    if(fps_ep == NONE)                       
    {
	printf("fps is not ready or send error\n");
	return -1;
    }
    message m;
    m.m_type = FPS_QUERY;
    int status = sendrec(fps_ep, &m);
    if(status != 0)
	return -1;
    if(m.m_type != FPS_OK)
	return -1;
    *epp = m.DATA1;
    return m.DATA2;
}
