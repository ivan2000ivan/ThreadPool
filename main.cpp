#include <iostream>
#include <future>
#include <string>
#include <cmath>

#include "threadpool.h"

class TaskExample
{
public:
    TaskExample(int seconds) : m_seconds(seconds) {}

    std::string operator()() const
    {
        std::this_thread::sleep_for(std::chrono::seconds(m_seconds));
        return std::string("Result of TaskExample: ") + std::to_string(m_seconds) + " s";
    }

private:
    int m_seconds{};
};

int main()
{
    ThreadPool pool(4);

    std::vector<std::future<std::string>> stringFutures;
    for (int i = 1; i <= 5; ++i)
    {
        auto task = std::make_shared<std::packaged_task<std::string()>>(TaskExample(i * 2));
        stringFutures.push_back(task->get_future());
        pool.insertTask([task]() { (*task)(); });
    }

    auto pack_task = std::make_shared<std::packaged_task<int()>>([]()
    {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        return std::pow(2, 3);
    });
    auto future = pack_task->get_future();
    pool.insertTask([pack_task](){(*pack_task)();});

    auto pack_task1 = std::make_shared<std::packaged_task<int()>>([]()
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        return std::pow(2, 3);
    });
    auto future1 = pack_task1->get_future();
    pool.insertTask([pack_task1](){(*pack_task1)();});

    for (auto &strFuture : stringFutures)
        std::cout << strFuture.get() << std::endl;

    std::cout << future1.get() << std::endl;
    std::cout << future.get() << std::endl;

    return 0;
}
