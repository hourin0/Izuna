#include <izuna/file.hpp>

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

#if defined(__linux__)
#include <sys/types.h>
#include <sys/wait.h>
#endif

#include <stdexcept>
#include <thread>

using namespace std::chrono_literals;

int main(void) {
    izuna::File file("test.izn");

    int child = fork();
    assert(child != -1);

    if (child == 0) {
        // There should be a file called test.izn along
        // with test.izn.lock.
        FILE *buffer = file.Write();
        fprintf(buffer, "hello world");

        // This should not throw, because we're still in
        // the same process.
        FILE *otherBuffer = file.Write();
        fprintf(otherBuffer, "mutsuki\n");

        // Sleep longer than the parent thread to make
        // sure file is still locked.
        std::this_thread::sleep_for(600ms);
        printf("Unlocking file.\n");
        return 0;
    }

    std::this_thread::sleep_for(200ms);

    // We expect the File::Write() to throw an exception because
    // the child process is still locking it, so the program
    // returns 0 if an exception is thrown, and 1 otherwise.
    try {
        FILE *buffer = file.Write();
        return 1;
    }
    catch (std::runtime_error) {
        fprintf(stderr, "File is locked by process %d.\n", child);
        printf("Waiting for child to exit.\n");
        wait(NULL);
        return 0;
    }

    return 0;
}

