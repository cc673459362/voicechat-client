#!/bin/bash
set -euo pipefail

# 路径调整到脚本所在目录
cd "$(dirname "$0")"

# 输出位置在 build 目录
BUILD_DIR="../build"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# 是否启用 ASAN（导出环境变量 SANITIZE=1 来启用）
if [ "${SANITIZE:-0}" = "1" ]; then
    echo "Compiling with AddressSanitizer..."
    g++ -std=c++17 -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
        ../src/main.cpp ../src/Client.cpp ../src/CommandHandler.cpp ../src/Network.cpp ../src/Utils.cpp \
        -I ../include -o voicechat-client -pthread
else
    echo "Compiling with debug symbols..."
    g++ -std=c++17 -g -O0 \
        ../src/main.cpp ../src/Client.cpp ../src/CommandHandler.cpp ../src/Network.cpp ../src/Utils.cpp \
        -I ../include -o voicechat-client -pthread
fi

if [ $? -ne 0 ]; then
    echo "Compilation failed."
    exit 1
fi

# 允许生成 core dump
ulimit -c unlimited
echo "Core dumps enabled (ulimit -c unlimited)."

# 运行客户端（保持交互）
./voicechat-client "$@"
EXIT_CODE=$?

if [ $EXIT_CODE -ne 0 ]; then
    echo "Program exited with code $EXIT_CODE"

    # 尝试在当前目录、/tmp、/var/tmp 查找最近的 core 文件
    COREFILE=$(find . /tmp /var/tmp -maxdepth 1 -type f -name 'core*' -printf '%p\n' 2>/dev/null | head -n 1 || true)

    if [ -z "$COREFILE" ]; then
        echo "No core file found in ./ /tmp /var/tmp."
        echo "建议重试：1) 使用 SANITIZE=1 ./run_client.sh 启动以让 ASAN 打印错误；或 2) 手动在 gdb 中运行以交互调试。"
        exit $EXIT_CODE
    fi

    echo "Found core file: $COREFILE"
    echo "Generating backtrace with gdb -> gdb_backtrace.txt ..."
    gdb -batch -ex "thread apply all bt full" -ex "quit" ./voicechat-client "$COREFILE" > gdb_backtrace.txt 2>&1 || true
    echo "Backtrace written to: $BUILD_DIR/gdb_backtrace.txt"
    exit $EXIT_CODE
fi

exit 0-o voicechat-client ../src/main.cpp ../src/Client.cpp ../src/CommandHandler.cpp ../src/Network.cpp ../src/Utils.cpp -I ../include

# Check if the compilation was successful
if [ $? -ne 0 ]; then
    echo "Compilation failed."
    exit 1
fi

# Run the client program
./voicechat-client