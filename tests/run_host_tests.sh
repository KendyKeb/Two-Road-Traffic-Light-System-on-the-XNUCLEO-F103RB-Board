#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
cc -std=c11 -Wall -Wextra -Werror -Itests/fake_hal -ICore/Inc \
  Core/Src/scheduler.c tests/test_scheduler.c -o /tmp/co3009_scheduler_test
/tmp/co3009_scheduler_test
for src in Core/Src/*.c; do
  cc -std=c11 -Wall -Wextra -Werror -Itests/fake_hal -ICore/Inc -c "$src" -o "/tmp/co3009_$(basename "$src" .c).o"
done
echo 'PASS: all starter source files compiled against test HAL stubs'
