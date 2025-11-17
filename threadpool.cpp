#include "threadpool.h"

#include <iostream>

ThreadPool::ThreadPool(std::size_t threadsNum)
{
    for (std::size_t i = 0; i < threadsNum; ++i)
        m_threads.emplace_back(&ThreadPool::run, this);
}

ThreadPool::~ThreadPool()
{
    stop();
    for (auto &thread : m_threads)
        thread.join();
}

void ThreadPool::stop()
{
    m_stopped = true;
    m_cv.notify_all();
}

void ThreadPool::insertTask(std::function<void ()> &&task)
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_tasks.emplace(std::move(task));
    lock.unlock();
    m_cv.notify_one();
}

void ThreadPool::run()
{
    while (true)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this](){return m_stopped || !m_tasks.empty();});
        if (m_stopped && m_tasks.empty())
            return;

        auto task = std::move(m_tasks.front());
        m_tasks.pop();
        lock.unlock();

        task();
    }
}
