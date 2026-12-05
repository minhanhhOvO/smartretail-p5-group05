#!/usr/bin/env bash
# Dung:  bash tests/run_tests.sh            -> chay va so sanh voi tests/expected/<TC>.txt
#        bash tests/run_tests.sh --update   -> ghi lai expected (chi dung sau khi da tu kiem tra output)

cd "$(dirname "$0")/.." || exit 1
mkdir -p bin tests/expected

g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p5 || { echo "BUILD FAILED"; exit 1; }

UPDATE=0
[ "$1" = "--update" ] && UPDATE=1
pass=0; fail=0
failed_list=""

# check <ID> '<lenh co the co pipe>'
check() {
    id=$1; cmd=$2
    if [ "$UPDATE" = 1 ]; then
        bash -c "$cmd" > "tests/expected/$id.txt" 2>&1
        echo "UPDATED $id"
        return
    fi
    # bo khoang trang cuoi dong va dong trong cuoi file truoc khi so sanh
    actual=$(bash -c "$cmd" 2>&1 | sed 's/[[:space:]]*$//')
    expect=$(sed 's/[[:space:]]*$//' "tests/expected/$id.txt" 2>/dev/null)
    if [ "$actual" = "$expect" ]; then
        pass=$((pass+1)); echo "PASS $id"
    else
        fail=$((fail+1)); failed_list="$failed_list $id"; echo "FAIL $id"
    fi
}

# TC01: full output, phai khop muc 6 cua de
check TC01  './bin/p5 data/sample P001'
# TC02: P040 (lech dung 20% / 0.3) o hang 5, chi co category +4, brand +3
check TC02  './bin/p5 data/full P001 S001 10 2>/dev/null | grep -A1 "^5\. P040"'
# TC03: thu tu phá hòa trong Top-6: P009, P039, P010, P013, P040, P005
check TC03  './bin/p5 data/full P001 S001 6 2>/dev/null | grep -E "^[0-9]+\. P"'
# TC04a: chi canh bao (stderr) cua data/full
check TC04a './bin/p5 data/full P001 > /dev/null'
# TC04b: edge/dirty
check TC04b './bin/p5 data/edge/dirty P001'
# TC05: edge/empty
check TC05  './bin/p5 data/edge/empty P001'
# TC06a: P003 het hang o S001 -> hang 15, in stock at S002, S003 + ghi chu tut hang
check TC06a './bin/p5 data/full P001 S001 15 2>/dev/null | grep -A3 "^15\. P003"'
# TC06b: copy full, xoa dong S001,P005 -> stock = 0
check TC06b 'rm -rf data/test_nostock; cp -r data/full data/test_nostock && grep -v "^S001,P005," data/full/inventory.csv > data/test_nostock/inventory.csv && ./bin/p5 data/test_nostock P001 2>/dev/null | grep "^P005"; rm -rf data/test_nostock'
# TC07a: gia dung bang muc toi da (P018, P039 = 3,500,000) van duoc giu + so luong bi loai
check TC07a './bin/p5 data/full P001 S001 3 3500000 2>/dev/null | grep -E "^(P018|P039) |^Excluded"'
# TC07b: max_price khong phai so (abc)
check TC07b './bin/p5 data/full P001 S001 3 abc 2>&1'
# TC07c: K = -2 (bi coi la option khong hop le) -> loi + Usage
check TC07c './bin/p5 data/full P001 S001 -2 2>&1'

if [ "$UPDATE" = 0 ]; then
    echo "pass=$pass fail=$fail"
    [ -n "$failed_list" ] && echo "Failed:$failed_list"
fi
[ "$fail" -eq 0 ]