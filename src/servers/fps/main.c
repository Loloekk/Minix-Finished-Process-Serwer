#define _POSIX_SOURCE      1    /* tell headers to include POSIX stuff */
#define _MINIX             1    /* tell headers to include MINIX stuff */
#define _SYSTEM            1    /* get OK and negative error codes */
 
#include <minix/callnr.h>
#include <minix/com.h>
#include <minix/config.h>
#include <minix/ipc.h>
#include <minix/endpoint.h>
#include <minix/sysutil.h>
#include <minix/const.h>
#include <minix/type.h>
#include <minix/syslib.h>
#include <minix/rs.h>

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/mman.h>
#include <machine/vm.h>
#include <machine/vmparam.h>
#include <sys/vm.h>

#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

#include <minix/sef.h>
#include <fps.h>

#include "proto.h"

static int sef_cb_init_fresh(int type, sef_init_info_t *info);

int main()
{
    sef_setcb_init_fresh(sef_cb_init_fresh);
    sef_setcb_init_restart(sef_cb_init_fresh);
    sef_startup();
    
    message m;
    int r;
    while(TRUE)
    {  
	r = sef_receive(ANY, &m);
	if(r != OK)
	{
	    printf("sef_receive failed %d.\n", r);
	    continue;
	}
	if(m.m_type == FPS_INFORM_DEATH)
	{
	    inform_death(m.DATA1);
	    continue;
	}
	if(m.m_type == FPS_INFORM_SIG)
	{
	    inform_sig(m.DATA1);
	    continue;
	}
	if(m.m_type == FPS_WAIT)
	{
	    int r = save_wait_exit(m.m_source, m.DATA1);
	    if(r != 0)
	    {
		m.m_type = r;
	        r = send(m.m_source, &m);
	        if(r!=OK)
		    printf("send error in fps");
            }
	    continue;
	}
	if(m.m_type == FPS_PRINT_STORAGE)
	{
	    print_storage();
	    m.m_type = FPS_OK;
	}
	if(m.m_type == FPS_WATCH_EXIT)
	{
	    int r = save_watch_exit(m.m_source, m.DATA1);
            if( r != 0)
		m.m_type = r;
	    else
		m.m_type = FPS_OK;
	}
	if(m.m_type == FPS_CANCEL)
	{
	    int r = save_cancle_watch_exit(m.m_source, m.DATA1);
	    if(r != 0)
		m.m_type = r;
	    else
	 	m.m_type = FPS_OK;
	}
	if(m.m_type == FPS_QUERY)
	{
	    get_message(m.m_source, &m);
	}
	int r = send(m.m_source, &m);
	if (r != OK)
	    printf("send error fps");
    }

}


static int sef_cb_init_fresh(int UNUSED(type), sef_init_info_t *UNUSED(info))
{
    message m;
    m.m_type = PM_INFORM_FPS_EP;
    int status = sendrec(PM_PROC_NR, &m);
    if(status!=0)
	panic("FPS connect error");
    init_storage();
    return 0;
}
