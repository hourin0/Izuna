#ifndef IZUNA_FILE_HPP_
#define IZUNA_FILE_HPP_ 1

#include <cstdio>
#include <cstddef>

#include <fstream>
#include <mutex>
#include <optional>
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

    // Returns reference to file stream, opened in read mode.
    std::fstream &Read(void);

    // Returns reference to file stream, opened in write mode and
    // wrapped in std::optional. Also creates a lock file.
    // If a lock file is present, and PID does not match,
    // std::nullopt is returned.
    std::optional<std::reference_wrapper<std::fstream>> Write(void);

    // Print a string to file. printf() formatting style.
    // Throws if file isn't opened in write mode.
    // Returns numbers of bytes written.
    size_t Print(const char *fmt, ...);

    void Putc(int ch);

    // Seek from current position.
    void SeekCurrent(size_t offset);

    // Seek from offset 0.
    void SeekBegin(size_t offset);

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
    std::fstream file;
    FILE *lock;
};

}

#endif

