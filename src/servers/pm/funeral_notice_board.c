#include <stdbool.h>
#include <fps.h>

#include "pm.h"
#include "mproc.h"
#include "param.h"

bool know_fps = false;
endpoint_t ept_fps;


int add_fps()
{
    know_fps = true;
    ept_fps = m_in.m_source;
    return 0;
}

int is_alive()
{
    if(find_proc_by_endpoint(m_in.DATA1) == NULL)
	mp->mp_reply.DATA1 = 0;
    else
	mp->mp_reply.DATA1 = 1;
    return FPS_OK;
}

int get_endpoint()
{
    struct mproc * rmp = find_proc(m_in.DATA1);
    if(rmp == NULL)
    {
        mp->mp_reply.DATA1 = -1;
	mp->mp_reply.DATA2 = 1;
    }
    else
    {
	mp->mp_reply.DATA1 = rmp->mp_endpoint;
	mp->mp_reply.DATA2 = 0;
    }
    return FPS_OK;
}

void report_death(endpoint_t departed)
{
    if(!know_fps)
	return;
    if(departed == ept_fps)
    {
	know_fps = false;
	return;
    }
    int r;
    message m;
    m.m_type = FPS_INFORM_DEATH;
    m.DATA1 = departed;
    r = asynsend3(ept_fps, &m,AMF_NOREPLY);
    if (r != OK)
	printf("unable to send to FPS: %d", r);
}

int get_fps_ep()
{
    if(know_fps)
	mp->mp_reply.DATA1 = ept_fps;
    else
	mp->mp_reply.DATA1 = NONE;
    return FPS_OK;
}

void report_sig(endpoint_t receiver)
{
    if(!know_fps)
	return;
    int r;
    message m;
    m.m_type = FPS_INFORM_SIG;
    m.DATA1 = receiver;
    r = asynsend3(ept_fps, &m, AMF_NOREPLY);
    if (r != OK)
	printf("unable to send to FPS: %d\n", r);
}
