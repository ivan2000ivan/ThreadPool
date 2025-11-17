#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <queue>
#include <functional>
#include <vector>
#include <thread>
#include <condition_variable>
#include <mutex>

class ThreadPool
{
public:
    ThreadPool(std::size_t threadsNum);
    ~ThreadPool();

    void stop();

    void insertTask(std::function<void()> &&task);

private:
    void run();

    bool m_stopped{};
    std::queue<std::function<void()>> m_tasks;
    std::vector<std::thread> m_threads;

    std::mutex m_mutex;
    std::condition_variable m_cv;
};

#endif // THREADPOOL_H
