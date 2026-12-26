# funi_renderer
An simple OpenGL renderer


## Build & Run

### 1. Clone the repository

```bash
git clone --recursive https://github.com/USERNAME/OpenGLEngine.git
```

If you already cloned without `--recursive`, initialize the submodules:

```bash
git submodule update --init --recursive
```

### 2. Build

**Debug:**
```bash
cmake --preset debug
cmake --build --preset debug
```

**Release:**
```bash
cmake --preset release
cmake --build --preset release
```

### 3. Run

**Linux:**

```bash
./build/debug/bin/OpenGLEngine
./build/release/bin/OpenGLEngine
```

**Windows:**

Run `OpenGLEngine.exe` from the corresponding build directory.
