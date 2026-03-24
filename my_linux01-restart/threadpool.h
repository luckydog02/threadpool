#pragma once
#include <pthread.h>
#include "taskqueue.h"
class ThreadPool
{


public:
    ThreadPool(int min, int max);
	~ThreadPool();
	void AddTask(Task task);

private:
	TaskQueue *m_taskQueue;
	
	int m_max;
	int m_min;
	int m_busyNum;
	int m_liveNum;
	int m_exitNum;
	bool m_shutdown;

	pthread_t *threadIDs;
	pthread_t managerID;
	pthread_mutex_t m_mutex;
	pthread_cond_t m_cond;
	static void *Worker(void *arg);
	static void *Manager(void *arg);
	void threadExit();
	static const int NUMBER = 2;
};

