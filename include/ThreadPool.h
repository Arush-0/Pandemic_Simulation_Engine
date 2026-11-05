// Name: Arush Samanth
// Roll Number: MT26030
#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <future>
#include <mutex>
#include <memory>
#include <stdexcept>
#include <utility>
#include <queue>
#include <thread>
#include <vector>

class ThreadPool {
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;

    std::mutex queueMutex;
    std::condition_variable condition;
    bool stopping = false;

public:
    explicit ThreadPool(std::size_t threadCount);

    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    template <typename Function>
    auto enqueue(Function&& function)
        -> std::future<decltype(function())>
    {
        using ResultType = decltype(function());

        auto task = std::make_shared<std::packaged_task<ResultType()>>(
            std::forward<Function>(function)
        );

        std::future<ResultType> result = task->get_future();

        {
            std::lock_guard<std::mutex> lock(queueMutex);

            if (stopping) {
                throw std::runtime_error("Cannot enqueue task: pool is stopping.");
            }

            tasks.emplace([task]() {
                (*task)();
            });
        }

        condition.notify_one();
        return result;
    }
};

#endif
