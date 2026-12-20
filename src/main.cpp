#include "cli.h"
#include "gui.h"
#ifdef _WIN32
#include <windows.h>
#include <cstdio>
#endif

#include <cstring>

int main(int argc, char* argv[]) {
#ifdef __APPLE__
    // Finder may launch an .app with a "-psn_<process serial number>" argument; that
    // is a GUI launch, not a CLI command.
    if (argc > 1 && !strncmp(argv[1], "-psn_", 5)) argc = 1;
#endif
    if (argc > 1) {
#ifdef _WIN32
        if (AttachConsole(ATTACH_PARENT_PROCESS)) {
            FILE* f; freopen_s(&f, "CONOUT$", "w", stdout);
                      freopen_s(&f, "CONOUT$", "w", stderr);
        }
#endif
        return cli_main(argc, argv);
    }
    return gui_main();
}
