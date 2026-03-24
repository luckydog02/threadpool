#pragma once
#include<queue>
#include<pthread.h>
using callback = void(*)(void* arg);
struct Task
{

	Task()
	{
		this->cb = nullptr;
		this->arg = nullptr;
	}
	Task(callback cb, void* arg)
	{
		this->cb = cb;
        this->arg = arg;
	}
	callback cb;
    void* arg;
};
class TaskQueue
{
public:
	TaskQueue();
	~TaskQueue();
	//加任务
	void AddTask(Task task);
	//取出任务
	Task GetTask();
	//现在有多少任务
	int GetTaskCount();

private:
	std::queue<Task> taskQueue;
	pthread_mutex_t mutex;
};

