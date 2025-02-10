#include <lib.h>
#include <stdio.h>
#include <fps.h>

#define USED    1
#define NR_WAITERS NR_PROCS
#define NR_GAWKERS  NR_SYS_PROCS
#define NR_GOALS NR_PROCS
#define NR_DEADS 4*NR_PROCS



struct wait_proc
{
    endpoint_t waiter,observed;
    int flags;
};

struct gawk_proc
{
    endpoint_t gawker;
    endpoint_t goals[NR_GOALS];
    endpoint_t deads[NR_DEADS];
    int cnt_goals;
    int cnt_deads;
    int flags;
};



struct wait_proc waiters[NR_WAITERS];
struct gawk_proc gawkers[NR_GAWKERS];



void init_waiter(struct wait_proc *waiter)
{
    if(waiter == NULL)
	return;
    waiter->flags = 0;
}

void init_gawker(struct gawk_proc *gawker)
{
    if(gawker == NULL)
	return;
    gawker->flags = 0;
    gawker->cnt_goals = 0;
    gawker->cnt_deads = 0;
}

void init_storage()
{
    struct wait_proc *waiter;
    for(waiter = waiters; waiter< waiters + NR_WAITERS; waiter++)
	init_waiter(waiter);
    struct gawk_proc * gawker;
    for(gawker = gawkers; gawker < gawkers + NR_GAWKERS; gawker ++)
	init_gawker(gawker);
}



struct wait_proc* find_free_waiter()
{
    struct wait_proc *waiter;
    for(waiter = waiters; waiter < waiters + NR_WAITERS; waiter++)
    {
        if(!(waiter->flags & USED))
	    return waiter;
    }
    return NULL;
}

struct gawk_proc* find_free_gawker()
{
    struct gawk_proc *gawker;
    for(gawker = gawkers; gawker < gawkers + NR_GAWKERS; gawker++)
    {
	if(!(gawker->flags & USED))
	    return gawker;
    }
    return NULL;
}

struct gawk_proc *find_gawker(endpoint_t ept)
{
    struct gawk_proc *gawker;
    for(gawker = gawkers; gawker < gawkers + NR_GAWKERS; gawker++)
    {
	if((gawker->flags & USED) && gawker->gawker == ept)
	    return gawker;
    }
    return NULL;
}



void inform_death(endpoint_t ept)
{
    struct wait_proc *waiter;
    for(waiter = waiters; waiter < waiters + NR_WAITERS; waiter++)
    {
	if(waiter->flags & USED)
	{
	    if(waiter->waiter == ept)
	    {
		init_waiter(waiter);
		continue;
	    }
	    if(waiter->observed == ept)
	    {
		message m;
		m.m_type = FPS_OK;
		int r = send(waiter->waiter, &m);
		if(r != 0)
		    printf("FPS inform send error\n");
		init_waiter(waiter);
            }

	}
    }
    struct gawk_proc *gawker;
    for(gawker = gawkers; gawker < gawkers + NR_GAWKERS; gawker++)
    {
	if(gawker->flags & USED)
	{
            if(gawker->gawker == ept)
	    { 
		init_gawker(gawker);
		continue;
	    }
	    for(int i = 0; i < gawker->cnt_goals; i++)
	    {
		if(gawker->goals[i] == ept)
		{
		    notify(gawker->gawker);
		    if(gawker->cnt_deads == NR_DEADS)
			printf("too few slots for deads(%d) in %d", ept, gawker->gawker);
		    else
			gawker->deads[gawker->cnt_deads++] = ept;
		    gawker->goals[i] = gawker->goals[--(gawker->cnt_goals)];
		    i--;
		}
            }
	}
    }
    return;
}

void inform_sig(endpoint_t ept)
{
    struct wait_proc *waiter;
    for(waiter = waiters; waiter < waiters + NR_WAITERS; waiter++)
    { 
	if(waiter->flags & USED)
	{ 
	    if(waiter->waiter == ept)
	    {
		message m;
		m.m_type = FPS_ERR_INTR;
		int r = send(waiter->waiter, &m);
		if(r != 0)
		    printf("FPS inform send error\n");
		init_waiter(waiter);
	    }
	}
    }
    return;
}

