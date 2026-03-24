#include "taskqueue.h"

TaskQueue::TaskQueue()
{
	pthread_mutex_init(&mutex, NULL);
}

TaskQueue::~TaskQueue()
{
	pthread_mutex_destroy(&mutex);
}

void TaskQueue::AddTask(Task task)
{
	pthread_mutex_lock(&mutex);
	this->taskQueue.push(task);
	pthread_mutex_unlock(&mutex);//记得解锁
}

Task TaskQueue::GetTask()
{
	Task task;
	pthread_mutex_lock(&mutex);//也要加锁
	if (!this->taskQueue.empty()) //判断如果队列不为空
	{
		task = taskQueue.front();
		this->taskQueue.pop();
	}
	pthread_mutex_unlock(&mutex);
	return task;
}

int TaskQueue::GetTaskCount()
{
	int count = 0;
	pthread_mutex_lock(&mutex);
	count = this->taskQueue.size();
	pthread_mutex_unlock(&mutex);
	return count;
}
	

