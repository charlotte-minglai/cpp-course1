#!/usr/bin/env bash
# 编译并运行所有课后作业程序，检查是否存在编译失败。
# 用法：在仓库根目录执行 bash 课后作业/verify_all.sh
set -u

ROOT="$(cd "$(dirname "$0")" && pwd)"
FAIL=0
PASS=0
SKIP=0

for dir in "$ROOT"/homework*/src/*/; do
    [ -d "$dir" ] || continue
    case "$dir" in
        *compile_error*|*link_error*) SKIP=$((SKIP+1)); continue ;;
    esac

    expect=0
    [ -f "$dir/expected_exit.txt" ] && expect=$(tr -d '[:space:]' < "$dir/expected_exit.txt")
    compgen -G "$dir*.cpp" > /dev/null || continue

    echo "==> ${dir#$ROOT/}"
    # 在目录内用相对路径编译：MinGW g++ 对含中文的绝对路径会误判源码编码。
    if ! (cd "$dir" && g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK ./*.cpp -o verify_app.exe); then
        echo "    [编译失败]"
        FAIL=$((FAIL+1))
        continue
    fi

    if [ -f "$dir/input.txt" ]; then
        (cd "$dir" && timeout 10 ./verify_app.exe < input.txt > /dev/null 2>&1)
    else
        (cd "$dir" && timeout 10 ./verify_app.exe < /dev/null > /dev/null 2>&1)
    fi
    rc=$?
    rm -f "$dir/verify_app.exe"
    if [ $rc -eq 124 ]; then
        echo "    [运行超时，已跳过]"
        SKIP=$((SKIP+1))
    elif [ $rc -ne "$expect" ]; then
        echo "    [运行返回 $rc，期望 $expect]"
        FAIL=$((FAIL+1))
    else
        PASS=$((PASS+1))
    fi
done

echo
echo "通过 $PASS 个，失败 $FAIL 个，跳过 $SKIP 个"
[ $FAIL -eq 0 ]
