#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <cerrno>
#include <cstring>

int main() {
    const char* path = "/dev/dri/renderD128";

    std::cout << "WoodMetal GPU Access Test\n";
    std::cout << "Device: " << path << "\n";

    int fd = open(path, O_RDWR | O_CLOEXEC);

    if (fd < 0) {
        std::cerr << "OPEN FAILED: "
                  << strerror(errno) << "\n";
        return 1;
    }

    struct stat info;

    if (fstat(fd, &info) == 0) {
        std::cout << "Device opened successfully!\n";
        std::cout << "Device type: "
                  << (S_ISCHR(info.st_mode)
                      ? "Character device"
                      : "Other") << "\n";
    }

    close(fd);

    std::cout << "Device closed successfully.\n";
    return 0;
}
