#ifndef _MUTEX
#define _MUTEX

#include <atomic>

// A non-blocking "busy" flag. lock() returns false if already held.
// Unlike std::mutex, it may be released by a different thread than the one
// that acquired it, which the async workers rely on.
class Mutex {
public:
    Mutex() {}
    ~Mutex() {}

    bool init() { return true; }
    bool lock() { return !_busy.exchange(true, std::memory_order_acquire); }
    bool unlock() { _busy.store(false, std::memory_order_release); return true; }

private:
    std::atomic<bool> _busy{false};
};

#endif // _MUTEX
