setup() {
    load '../bats/bats-support/load'
    load '../bats/bats-assert/load'
    export WEATHERSTATS="./weatherstats"
}

@test "No command shows error and usage" {
  run $WEATHERSTATS
  [ "$status" -eq 1 ]
  [[ "$output" == *"ERROR: Missing command"* ]]
  [[ "$output" == *"Usage:"* ]]
}

@test "Invalid command shows error" {
  run $WEATHERSTATS invalid
  [ "$status" -eq 1 ]
  [[ "$output" == *"ERROR: Unknown command 'invalid'"* ]]
}

@test "Summary command works with valid data via stdin" {
  run $WEATHERSTATS summary < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"WEATHER SUMMARY"* ]]
  [[ "$output" == *"Station: YUL"* ]]
}

@test "Summary command works with pipe" {
  run bash -c "cat examples/valid/yul-simple.txt | $WEATHERSTATS summary"
  [ "$status" -eq 0 ]
  [[ "$output" == *"Montreal"* ]]
}

@test "Report command displays detailed output" {
  run $WEATHERSTATS report < examples/valid/yyc-cold.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"WEATHER REPORT"* ]]
  [[ "$output" == *"Time"* ]]
  [[ "$output" == *"Temperature"* ]]
  [[ "$output" == *"Change"* ]]
  [[ "$output" == *"Status"* ]]
}

@test "Range command shows min and max" {
  run $WEATHERSTATS range < examples/valid/yvr-spring.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Coldest:"* ]]
  [[ "$output" == *"Warmest:"* ]]
  [[ "$output" == *"Daily range:"* ]]
}

@test "Info command displays metadata" {
  run $WEATHERSTATS info < examples/valid/yqb-complete.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"STATION INFORMATION"* ]]
  [[ "$output" == *"Coverage:"* ]]
  [[ "$output" == *"Status:"* ]]
}

@test "List command shows all stations" {
  run $WEATHERSTATS list
  [ "$status" -eq 0 ]
  [[ "$output" == *"Available Canadian Weather Stations"* ]]
  [[ "$output" == *"YUL"* ]]
  [[ "$output" == *"YYZ"* ]]
  [[ "$output" == *"Total:"* ]]
}

@test "List command groups stations by province" {
  run $WEATHERSTATS list
  [ "$status" -eq 0 ]
  [[ "$output" == *"QC"* ]]
  [[ "$output" == *"ON"* ]]
  [[ "$output" == *"BC"* ]]
}