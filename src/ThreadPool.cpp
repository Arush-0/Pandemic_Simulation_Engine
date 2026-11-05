// Name: Arush Samanth
// Roll Number: MT26030
#include "ThreadPool.h"

#include <stdexcept>

ThreadPool::ThreadPool(std::size_t threadCount)
{
    if (threadCount == 0) {
        throw std::invalid_argument(
            "Thread pool must have at least one worker."
        );
    }

    workers.reserve(threadCount);

    for (std::size_t i = 0; i < threadCount; ++i) {
        workers.emplace_back([this]() {
            while (true) {
                std::function<void()> task;

                {
                    std::unique_lock<std::mutex> lock(queueMutex);

                    condition.wait(lock, [this]() {
                        return stopping || !tasks.empty();
                    });

                    if (stopping && tasks.empty()) {
                        return;
                    }

                    task = std::move(tasks.front());
                    tasks.pop();
                }

                task();
            }
        });
    }
}

ThreadPool::~ThreadPool()
{
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        stopping = true;
    }

    condition.notify_all();

    for (std::thread& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}
