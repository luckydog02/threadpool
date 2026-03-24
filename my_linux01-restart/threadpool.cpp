#include "threadpool.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
ThreadPool::ThreadPool(int min, int max)
{

	do
	{

		// 初始化线程池变量
		this->m_min = min;
		this->m_max = max;
		this->m_exitNum = 0;
		this->m_liveNum = min;
		this->m_busyNum = 0;
		this->m_shutdown = false;
		this->m_taskQueue = new TaskQueue();
		if (this->m_taskQueue == NULL)
		{
			std::cout << "m_taskQueue is NULL" << std::endl;
			break;
		}
		// 初始化线程ID
		this->threadIDs = new pthread_t[max];
		if (this->threadIDs == NULL)
		{
			std::cout << "threadIDs is NULL" << std::endl;
			break;
		}
		memset(this->threadIDs, 0, sizeof(pthread_t) * max);
		// 初始化锁
		if (pthread_mutex_init(&this->m_mutex, NULL) != 0 || pthread_cond_init(&this->m_cond, NULL) != 0)
		{
			std::cout << "pthread_mutex_init or pthread_cond_init error" << std::endl;
			break;
		}
		// 创建线程
		pthread_create(&this->managerID, NULL, Manager, this);
		for (int i = 0; i < min; ++i)
		{
			pthread_create(&this->threadIDs[i], NULL, Worker, this);
		}
		return;
	} while (0);
	if (this->threadIDs != NULL)
	{
		delete[] this->threadIDs;
	}
	if (this->m_taskQueue != NULL)
	{
		delete this->m_taskQueue;
	}
}

ThreadPool::~ThreadPool()
{
	this->m_shutdown = true;
	pthread_join(this->managerID, NULL);
	for (int i = 0; i < this->m_liveNum; ++i)
	{
		pthread_cond_signal(&this->m_cond);
	}
	if (this->threadIDs != NULL)
	{
		delete[] this->threadIDs;
		this->threadIDs = NULL;
	}
	if (this->m_taskQueue != NULL)
	{
		delete this->m_taskQueue;
		this->m_taskQueue = NULL;
	}
	pthread_mutex_destroy(&this->m_mutex);
	pthread_cond_destroy(&this->m_cond);
}

void ThreadPool::AddTask(Task task)
{
	if (this->m_shutdown)
		return;
	this->m_taskQueue->AddTask(task);
	pthread_cond_signal(&this->m_cond); //!!!!告诉他们有了
}

void *ThreadPool::Worker(void *arg)
{
	ThreadPool *pool = static_cast<ThreadPool *>(arg);
	while (1)
	{
		pthread_mutex_lock(&pool->m_mutex);
		// 注意这里是while
		while (pool->m_taskQueue->GetTaskCount() == 0 && pool->m_shutdown == false)
		{
			pthread_cond_wait(&pool->m_cond, &pool->m_mutex);
			if (pool->m_exitNum > 0)
			{
				pool->m_exitNum--;
				if (pool->m_liveNum > pool->m_min) // 要判定！！！！
				{

					pool->m_liveNum--;
					pthread_mutex_unlock(&pool->m_mutex);
					pool->threadExit();
				}
			}
		}

		if (pool->m_shutdown == true)
		{
			pthread_mutex_unlock(&pool->m_mutex);
			pool->threadExit();
		}
		Task task = pool->m_taskQueue->GetTask();
		pool->m_busyNum++;
		pthread_mutex_unlock(&pool->m_mutex);
		std::cout << "get a task" << std::endl;
		task.cb(task.arg);
		delete task.arg;
		task.arg = nullptr;
		std::cout << "finish a task" << std::endl;
		pthread_mutex_lock(&pool->m_mutex); // 做完任务要减
		pool->m_busyNum--;

		pthread_mutex_unlock(&pool->m_mutex);
	}

	return nullptr;
}

void *ThreadPool::Manager(void *arg)
{

	ThreadPool *pool = static_cast<ThreadPool *>(arg);
	while (pool->m_shutdown == false)
	{
		sleep(3);
		pthread_mutex_lock(&pool->m_mutex);
		int queueSize = pool->m_taskQueue->GetTaskCount();
		int busyNum = pool->m_busyNum;
		int AliveNum = pool->m_liveNum;
		pthread_mutex_unlock(&pool->m_mutex);
		// 添加线程：
		if (queueSize > AliveNum && AliveNum < pool->m_max)
		{
			pthread_mutex_lock(&pool->m_mutex);
			int counter = 0;
			for (int i = 0; i < pool->m_max && counter < pool->NUMBER && pool->m_liveNum < pool->m_max; ++i)
			{
				if (pool->threadIDs[i] == 0)
				{
					pthread_create(&pool->threadIDs[i], NULL, Worker, pool);
					counter++;
					pool->m_liveNum++;
				}
			}
			pthread_mutex_unlock(&pool->m_mutex);
		}
		// 销毁线程：
		if (busyNum * 2 < AliveNum && AliveNum > pool->m_min)
		{
			pthread_mutex_lock(&pool->m_mutex);
			pool->m_exitNum = pool->NUMBER;
			pthread_mutex_unlock(&pool->m_mutex);
			for (int i = 0; i < pool->NUMBER; ++i)
			{
				pthread_cond_signal(&pool->m_cond);
			}
		}
	}
	return nullptr;
}

void ThreadPool::threadExit()
{
	pthread_t id = pthread_self();
	for (int i = 0; i < this->m_max; ++i)
	{
		if (this->threadIDs[i] == id)
		{
			this->threadIDs[i] = 0;
			std::cout << "threadExit" << id << "exiting..." << std::endl;
			break;
		}
	}
	pthread_exit(NULL);
}
