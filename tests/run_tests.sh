#!/usr/bin/env bash
pass=0; fail=0
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p5 || { echo "BUILD FAILED"; exit 1; }
check() { # check <TC> <command...>
    id=$1; shift
    if [ "$("$@" 2>&1)" = "$(cat "tests/expected/$id.txt")" ]; then
        pass=$((pass+1)); echo "PASS $id"
    else
        fail=$((fail+1)); echo "FAIL $id"
    fi
}
check TC01 bin/p5 data/sample P001
check TC02 bash -c './bin/p5 data/full P001 S001 10 2>/dev/null | grep -A1 "^5\. P040"'
check TC03 bash -c './bin/p5 data/full P001 S001 6 2>/dev/null | grep -E "^[0-9]+\. P"'
check TC04a bash -c './bin/p5 data/full P001 > /dev/null'
check TC04b bin/p5 data/edge/dirty P001
check TC05 bin/p5 data/edge/empty P001
check TC06a bash -c './bin/p5 data/full P001 S001 15 2>/dev/null | grep -A3 "^15\. P003"'
check TC06b bash -c 'rm -rf data/test_nostock; cp -r data/full data/test_nostock && sed "/^S001,P005,12$/d" data/full/inventory.csv > data/test_nostock/inventory.csv && ./bin/p5 data/test_nostock P001 2>/dev/null | grep "^P005"; rm -rf data/test_nostock'
check TC07a bash -c './bin/p5 data/full P001 S001 3 3500000 2>/dev/null | grep -E "^(P018|P039) |^Excluded"'
check TC07b bash -c './bin/p5 data/full P001 S001 3 abc 2>&1'
check TC07c bash -c './bin/p5 data/full P001 S001 -2 2>&1'
echo "pass=$pass fail=$fail"    