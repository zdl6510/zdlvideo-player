#include "svc_work.h"

namespace svc_transcode
{
    SvcWorker::SvcWorker(size_t thread_counts) : thread_counts(thread_counts), _is_stop(false)
    {
        for (size_t i = 0; i < thread_counts; ++i)
        {
            _threads.emplace_back(&SvcWorker::threadEntry, this);
        }
    }
    SvcWorker::~SvcWorker()
    {
        {
            std::unique_lock<std::mutex> lock(_mtx);
            _is_stop = true;
        }
        _cv.notify_all();
        for (auto &thread : _threads)
        {
            if (thread.joinable())
            {
                thread.join();
            }
        }
    }
    void SvcWorker::addTask(Task &&task)
    {
        {
            std::unique_lock<std::mutex> lock(_mtx);
            _tasks.emplace(std::move(task));
        }
        _cv.notify_one();
    }
    void SvcWorker::threadEntry()
    {
        while (!_is_stop)
        {
            Task task;
            {
                std::unique_lock<std::mutex> lock(_mtx);
                // 是true就往下走
                _cv.wait(lock, [this]()
                         { return !_is_stop && !this->_tasks.empty(); });

                if (_is_stop && this->_tasks.empty())
                {
                    return;
                }
                task = std::move(this->_tasks.front());
                this->_tasks.pop();
            }
            task();
        }
    }
}