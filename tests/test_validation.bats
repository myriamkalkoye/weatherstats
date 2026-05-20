setup() {
    load '../bats/bats-support/load'
    load '../bats/bats-assert/load'
    export WEATHERSTATS="./weatherstats"
}

@test "Reject invalid station code format" {
  run $WEATHERSTATS summary < examples/invalid/invalid-station-format.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"station code"* ]]
}

@test "Reject unknown station code" {
  run $WEATHERSTATS summary < examples/invalid/invalid-station-unknown.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR: Unknown station"* ]]
  [[ "$output" == *"Did you mean"* ]]
}

@test "Reject invalid date format" {
  run $WEATHERSTATS summary < examples/invalid/invalid-date-format.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"date format"* ]]
}

@test "Reject impossible date" {
  run $WEATHERSTATS summary < examples/invalid/invalid-date.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"2026-02-30"* ]]
}

@test "Reject invalid observation format" {
  run $WEATHERSTATS summary < examples/invalid/invalid-observation.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"observation format"* ]]
}

@test "Reject hour > 23" {
  run $WEATHERSTATS summary < examples/invalid/invalid-hour.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"hour"* ]]
}

@test "Reject temperature below -60°C" {
  run $WEATHERSTATS summary < examples/invalid/invalid-temp-low.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"out of range"* ]]
  [[ "$output" == *"-75.5"* ]]
}

@test "Reject temperature above +50°C" {
  run $WEATHERSTATS summary < examples/invalid/invalid-temp-high.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"out of range"* ]]
  [[ "$output" == *"55.8"* ]]
}

@test "Reject duplicate hours" {
  run $WEATHERSTATS summary < examples/invalid/duplicate-hour.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"Duplicate"* ]]
}

@test "Reject unsorted observations" {
  run $WEATHERSTATS summary < examples/invalid/unsorted-hours.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"chronological"* ]]
}

@test "Reject empty file" {
  run $WEATHERSTATS summary < examples/invalid/empty.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"Empty"* ]]
}

@test "Reject incomplete data - no date" {
  run $WEATHERSTATS summary < examples/invalid/incomplete-no-date.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"Incomplete"* ]]
}

@test "Reject incomplete data - no observations" {
  run $WEATHERSTATS summary < examples/invalid/incomplete-no-obs.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"ERROR:"* ]]
  [[ "$output" == *"No observations"* ]]
}

@test "Error messages printed to stderr" {
  run bash -c "$WEATHERSTATS 2>&1 >/dev/null"
  [[ "$output" == *"ERROR:"* ]]
}