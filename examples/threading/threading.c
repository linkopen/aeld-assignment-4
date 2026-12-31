#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

// Optional: use these functions to add debug or error prints to your application
#define DEBUG_LOG(msg,...)
//#define DEBUG_LOG(msg,...) printf("threading: " msg "\n" , ##__VA_ARGS__)
#define ERROR_LOG(msg,...) printf("threading ERROR: " msg "\n" , ##__VA_ARGS__)

void* threadfunc(void* thread_param)
{    // TODO: wait, obtain mutex, wait, release mutex as described by thread_data structure
    // hint: use a cast like the one below to obtain thread arguments from your parameter
    struct thread_data* thread_func_args = (struct thread_data *) thread_param;
    int lock_status = -1;
    if (thread_func_args != NULL)
    {
    	usleep((useconds_t)thread_func_args->wait_to_obtain_ms*1000);
        lock_status = pthread_mutex_lock(thread_func_args->p_mutex);
        if (lock_status != 0) { 
          ERROR_LOG("pthread_mutex_lock failed with %d", lock_status);
          thread_func_args->thread_complete_success = false;
          return thread_func_args;
         }

        usleep((useconds_t)(thread_func_args->wait_to_release_ms*1000));
        lock_status = pthread_mutex_unlock(thread_func_args->p_mutex);
        if (lock_status != 0) {
          ERROR_LOG("pthread_mutex_unlock failed with %d", lock_status); 
          thread_func_args->thread_complete_success = false;
          return thread_func_args;
         }
        thread_func_args->thread_complete_success = true;
    }
    return thread_param;
}


bool start_thread_obtaining_mutex(pthread_t *thread, pthread_mutex_t *mutex,int wait_to_obtain_ms, int wait_to_release_ms)
{
    /**
     * TODO: allocate memory for thread_data, setup mutex and wait arguments, pass thread_data to created thread
     * using threadfunc() as entry point.
     * return true if susccessful.
     *
     * See implementation details in threading.h file comment block
     */
    struct thread_data *p_data = (struct thread_data*) malloc(sizeof(struct thread_data));
    if (p_data == NULL)
    {
       ERROR_LOG("Failed to dynamically allocate memory for thread data");
       return false;
    }
    p_data->p_mutex = mutex;
    p_data->wait_to_obtain_ms = wait_to_obtain_ms;
    p_data->wait_to_release_ms = wait_to_release_ms;
    p_data->thread_complete_success = false;
    
    int status = pthread_create(thread, NULL, threadfunc, p_data);
    
    if (status != 0)
    {
       ERROR_LOG("Failed to create thread %d", status);
       free(p_data);
       return false;
    }
    return true;
}

