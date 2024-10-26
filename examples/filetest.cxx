#include <fstream>
#include <functional>
#include <izuna/file.hpp>

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <unistd.h>

#if defined(__linux__)
#include <sys/types.h>
#include <sys/wait.h>
#endif

#include <thread>

using namespace std::chrono_literals;

int main(void) {
    izuna::File file("test.izn");

    int child = fork();
    assert(child != -1);

    if (child == 0) {
        // There should be a file called test.izn along
        // with test.izn.lock.
        std::fstream &buffer = file.Write().value();
        file.Print("hello world");

        // This should not throw, because we're still in
        // the same process.
        std::fstream &otherBuffer = file.Write().value();
        otherBuffer << "mutsuki\n";

        file.Flush();

        // Sleep longer than the parent thread to make
        // sure file is still locked.
        std::this_thread::sleep_for(800ms);
        printf("Unlocking file.\n");
        return 0;
    }

    std::this_thread::sleep_for(200ms);

    printf("Attempting to read file.\n");
    std::fstream &read = file.Read();
    char buffer[255];
    read.read(buffer, 255);
    printf("Got: %s\n", buffer);

    printf("Attempting to write file.\n");
    std::optional<std::reference_wrapper<std::fstream>> write = file.Write();
    if (!write.has_value()) {
        printf("File is locked by child process (ID %d).\n", child);
        wait(NULL);
        return 0;
    }

    printf("File locking isn't working.\n");
    wait(NULL);
    return 1;
}

