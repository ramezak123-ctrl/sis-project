#!/usr/bin/env bash
# Only run against the disposable CI database.
set -euo pipefail
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@example.com
./sis list | grep -Fx '1001 | Ali | Yilmaz | CSE | ali@example.com'
./sis update --id 1001 --dept "Computer Science"
printf 'list\nquit\n' | ./sis | grep -F '1001 | Ali | Yilmaz | Computer Science | ali@example.com'
./sis delete --id 1001
rows=$(./sis list)
[[ $rows != *"1001 |"* ]]
if ./sis delete --id 1001; then exit 1; else [[ $? == 1 ]]; fi
