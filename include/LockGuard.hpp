#include "mutex_ssi.h"

class LockGuard {
public:
    LockGuard(MutexId *mutex) : mutex_(mutex) {
        MutexTake(mutex, WAIT_FOREVER);
    }

    ~LockGuard() {
        MutexGive(mutex_);
    }

private:
    MutexId *mutex_;
};
