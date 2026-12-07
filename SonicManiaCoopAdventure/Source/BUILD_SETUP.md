# Build setup
The project expects the public ManiaAPI SDK and Mania Mod Loader headers in sibling folders beside Source:
- ../ManiaAPI
- ../mania-mod-loader/ManiaModLoader/include

The target is Win32 (32-bit x86). The GitHub Actions workflow fetches the official sample repository and its submodules before building.
The current checkpoint still has no runtime hooks for spawning/controlling P2 or split-screen rendering. A successful DLL build would only verify the bootstrap, not provide playable co-op.
