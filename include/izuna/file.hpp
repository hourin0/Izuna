#ifndef IZUNA_FILE_HPP_
#define IZUNA_FILE_HPP_ 1

#include <cstdio>

#include <mutex>
#include <string>

namespace izuna {

// Provides a wrapper for safer file operations.
// For example, file locking and mutex.
class File {
public:
    File(void) = default;
    File(const std::string&);

    // Calls Flush() and Close().
    ~File(void);

    // Returns file pointer, opened in read mode.
    FILE *Read(void);

    // Returns file pointer, opened in write mode.
    // Also creates a lock file.
    // If a lock file is present, and PID does not match,
    // nullptr is returned.
    FILE *Write(void);

    void Flush(void);
    void Close(void);

    const std::string &GetName(void) const;

private:
    std::mutex write;

    // LockExists() checks the lock file exists without
    // checking the PID value written inside, whereas LockExistsPid()
    // does. This is used to Unlock().
    bool LockExists(void) const;
    bool LockExistsPid(void) const;

    // Creates a lock file. Throws if fails.
    void MakeLock(void);

    // Removes the lock file.
    void Unlock(void);

    // -1: opened in read mode.
    // 0: not opened yet.
    // 1: opened in write mode.
    int currentMode;

    std::string name;
    FILE *file, *lock;
};

}

#endif

