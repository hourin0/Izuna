#include <izuna/izuna.hpp>
#include <izuna/file.hpp>

#include <cerrno>
#include <cstdio>
#include <cstdlib>

#include <filesystem>
#include <mutex>
#include <string>

#include <izuna/enums.hpp>

#if defined(__linux__)
#include <fcntl.h>
#include <sys/file.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pwd.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;

static std::string GetSysConfigPath(void) {
    std::string path{};

#if defined(__linux__)
    struct passwd *pw = getpwuid(getuid());
    path = std::string(pw->pw_dir) + "/.config/izuna/";
#endif

    return path;
}

namespace izuna {

std::string Izuna::GetPath(const std::string &name) const {
    std::string path{};

    switch (mode) {
        case Mode::Ram:
            break;

        case Mode::Normal:
            path = ".izuna/" + name;
            break;

        case Mode::File:
            path = name;
            break;

        case Mode::System:
            path = GetSysConfigPath() + name;
            break;
    }

    path += ".izn";

    return path;
}

void Izuna::HandleDirs(void) {
    switch (mode) {
        case Mode::Normal:
            if (!fs::exists(".izuna/"))
                fs::create_directory(".izuna/");

        case Mode::File:
            break;

        case Mode::System:
        {
            std::string dir = GetSysConfigPath();
            if (!fs::exists(dir))
                fs::create_directory(dir);
            break;
        }

        case Mode::Ram:
            break;
    }
}

void File::MakeLock(void) {
    write.lock();
    std::string lockName = name + ".lock";

#if defined(__linux__)
    struct stat st;
    // Returns if there's a lock file.
    if (stat(lockName.c_str(), &st) == 0)
        return;

    lock = fopen(lockName.c_str(), "w");

    // Locks file, only allowing access for process with the
    // same PID.
    pid_t pid = getpid();
    fprintf(lock, "%d", pid);
    fflush(lock);

    flock(fileno(lock), LOCK_EX);
#endif
}

void File::Unlock(void) {
    std::string lockName = name + ".lock";

#if defined(__linux__)
    if (lock)
        fclose(lock);

    remove(lockName.c_str());
#endif

    write.unlock();
}

bool File::LockExists(void) const {
    std::string lockName = name + ".lock";

#if defined(__linux__)
    struct stat st;
    if (stat(lockName.c_str(), &st) == ENOENT)
        return false;
#else
    return false;
#endif

    return true;
}

bool File::LockExistsPid(void) const {
    std::string lockName = name + ".lock";

    // Lock file doesn't exist.
#if defined(__linux__)
    struct stat st;
    if (stat(lockName.c_str(), &st) == ENOENT)
        return false;
#else
    return false;
#endif

    // Opens the lock file to read PID.
    FILE *lf = fopen(lockName.c_str(), "r");
    if (lf == NULL)   // Assumes IZN file isn't locked if
        return false;   // failed to open the lock file.

    // Check for PID inside lock file. Since getting
    // a writable file buffer requires calling File::Write(),
    // a process is allowed to call File::Write() multiple times
    // without the lock file involved.
    pid_t thisPid = getpid();
    pid_t lockPid = 0;
    size_t _ = fscanf(lf, "%d", (int*)&lockPid);
    (void)_;
    fclose(lf);
    if (lockPid == thisPid)
        return false;

    return true;
}

}

