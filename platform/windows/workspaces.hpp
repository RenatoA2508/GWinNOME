#pragma once
#include "observation.hpp"
#include <atomic>
#include <mutex>
#include <thread>

namespace gwin::windows {

enum class WorkspaceFault { none, unavailable, slow };

class Workspaces {
public:
    Workspaces() = default;
    ~Workspaces();
    Workspaces(const Workspaces&) = delete;
    Workspaces& operator=(const Workspaces&) = delete;

    bool start(WorkspaceFault fault);
    void stop();
    bool submit(WorkspaceJob job);
    void invalidate();
    std::optional<WorkspaceResult> take();
    HANDLE result_event() const { return ready_.get(); }
    HANDLE thread_handle() { return worker_.joinable() ? worker_.native_handle() : nullptr; }
    bool busy() const { return busy_; }
    void reap();

private:
    void run(WorkspaceFault);
    Handle wake_, ready_;
    std::mutex mutex_;
    std::thread worker_;
    std::optional<WorkspaceJob> job_;
    std::optional<WorkspaceResult> result_;
    std::atomic<Id> wanted_{};
    std::atomic<bool> stopping_{};
    bool busy_{}; // UI-owned, cleared only after a physical completion.
};

} // namespace gwin::windows
