# llann
Let's Learn About Neural Networks!

## Build Setup

This project uses a Python virtual environment (`.venv`) containing `cmake`, `ninja`, and `clang-tool-chain` (Clang/LLVM).

```powershell
# 1. Create the virtual environment and install CMake, Ninja, and Clang
python scripts/setup_env.py

# 2. Activate the virtual environment
.\.venv\Scripts\Activate.ps1

# 3. Configure and build (presets: debug, release)
cmake --preset debug
cmake --build --preset debug

# 4. Run
.\build\debug\llann.exe
```

