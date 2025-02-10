void inform_death(endpoint_t ept);
void inform_sig(endpoint_t ept);
int save_wait_exit(endpoint_t ept, pid_t observed);
int save_watch_exit(endpoint_t ept, endpoint_t observed);
int save_cancle_watch_exit(endpoint_t ept, endpoint_t observed);
void get_message(endpoint_t ept, message *m);
void init_storage(void);
void print_storage(void);
