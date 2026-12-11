#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <cstring>
#include <cerrno>

int main() {
    const char* path = "/dev/dri/renderD128";

    struct stat st{};

    std::cout << "=== WoodMetal GPU Inspector ===\n";

    if (stat(path, &st) != 0) {
        std::cerr << "stat: " << strerror(errno) << "\n";
        return 1;
    }

    std::cout << "Major: " << major(st.st_rdev) << "\n";
    std::cout << "Minor: " << minor(st.st_rdev) << "\n";
    std::cout << "Permissions: " << std::oct
              << (st.st_mode & 0777) << std::dec << "\n";

    int fd = open(path, O_RDWR | O_CLOEXEC);

    if (fd < 0) {
        std::cerr << "Open: " << strerror(errno) << "\n";
        return 1;
    }

    std::cout << "Open: SUCCESS\n";
    std::cout << "Read access: "
              << (fcntl(fd, F_GETFL) >= 0 ? "YES" : "NO")
              << "\n";

    close(fd);
    return 0;
}
