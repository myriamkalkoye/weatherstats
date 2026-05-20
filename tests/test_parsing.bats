setup() {
    load '../bats/bats-support/load'
    load '../bats/bats-assert/load'
    export WEATHERSTATS="./weatherstats"
}
@test "Parse valid 3-letter station code" {
  run $WEATHERSTATS summary < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"YUL"* ]]
}

@test "Parse valid 4-letter station code" {
  echo "CYUL" > /tmp/test_station.txt
  echo "2026-01-15" >> /tmp/test_station.txt
  echo "00 -15.0" >> /tmp/test_station.txt
  run $WEATHERSTATS summary < /tmp/test_station.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"CYUL"* ]]
}

@test "Parse valid date" {
  run $WEATHERSTATS info < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"2026-01-15"* ]]
}

@test "Parse negative temperatures" {
  run $WEATHERSTATS summary < examples/valid/yyc-cold.txt
  [ "$status" -eq 0 ]
}

@test "Parse positive temperatures" {
  run $WEATHERSTATS summary < examples/valid/yvr-spring.txt
  [ "$status" -eq 0 ]
}

@test "Parse multiple observations in order" {
  run $WEATHERSTATS info < examples/valid/yqb-complete.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"24"* ]]
}

@test "Count observations correctly" {
  run $WEATHERSTATS summary < examples/valid/yul-simple.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Observations: 8"* ]]
}
