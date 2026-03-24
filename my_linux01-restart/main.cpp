#include <stdio.h>
#include "threadpool.h"
#include <unistd.h>
#include <iostream>
void test(void* arg)
{

    int* num = (int*)arg;

    std::cout<<"thread "<<pthread_self()<<" is working,number = "<<*num<<std::endl;
    sleep(1);
}
int main()
{
    //printf("%s 向你问好!\n", "my_linux01");
    ThreadPool* pool = new ThreadPool(3, 10);
    for (int i = 0; i < 100; ++i)
    {
        int* num = new int(i+100);
        *num = i + 100;
        pool->AddTask(Task(test, num));
    }
    sleep(20);
    delete pool;
    pool = NULL;
    return 0;
}