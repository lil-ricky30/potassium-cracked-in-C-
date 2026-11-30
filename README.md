# Potassium 2.0 — C++ / CMake

Native Windows desktop UI prototype with a dark purple theme, editor, multiple document tabs,
console, and simulated Execute/Attach controls.

## GitHub build and release
1. Create a new GitHub repository (or replace the old Python project files).
2. Upload this project's files and folders, including `.github/workflows/build.yml`.
3. Push/commit to `main`, or run **Build and Release Potassium** from Actions.
4. GitHub Actions builds `Potassium.exe` with CMake and publishes it in the Releases tab.

## Local build
Requires Visual Studio 2022 C++ build tools and CMake:
```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```
Output: `build/Release/Potassium.exe`

## Notes
This is a visual-only mock executor interface. Execute and Attach are demo messages only;
the app does not inject into Roblox, access Roblox processes, or execute exploit scripts.
