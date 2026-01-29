#pragma once

#include <iostream>
#include <thread>
#include <condition_variable>
#include <queue>
#include <functional>


namespace svc_transcode
{
    // 实现一个简单的线程池，进行视频转码处理
    inline const size_t MAX_THREADS = 4;
    using Task = std::function<void()>;

    class SvcWorker{
    public:
    using ptr = std::shared_ptr<SvcWorker>;
        SvcWorker(size_t thread_counts = MAX_THREADS);
        ~SvcWorker();
        void addTask(Task&& task);
    private:
        void threadEntry();
    private:
        std::mutex _mtx;
        std::condition_variable _cv;
        size_t thread_counts;
        std::vector<std::thread> _threads;
        bool _is_stop;
        std::queue<Task> _tasks;
    };
}