int save_wait_exit(endpoint_t ept, pid_t observed)
{
    message m;
    m.m_type = PM_GET_FPS_FROM_PID;
    m.DATA1 = observed;
    if(sendrec(PM_PROC_NR, &m) != 0)
    {
	printf("sendrec error in fps save_wair_exit\n");
	return FPS_ERR_OTHER;
    }
    if(m.DATA2 != FPS_OK)
	return FPS_ERR_SRCH;
    struct wait_proc *waiter = find_free_waiter();
    if(waiter == NULL)
	return FPS_ERR_MEM;
    waiter->waiter = ept;
    waiter->observed = m.DATA1;
    waiter->flags |= USED;
    return 0;
}

int save_watch_exit(endpoint_t ept, endpoint_t observed)
{
    message m;
    m.m_type = PM_EP_IS_ALIVE;
    m.m1_i1 = observed;
    if(sendrec(PM_PROC_NR, &m) != 0)
	return FPS_ERR_OTHER;
    if(m.m1_i1 == FPS_OK)
	return FPS_ERR_OTHER;
    struct gawk_proc *gawker;
    gawker = find_gawker(ept);
    if(gawker == NULL)
    {
	gawker = find_free_gawker();
	if(gawker == NULL)
	{
	    printf("too few slots for gawker %d\n", ept);
	    return FPS_ERR_MEM;
	}
	gawker->gawker = ept;
	gawker->flags |= USED;
    }
    if(gawker->cnt_goals >= NR_GOALS)
    {
	printf("too few slots for goal %d for gawker %d\n", observed, ept);
	return FPS_ERR_MEM;
    }
    gawker->goals[gawker->cnt_goals++] = observed;
    return FPS_OK;
}

int save_cancle_watch_exit(endpoint_t ept, endpoint_t observed)
{
    struct gawk_proc *gawker;
    gawker = find_gawker(ept);
    if(gawker == NULL)
	return FPS_ERR_OTHER;
    endpoint_t *where = NULL;
    for(int i = 0; i < gawker->cnt_goals; i ++)
    {
	if(gawker->goals[i] == observed)
	    where = gawker->goals + i;
    }
    if(where == NULL)
	return FPS_ERR_OTHER;
    (*where) = gawker->goals[--(gawker->cnt_goals)];
    if(gawker->cnt_goals == 0 && gawker->cnt_deads == 0)
	init_gawker(gawker);
    return FPS_OK;
}

void get_message(endpoint_t ept, message *m)
{
    struct gawk_proc *gawker;
    gawker = find_gawker(ept);
    if(gawker == NULL || gawker->cnt_deads == 0)
    {
	m->m_type = FPS_ERR_OTHER;
	return;
    }
    m->m_type = FPS_OK;
    m->DATA1 = gawker->deads[0];
    gawker->deads[0] = gawker->deads[--(gawker->cnt_deads)];
    m->DATA2 = gawker->cnt_deads;
    if(gawker->cnt_goals == 0 && gawker->cnt_deads == 0)
	init_gawker(gawker);
}

void print_storage()
{
    printf("Print storage start\n");
    printf("Waiters:\n");
    struct wait_proc *waiter;
    for(waiter = waiters; waiter <waiters + NR_WAITERS; waiter++)
    {
	if(waiter->flags & USED)
	{
	    printf("%d waits %d\n", waiter->waiter, waiter->observed);
	}
    }
    printf("Gawkers:\n");
    struct gawk_proc *gawker;
    for(gawker = gawkers; gawker < gawkers + NR_GAWKERS; gawker++)
    {
	if(gawker->flags & USED)
	{
	    printf("Gawker %d:\n",gawker->gawker);
	    printf("Goals: ");
	    for(int i = 0; i < gawker->cnt_goals; i++)
	    {
		printf("%d ",gawker->goals[i]);
	    }
	    printf("\n Deads: ");
            for(int i = 0 ;i < gawker->cnt_deads; i ++)
	    {
		printf("%d ",gawker->deads[i]);
	    }
	    printf("\n");
	}
    }
    printf("Print storage end\n");
}
