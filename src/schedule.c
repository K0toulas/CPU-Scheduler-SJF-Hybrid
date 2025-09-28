#include "schedule.h"
#include "macros.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

#define NEWTASKSLICE (NS_TO_JIFFIES(100000000))

struct runqueue *rq;
struct task_struct *current;

extern long long jiffies;
extern struct task_struct *idle;

void initschedule(struct runqueue *newrq, struct task_struct *seedTask)
{
	seedTask->next = seedTask->prev = seedTask;
	newrq->head = seedTask;
	newrq->nr_running++;
}

void killschedule()
{
	return;
}

void print_rq () {
	struct task_struct *curr;
	printf("Rq: \n");
	curr = rq->head;
	if (curr) {
		printf("%p\n", curr);
	}
	while(curr->next != rq->head) {
		curr = curr->next;
		printf(", %p\n", curr);
	};
	printf("\n");
}

void schedule()
{
	struct task_struct *curr;
	current->need_reschedule = 0;

	current->waiting_in_rq = sched_clock();
	current->exp_burst_time = (current->last_burst_time + 0.5*(current->exp_burst_time))/(1.5);
	current->last_burst_time = sched_clock() - current->last_exec_or_enter_runqueue;

	if (EXP_BURST) {
		/* SHORTEST JOB FIRST BY EXPECTED BURST SCHEDULING */

		// Iterating through the runqueue list to find min_exp_burst
		long long min_exp_burst = rq->head->next->exp_burst_time;
		struct task_struct *tmp = rq->head->next;

		for (curr = rq->head->next; curr != rq->head; curr = curr->next) {
			if (curr->exp_burst_time < min_exp_burst) {
				min_exp_burst = curr->exp_burst_time;
				tmp = curr;
			}
		}

		if (current != tmp)
			tmp->last_exec_or_enter_runqueue = sched_clock();

		context_switch(tmp);
	} else {
		/* SJF BY GOODNESS SCHEDULING */

		// Iterating through the runqueue list to find min_exp_burst and max_waiting_in_rq
		long long min_exp_burst = rq->head->next->exp_burst_time;
		long long max_waiting = sched_clock() - rq->head->next->waiting_in_rq;

		for (curr = rq->head->next; curr != rq->head; curr = curr->next) {
			if (curr->exp_burst_time < min_exp_burst)
				min_exp_burst = curr->exp_burst_time;
			long long waiting = sched_clock() - curr->waiting_in_rq;
			if (waiting > max_waiting)
				max_waiting = waiting;
		}

		// Goodness is computed for each process
		double min_goodness = 1e18;
		struct task_struct *best = rq->head->next;

		for (curr = rq->head->next; curr != rq->head; curr = curr->next) {
			long long exp_burst = curr->exp_burst_time;
			long long waiting = sched_clock() - curr->waiting_in_rq;

			double goodness = ((1.0 + exp_burst) / (1.0 + min_exp_burst)) *
							  ((1.0 + max_waiting) / (1.0 + waiting));

			curr->goodness = goodness;

			// We select the one with the lowest value
			if (goodness < min_goodness) {
				min_goodness = goodness;
				best = curr;
			}
		}

		if (current != best)
			best->last_exec_or_enter_runqueue = sched_clock();

		context_switch(best);
	}
}

void sched_fork(struct task_struct *p)
{
	p->time_slice = 100;
	p->last_burst_time = 0;
	p->exp_burst_time = 0;
	p->last_exec_or_enter_runqueue = 0;
	p->waiting_in_rq = sched_clock();
	p->goodness = 0;
}

void scheduler_tick(struct task_struct *p)
{
	schedule();
}

void wake_up_new_task(struct task_struct *p)
{	
	p->next = rq->head->next;
	p->prev = rq->head;
	p->next->prev = p;
	p->prev->next = p;
	
	p->waiting_in_rq = sched_clock();
	rq->nr_running++;
}

void activate_task(struct task_struct *p)
{
	p->next = rq->head->next;
	p->prev = rq->head;
	p->next->prev = p;
	p->prev->next = p;
	
	p->waiting_in_rq = sched_clock(); 
	rq->nr_running++;
}

void deactivate_task(struct task_struct *p)
{
	p->last_exec_or_enter_runqueue = sched_clock();
	p->prev->next = p->next;
	p->next->prev = p->prev;
	p->next = p->prev = NULL;
	rq->nr_running--;
}

/* Our helper functions */

/* Find the task with the lowest expected burst time */
struct task_struct *lowest_exp_burst() {
	struct task_struct *task_curr, *tmp=NULL;
	long long lowest;

	task_curr = rq->head->next;
	lowest = task_curr->exp_burst_time;
	tmp = task_curr;

	for(task_curr = rq->head->next; task_curr != rq->head; task_curr = task_curr->next) {
		if (task_curr->exp_burst_time < lowest) {
			lowest = task_curr->exp_burst_time;
			tmp = task_curr;
		}
	}

	return(tmp);
}

/* Find the task with the highest waiting time in the runqueue */
struct task_struct *highest_waiting_rq() {
	struct task_struct *task_curr, *tmp=NULL;
	long long highest;

	task_curr = rq->head->next;
	highest = sched_clock() - task_curr->waiting_in_rq;
	tmp = task_curr;

	for(task_curr = rq->head->next; task_curr != rq->head; task_curr = task_curr->next) {
		long long waiting = sched_clock() - task_curr->waiting_in_rq;
		if (waiting > highest) {
			highest = waiting;
			tmp = task_curr;
		}
	}

	return(tmp);
}