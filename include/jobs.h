/**
 * @file jobs.h
 * @brief Background job control interface
 */

#ifndef JOBS_H
#define JOBS_H

#include <sys/types.h>

/* Job status values */
#define JOB_RUNNING 0
#define JOB_STOPPED 1
#define JOB_DONE 2

/* Job structure */
typedef struct Job {
    int job_id;               /* Job number [1], [2], etc. */
    pid_t pid;                /* Process ID */
    pid_t pgid;               /* Process group ID */
    char *command;            /* Command string */
    int status;               /* JOB_RUNNING, JOB_STOPPED, JOB_DONE */
    struct Job *next;         /* Next job in list */
} Job;

/**
 * @brief Add a background job
 * @param pid Process ID
 * @param command Command string
 * @return Job ID
 */
int add_job(pid_t pid, const char *command);

/**
 * @brief Remove a job from the list
 * @param job_id Job ID to remove
 * @return 0 on success, -1 if not found
 */
int remove_job(int job_id);

/**
 * @brief Get job by ID
 * @param job_id Job ID
 * @return Pointer to Job, NULL if not found
 */
Job* get_job(int job_id);

/**
 * @brief Get job by PID
 * @param pid Process ID
 * @return Pointer to Job, NULL if not found
 */
Job* get_job_by_pid(pid_t pid);

/**
 * @brief List all jobs
 */
void list_jobs(void);

/**
 * @brief Check for completed background jobs
 */
void check_jobs(void);

/**
 * @brief Update job status
 * @param pid Process ID
 * @param status New status
 */
void update_job_status(pid_t pid, int status);

/**
 * @brief Cleanup all jobs
 */
void cleanup_jobs(void);

#endif /* JOBS_H */
